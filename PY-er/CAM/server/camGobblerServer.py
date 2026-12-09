"""Local WebRTC benchmark receiver. Start before camTest_webrtc.py."""
import asyncio
import os
import time
# import sounddevice as sd
import cv2
import sys
# from av.audio.resampler import AudioResampler
import numpy as np
from aiohttp import web
from aiortc import RTCConfiguration, RTCPeerConnection, RTCSessionDescription
from aiortc.mediastreams import MediaStreamError
from colorama import just_fix_windows_console
just_fix_windows_console()

HOST = '0.0.0.0'
PORT = 6060
WINDOW = 'WebRTC local test - Q to quit'

STATUS_FORMAT = "HOST: {}\n\tFPS: {:.2f}\n\tSrcIP: {}\n\tBlack frames (last s): {}"


async def main():
    peers = dict()
    tasks = set()

    async def cleanup_peer(host_id):
        v_dict = peers.get(host_id)

        if v_dict is None or v_dict.get('closing', False):
            return

        v_dict['closing'] = True

        try:
            for key in ('display_task', 'consume_video_task'):  # 'audio_playback_task', 'consume_audio_task'
                if key in v_dict:
                    v_dict[key].cancel()
                    await asyncio.gather(v_dict[key], return_exceptions=True)


            if 'pc' in v_dict:
                await v_dict['pc'].close()

        except asyncio.CancelledError:
            v_dict['closing'] = False
            raise

        except Exception as e:
            print(f'Cleanup failed for {host_id}: {e}', flush=True)
            v_dict['closing'] = False

        else:
            if peers.get(host_id) is v_dict:
                peers.pop(host_id, None)

            print(f'Cleanup completed for {host_id}', flush=True)

    async def consume(track, client_ip):
        try:
            while client_ip in peers:
                frame = await track.recv()
                image = await asyncio.to_thread(frame.to_ndarray, format='bgr24')
                if client_ip not in peers:
                    break
                peers[client_ip]['latest'] = image
                peers[client_ip]['dark_count'] += int(image[::16, ::16].mean() < 8)
                peers[client_ip]['last_frame_time'] = time.monotonic()
                peers[client_ip]['count'] += 1
        except MediaStreamError:
            pass
    
#     async def consume_audio(track, client_ip):
#         # 1. Lag resampleren én gang før løkken (definerer ønsket UTGANGS-format)
#         resampler = AudioResampler(format='s16', layout='mono', rate=48000)
#         try:
#             while client_ip in peers:
#                 frame = await track.recv()
#                 if client_ip not in peers:
#                     break
#                 # 2. Kjør framen gjennom resampleren og hent ut numpy-data (.to_ndarray().T)
#                 for resampled in resampler.resample(frame):
#                     pcm = resampled.to_ndarray().T
#                     peers[client_ip]['audio_queue'].put_nowait(pcm)
#         except MediaStreamError:
#             pass
#
#     async def audio_playback_loop(host_id):
#         stream = sd.OutputStream(samplerate=48000, channels=1, dtype='int16')
#         stream.start()
#         try:
#             while host_id in peers:
#                 # 1. Hent ALLTID ut fra køen, selv om den er mutet (hindrer forsinkelse ved unmute)
#                 pcm = await peers[host_id]['audio_queue'].get()
#
#                 # 2. Sjekk om klienten er mutet før vi sender lyden til høyttaleren
#                 if peers[host_id].get('muted', False):
#                     continue
#
#                 await asyncio.to_thread(stream.write, pcm)
#         except asyncio.CancelledError:
#             pass
#         finally:
#             stream.stop()
#             stream.close()


    async def offer(request):
        params = await request.json()
        pc = RTCPeerConnection(RTCConfiguration(iceServers=[]))
        host_id = params['host_id']
        if host_id in peers:
            print(f'Host {host_id} already exists, only one connection per host is allowed.')
            return web.Response(status=400, text=f'Host {host_id} already exists')
        
        peers[host_id] = {'pc': pc, 'shown_fps': 0.0, 'sample_time': time.monotonic(), 'sample_count': 0, 'latest': None, 'count': 0, 'dark_count': 0, 'last_frame_time': time.monotonic(), "src_ip": params['src_ip']}  # , 'audio_queue': asyncio.Queue(), 'muted': False

        @pc.on('track')
        def on_track(track):
            if track.kind == 'video':
                task = asyncio.create_task(consume(track, host_id))
                peers[host_id]['consume_video_task'] = task
                tasks.add(task)
                task.add_done_callback(tasks.discard)

