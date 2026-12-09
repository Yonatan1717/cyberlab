import asyncio
import socket
import threading
import time
import aiohttp
import uuid
import cv2
# import sounddevice as sd
from aiortc import (
    RTCConfiguration,
    RTCPeerConnection,
    RTCSessionDescription,
    VideoStreamTrack,
    # AudioStreamTrack,
)
from av import VideoFrame  # , AudioFrame

URL = 'http://172.16.50.168:6060/offer'
HOST_ID = f'{socket.gethostname()}-{uuid.getnode():012x}'

CAMERA_INDEX = 0
WIDTH = 640
HEIGHT = 480
FPS = 30
CAMERA_TUNING = False  # True = DSHOW/MJPG/640x480 (mistenkt for svarte frames)
DARK_LEVEL = 8  # snittlysstyrke (0-255) under dette regnes som svart frame

# SAMPLE_RATE = 48000
# CHANNELS = 1
# SAMPLES_PER_FRAME = 960  # 20ms ved 48000 Hz


class TestVideo(VideoStreamTrack):
    def __init__(self):
        super().__init__()
        self.cap = None
        self._latest = None
        self._error = None
        self._stop_event = threading.Event()
        self._thread = None

    def _open_camera(self):
        cap = cv2.VideoCapture(CAMERA_INDEX, cv2.CAP_DSHOW) if CAMERA_TUNING else cv2.VideoCapture(CAMERA_INDEX)
        if not cap.isOpened():
            cap.release()
            return None
        if not CAMERA_TUNING:
            return cap
        cap.set(cv2.CAP_PROP_FOURCC, cv2.VideoWriter_fourcc(*'MJPG'))
        cap.set(cv2.CAP_PROP_FRAME_WIDTH, WIDTH)
        cap.set(cv2.CAP_PROP_FRAME_HEIGHT, HEIGHT)
        cap.set(cv2.CAP_PROP_FPS, FPS)
        cap.set(cv2.CAP_PROP_BUFFERSIZE, 1)  # ikke la gamle frames hope seg opp
        return cap

    def _reader(self):
        # Leser kameraet kontinuerlig i egen tråd, recv() henter bare siste frame
        window_start = time.monotonic()
        total = dark = 0
        while not self._stop_event.is_set():
            ret, image = self.cap.read()
            if ret:
                self._latest = image
                total += 1
                if image[::16, ::16].mean() < DARK_LEVEL:
                    dark += 1
                if time.monotonic() - window_start >= 1:
                    if dark:
                        print(f"Camera: {dark}/{total} svarte frames siste sekund", flush=True)
                    window_start = time.monotonic()
                    total = dark = 0
                continue
            # Kameraet sluttet å levere (DSHOW kan hoppe av etter en stund): åpne på nytt
            print("Camera read failed, reopening...", flush=True)
            self.cap.release()
            while not self._stop_event.is_set():
                cap = self._open_camera()
                if cap is not None:
                    self.cap = cap
                    break
                self._stop_event.wait(1)

    async def start_capture(self):
        while True:
            self.cap = await asyncio.to_thread(self._open_camera)
            if self.cap is not None:
                break
            await asyncio.sleep(1)
        self._thread = threading.Thread(target=self._reader, daemon=True)
        self._thread.start()

    async def recv(self):
        pts, time_base = await self.next_timestamp()

        while self._latest is None:
            if self._error:
                raise self._error
            await asyncio.sleep(0.005)
        if self._error:
            raise self._error

        frame = VideoFrame.from_ndarray(self._latest, format='bgr24')
        frame.pts = pts
        frame.time_base = time_base
        return frame

    def stop(self):
        super().stop()
        self._stop_event.set()
        if self._thread is not None:
            self._thread.join(timeout=2)
        if self.cap is not None:
            self.cap.release()
            self.cap = None


# class TestAudio(AudioStreamTrack):
#     def __init__(self):
#         super().__init__()
#         self.queue = asyncio.Queue()
#         self.loop = asyncio.get_running_loop()
#
#     def _audio_callback(self, indata, frames, time_info, status):
#         if status:
#             print(status)
#         self.loop.call_soon_threadsafe(self.queue.put_nowait, indata.copy())
#
#     async def start_capture(self):
#         self.stream = sd.InputStream(
#             samplerate=SAMPLE_RATE,
#             channels=CHANNELS,
#             dtype='int16',
#             blocksize=SAMPLES_PER_FRAME,
#             callback=self._audio_callback,
#         )
#         self.stream.start()
#
#     async def recv(self):
#         pts, time_base = await self.next_timestamp()
#
#         audio_data = await self.queue.get()
#         if audio_data is None:
#             raise RuntimeError("Failed to read audio frame")
#
#         frame = AudioFrame.from_ndarray(audio_data.T, format='s16', layout='mono')
#         frame.pts = pts
#         frame.time_base = time_base
#         frame.sample_rate = SAMPLE_RATE
#         return frame
#
#     def stop(self):
#         super().stop()
#         if hasattr(self, 'stream'):
#             self.stream.stop()
#             self.stream.close()


async def main():
    pc = RTCPeerConnection(RTCConfiguration(iceServers=[]))
    done = asyncio.Event()
    video_track = TestVideo()
    # audio_track = TestAudio()

    @pc.on('connectionstatechange')
    async def state_changed():
        if pc.connectionState in ('failed', 'closed'):
            done.set()

    try:
        await video_track.start_capture()
        pc.addTrack(video_track)
        # await audio_track.start_capture()
        # pc.addTrack(audio_track)
        await pc.setLocalDescription(await pc.createOffer())
        async with aiohttp.ClientSession(timeout=aiohttp.ClientTimeout(total=15)) as session:
            async with session.post(URL, json={
                'sdp': pc.localDescription.sdp,
                'type': pc.localDescription.type,
                'host_id': HOST_ID,
                'src_ip': socket.gethostbyname(socket.gethostname())
            }) as response:
                response.raise_for_status()
                answer = await response.json()
        await pc.setRemoteDescription(RTCSessionDescription(**answer))
        await done.wait()
    finally:
        video_track.stop()
        # audio_track.stop()
        await pc.close()


if __name__ == '__main__':
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        pass
