import asyncio
import socket
import time
import aiohttp
import uuid
import cv2
import sounddevice as sd
from aiortc import (
    RTCConfiguration,
    RTCPeerConnection,
    RTCSessionDescription,
    VideoStreamTrack,
    AudioStreamTrack,
)
from av import VideoFrame, AudioFrame

URL = 'http://172.16.50.168:6060/offer'
HOST_ID = f'{socket.gethostname()}-{uuid.getnode():012x}'

SAMPLE_RATE = 48000
CHANNELS = 1
SAMPLES_PER_FRAME = 960  # 20ms ved 48000 Hz


class TestVideo(VideoStreamTrack):
    def __init__(self):
        super().__init__()
        self.index = 0
        self.started = time.monotonic()

    async def start_capture(self):
        self.cap = cv2.VideoCapture(0)
        is_opened = self.cap.isOpened()
        while not is_opened:
            self.cap.release()
            self.cap = cv2.VideoCapture(0)
            is_opened = self.cap.isOpened()
            await asyncio.sleep(1)

    async def recv(self):
        pts, time_base = await self.next_timestamp()

        ret, image = await asyncio.to_thread(self.cap.read)
        if not ret:
            raise RuntimeError("Failed to read frame from camera")

        self.index += 1
        frame = VideoFrame.from_ndarray(image, format='bgr24')
        frame.pts = pts
        frame.time_base = time_base
        return frame


class TestAudio(AudioStreamTrack):
    def __init__(self):
        super().__init__()
        self.queue = asyncio.Queue()
        self.loop = asyncio.get_running_loop()

    def _audio_callback(self, indata, frames, time_info, status):
        if status:
            print(status)
        self.loop.call_soon_threadsafe(self.queue.put_nowait, indata.copy())

    async def start_capture(self):
        self.stream = sd.InputStream(
            samplerate=SAMPLE_RATE,
            channels=CHANNELS,
            dtype='int16',
            blocksize=SAMPLES_PER_FRAME,
            callback=self._audio_callback,
        )
        self.stream.start()

    async def recv(self):
        pts, time_base = await self.next_timestamp()

        audio_data = await self.queue.get()
        if audio_data is None:
            raise RuntimeError("Failed to read audio frame")

        frame = AudioFrame.from_ndarray(audio_data.T, format='s16', layout='mono')
        frame.pts = pts
        frame.time_base = time_base
        frame.sample_rate = SAMPLE_RATE
        return frame

    def stop(self):
        super().stop()
        if hasattr(self, 'stream'):
            self.stream.stop()
            self.stream.close()


async def main():
    pc = RTCPeerConnection(RTCConfiguration(iceServers=[]))
    done = asyncio.Event()
    video_track = TestVideo()
    audio_track = TestAudio()

    @pc.on('connectionstatechange')
    async def state_changed():
        if pc.connectionState in ('failed', 'closed'):
            done.set()

    try:
        await video_track.start_capture()
        pc.addTrack(video_track)
        await audio_track.start_capture()
        pc.addTrack(audio_track)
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
        if hasattr(video_track, 'cap'):
            video_track.cap.release()
        audio_track.stop()
        await pc.close()


if __name__ == '__main__':
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        pass