#             elif track.kind == 'audio':
#                 task = asyncio.create_task(consume_audio(track, host_id))
#                 peers[host_id]['consume_audio_task'] = task
#                 tasks.add(task)
#                 task.add_done_callback(tasks.discard)
#
#                 play_task = asyncio.create_task(audio_playback_loop(host_id))
#                 peers[host_id]['audio_playback_task'] = play_task
#                 tasks.add(play_task)
#                 play_task.add_done_callback(tasks.discard)

        @pc.on('connectionstatechange')
        async def state_changed():
            print('WebRTC:', pc.connectionState, flush=True)
            if pc.connectionState == 'failed':
                await cleanup_peer(host_id)

            if pc.connectionState == 'closed':
                await cleanup_peer(host_id)

        try:
            await pc.setRemoteDescription(RTCSessionDescription(params['sdp'], params['type']))
            await pc.setLocalDescription(await pc.createAnswer())
            return web.json_response({'sdp': pc.localDescription.sdp,
                                      'type': pc.localDescription.type})
        except Exception:
            if host_id in peers:
                await cleanup_peer(host_id)
            raise

    async def display_loop(host_id):
        try:
            cv2.namedWindow(host_id, cv2.WINDOW_NORMAL)
            waiting = np.zeros((480, 640, 3), dtype=np.uint8)
            cv2.putText(waiting, 'Waiting for local test sender', (25, 230),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.7, (255, 255, 255), 2)
            cv2.imshow(host_id, waiting)
            print(f'Listening on {HOST}:{PORT}. Start sender in another terminal.', flush=True)
            last_drawn = -1
            last_draw_time = 0.0
            while True:
                now = time.monotonic()
                if now - peers[host_id]['sample_time'] >= 1:
                    peers[host_id]['shown_fps'] = (peers[host_id]['count'] - peers[host_id]['sample_count']) / (now - peers[host_id]['sample_time'])
                    peers[host_id]['sample_time'], peers[host_id]['sample_count'] = now, peers[host_id]['count']
                # Tegn ved ny frame, og ellers minst hvert 0.5 s slik at vinduet holdes oppdatert
                if peers[host_id]['latest'] is not None and (peers[host_id]['count'] != last_drawn or now - last_draw_time >= 0.5):
                    last_drawn = peers[host_id]['count']
                    last_draw_time = now
                    image = peers[host_id]['latest'].copy()
                    cv2.putText(image, f'RX FPS: {peers[host_id]["shown_fps"]:.1f}', (20, 450),
                                cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0, 255, 0), 2)
                    stale = now - peers[host_id]['last_frame_time']
                    if stale > 1:
                        cv2.putText(image, f'NO SIGNAL ({stale:.0f}s)', (20, 60),
                                    cv2.FONT_HERSHEY_SIMPLEX, 1.0, (0, 0, 255), 2)
                    # if peers[host_id]['muted']:
                    #     cv2.putText(image, 'MUTED', (20, 420),
                    #                 cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0, 0, 255), 2)
                    #     cv2.putText(image, 'Press "m" to toggle mute', (20, 390),
                    #                 cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0, 0, 255), 2)
                    cv2.imshow(host_id, image)
                    
                key = cv2.waitKey(1) & 0xff
                if key == ord('q'):
                    break
                # elif key == ord('m'):
                #     peers[host_id]['muted'] = not peers[host_id].get('muted', False)

                if cv2.getWindowProperty(host_id, cv2.WND_PROP_VISIBLE) < 1:
                    break
                await asyncio.sleep(0.005)
        finally:
            try:
                cv2.destroyWindow(host_id)
            except cv2.error:
                pass

    def print_status():
        print("\033[2J\033[H", end="")
        for host_id, v_dict in peers.items():
            fps = v_dict.get('shown_fps', 0.0)
            src_ip = v_dict.get('src_ip', 'N/A')
            print(STATUS_FORMAT.format(host_id, fps, src_ip, v_dict['dark_count']), flush=True)
            v_dict['dark_count'] = 0

    async def print_status_loop():
        while True:
            print_status()
            await asyncio.sleep(1)

    async def heartbeat():
        while True:
            print("Event loop alive", flush=True)
            await asyncio.sleep(1)


    psl = asyncio.create_task(print_status_loop())
    tasks.add(psl)
    psl.add_done_callback(tasks.discard)

    # hb = asyncio.create_task(heartbeat())
    # tasks.add(hb)
    # hb.add_done_callback(tasks.discard)
                    

    app = web.Application(client_max_size=100_000)
    app.router.add_post('/offer', offer)
    runner = web.AppRunner(app)
    await runner.setup()
    try:    
        await web.TCPSite(runner, HOST, PORT).start()

        while True:
            for host_id, v_dict in peers.copy().items():
                if v_dict.get('closing', False):
                    continue

                if not "display_task" in v_dict:
                    task = asyncio.create_task(display_loop(host_id))
                    tasks.add(task)
                    task.add_done_callback(tasks.discard)
                    v_dict['display_task'] = task
                    
                elif v_dict['display_task'].done():
                    await cleanup_peer(host_id)
                    
                    
            await asyncio.sleep(1)
    finally:
        await asyncio.gather(*(v_dict['pc'].close() for v_dict in list(peers.values())), return_exceptions=True)
        remaining = list(tasks)
        for task in remaining:
            task.cancel()
        await asyncio.gather(*remaining, return_exceptions=True)
        await runner.cleanup()
        cv2.destroyAllWindows()


if __name__ == '__main__':
    try:
        asyncio.run(main())
        input('Press Enter to exit...')
        sys.exit(0)
    except KeyboardInterrupt:
        print('Server stopped by user.', flush=True)

    finally:
        print('Exiting.', flush=True)
