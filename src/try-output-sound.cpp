#include <windows.h>
#include <mmsystem.h>
#include <iostream>
#include <numbers>
#include <print>
#include <vector>

int main() {
    
    auto constexpr duration = 1;
    // auto constexpr sampleRate = 48000;
    auto constexpr sampleRate = 44100;

    
    // Open a waveform output device
    auto hWaveOut = HWAVEOUT{};
    auto wf = WAVEFORMATEX{
        .wFormatTag = WAVE_FORMAT_PCM,
        .nChannels = 1,               // Mono
        .nSamplesPerSec = sampleRate,      // 44.1 kHz
        .nAvgBytesPerSec = sampleRate * 2, // 16-bit stereo (even though we're using mono, we need to allocate space)
        .nBlockAlign = 2,
        .wBitsPerSample = 16,
    };


    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &wf, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) {
        std::cerr << "Failed to open wave output device!" << std::endl;
        return 1;
    }

    // Create a silent buffer
    // auto buffer = std::make_unique<int16_t[]>(sampleRate * duration);
    // auto buffer = std::vector<int16_t>(sampleRate * duration, 0);
    int16_t buffer[sampleRate * duration]; // 1 second of silence at 44.1kHz
    for (int i = 0; i < sizeof(buffer) / sizeof(int16_t); ++i) {
    // for (int i = 0; i < buffer.size(); ++i) {
        buffer[i] = 0;
        // buffer.at(i) = 0;
        // buffer[i] = 1000; // Silent audio
        // buffer[i] = 10000;

        // auto frequency = (i / (double)sampleRate * 1500);
        // auto frequency = 180;
        auto frequency = 15;
        // buffer.at(i) = 2000 * sin(i / (double)sampleRate * 2 * std::numbers::pi * frequency);
        buffer[i] = 3 * sin(i / (double)sampleRate * 2 * std::numbers::pi * frequency);

        // if (buffer[i] > 1900) {
        //     // std::println("{}", sin(i / (double)sampleRate * 2 * std::numbers::pi * frequency));
        //     buffer[i] = 1900;
        // }

        // if (i % 2 == 0) {
        //     buffer[i] = 0;

        // } else {
        //     buffer[i] = 5000;
        // }
    }

    auto waveHdr = WAVEHDR{
        .lpData = (LPSTR)buffer,
        .dwBufferLength = sizeof(buffer),
        // .lpData = (LPSTR)buffer.data(),
        // .dwBufferLength = static_cast<DWORD>(buffer.size() * sizeof(buffer[0])),
        .dwFlags = 0,
        .dwLoops = 0,
    };

    // Prepare and write the buffer
    if (waveOutPrepareHeader(hWaveOut, &waveHdr, sizeof(WAVEHDR)) != MMSYSERR_NOERROR) {
        std::cerr << "Failed to prepare the audio buffer!" << std::endl;
        return 1;
    }

    while (true) {

        std::cout << "Playing..." << std::endl;
        if (waveOutWrite(hWaveOut, &waveHdr, sizeof(WAVEHDR)) != MMSYSERR_NOERROR) {
            std::cerr << "Failed to write the audio buffer!" << std::endl;
            return 1;
        }
        // Wait until playback is finished
        while (!(waveHdr.dwFlags & WHDR_DONE)) {
            Sleep(100);
        }

        // getchar();
        // Sleep(1000);
    }
    // while (true) {
    //     Sleep(INFINITE);
    // }


    // Clean up
    waveOutUnprepareHeader(hWaveOut, &waveHdr, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);

    return 0;
}
