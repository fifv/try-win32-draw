#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <math.h>

#pragma comment(lib, "winmm.lib")

#define SAMPLE_RATE     44100
#define NUM_CHANNELS    2
#define BITS_PER_SAMPLE 16
#define BUFFER_SIZE     44100 // 1 second of audio

HWAVEOUT hWaveOut;
short buffer[2][BUFFER_SIZE];
int currentBuffer = 0;

// Callback to handle buffer completion
void CALLBACK waveOutProc(HWAVEOUT hwo, UINT uMsg, DWORD_PTR dwInstance, DWORD_PTR dwParam1, DWORD_PTR dwParam2) {
    if (uMsg == WOM_DONE) {
        // Requeue the buffer to continue playback
        WAVEHDR *finishedHdr = (WAVEHDR *)dwParam1;
        waveOutWrite(hWaveOut, finishedHdr, sizeof(WAVEHDR));
    }
}

// Generate a simple sine wave (optional)
void generateSineWave(short *buffer, int samples, const double frequency, const double volume) {
    const auto maxAmplitude = 32767.0; // Max amplitude for 16-bit PCM
    const auto amplitude = maxAmplitude * volume;
    auto phase = 0.0;
    auto phaseIncrement = 2.0 * 3.141592653589793 * frequency / SAMPLE_RATE;

    for (int i = 0; i < samples; i++) {
        buffer[i] = (short)(amplitude * sin(phase));
        phase += phaseIncrement;
        if (phase >= 2.0 * 3.141592653589793) {
            phase -= 2.0 * 3.141592653589793;
        }
    }
}

// Initialize and play the audio
int main() {
    auto waveFormat = WAVEFORMATEX{
        .wFormatTag = WAVE_FORMAT_PCM,
        .nChannels = NUM_CHANNELS,
        .nSamplesPerSec = SAMPLE_RATE,
        .nAvgBytesPerSec = SAMPLE_RATE * NUM_CHANNELS * (BITS_PER_SAMPLE / 8),
        .nBlockAlign = NUM_CHANNELS * (BITS_PER_SAMPLE / 8),
        .wBitsPerSample = BITS_PER_SAMPLE,
        .cbSize = 0,
    };

    // Open the wave out device
    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &waveFormat, (DWORD_PTR)waveOutProc, 0, CALLBACK_FUNCTION) != MMSYSERR_NOERROR) {
        printf("Error: Unable to open audio device.\n");
        return 1;
    }

    // Fill both buffers with audio data
    generateSineWave(buffer[0], BUFFER_SIZE, 18.0, 0.1); // 440 Hz sine wave
    memcpy(buffer[1], buffer[0], BUFFER_SIZE * sizeof(short));

    WAVEHDR waveHdr[2];

    // Prepare and queue the buffers
    for (int i = 0; i < 2; i++) {
        waveHdr[i].lpData = (LPSTR)buffer[i];
        waveHdr[i].dwBufferLength = BUFFER_SIZE * sizeof(short);
        waveHdr[i].dwFlags = 0;
        waveHdr[i].dwLoops = 0;
        printf("Playing..\n");

        if (waveOutPrepareHeader(hWaveOut, &waveHdr[i], sizeof(WAVEHDR)) != MMSYSERR_NOERROR) {
            printf("Error: Unable to prepare buffer.\n");
            return 1;
        }

        // Start playing
        if (waveOutWrite(hWaveOut, &waveHdr[i], sizeof(WAVEHDR)) != MMSYSERR_NOERROR) {
            printf("Error: Unable to write to buffer.\n");
            return 1;
        }
    }

    // Keep the application running while audio is playing
    printf("Playing... Press any key to stop.\n");
    getchar();

    // Stop playback and clean up
    waveOutReset(hWaveOut);
    for (int i = 0; i < 2; i++) {
        waveOutUnprepareHeader(hWaveOut, &waveHdr[i], sizeof(WAVEHDR));
    }
    waveOutClose(hWaveOut);

    return 0;
}
