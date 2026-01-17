
extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libswresample/swresample.h>
#include <libavutil/opt.h>
}

#include <windows.h>
#include <mmsystem.h>
#include <print>

// #pragma comment(lib, "winmm.lib")
// #pragma comment(lib, "avformat")

void load_ffmpeg() {
    // av_register_all();  // Initialize FFmpeg
    avformat_network_init(); // If needed for network files
}

// int main() {
//     // AVFormatContext holds the header information from the format (Container)
//     // Allocating memory for this component
//     // http://ffmpeg.org/doxygen/trunk/structAVFormatContext.html
//     AVFormatContext *pFormatContext = avformat_alloc_context();
//     if (!pFormatContext) {
//         std::println("ERROR could not allocate memory for Format Context");
//         // printf("ERROR could not allocate memory for Format Context");
//         return -1;
//     }
//     // avformat_open_input(nullptr,nullptr,nullptr,nullptr);
// }

void play_pcm_with_waveout(uint8_t *buffer, int size) {
    HWAVEOUT hWaveOut;
    WAVEFORMATEX waveFormat;

    waveFormat.wFormatTag = WAVE_FORMAT_PCM;
    waveFormat.nChannels = 2;
    waveFormat.nSamplesPerSec = 44100;
    waveFormat.wBitsPerSample = 16;
    waveFormat.nBlockAlign = (waveFormat.nChannels * waveFormat.wBitsPerSample) / 8;
    waveFormat.nAvgBytesPerSec = waveFormat.nSamplesPerSec * waveFormat.nBlockAlign;
    waveFormat.cbSize = 0;

    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &waveFormat, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) {
        printf("Failed to open waveOut\n");
        return;
    }

    WAVEHDR waveHeader;
    waveHeader.lpData = (LPSTR)buffer;
    waveHeader.dwBufferLength = size;
    waveHeader.dwFlags = 0;
    waveHeader.dwLoops = 0;

    waveOutPrepareHeader(hWaveOut, &waveHeader, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &waveHeader, sizeof(WAVEHDR));

    // Wait until done
    while (!(waveHeader.dwFlags & WHDR_DONE)) {
        Sleep(100);
    }

    waveOutUnprepareHeader(hWaveOut, &waveHeader, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}



int ff() {
    AVFormatContext *fmt_ctx = NULL;
    // AVCodecContext *codec_ctx = NULL;
    // // AVCodec *codec = NULL;
    AVPacket pkt;
    // AVFrame *frame = NULL;
    // SwrContext *swr_ctx = NULL;

    // Open the FLAC file
    if (avformat_open_input(
            &fmt_ctx, "D:/Downloads/百度云/散华礼弥/[EAC] さんかれあ OP - 絵空事／nano.RIPE/絵空事.flac", NULL, NULL
        ) < 0) {
        printf("Could not open file\n");
        return -1;
    }

    // Find stream info
    if (avformat_find_stream_info(fmt_ctx, NULL) < 0) {
        printf("Could not retrieve stream info\n");
        return -1;
    }

    // Find audio stream
    int audio_stream_idx = -1;
    for (int i = 0; i < fmt_ctx->nb_streams; i++) {
        if (fmt_ctx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_AUDIO) {
            audio_stream_idx = i;
            break;
        }
    }
    if (audio_stream_idx == -1) {
        printf("No audio stream found\n");
        return -1;
    }

    // Get codec parameters and find decoder
    AVCodecParameters *codecpar = fmt_ctx->streams[audio_stream_idx]->codecpar;
    auto codec = avcodec_find_decoder(codecpar->codec_id);
    if (!codec) {
        printf("Unsupported codec\n");
        return -1;
    }

    // Allocate and open codec context
    auto codec_ctx = avcodec_alloc_context3(codec);
    avcodec_parameters_to_context(codec_ctx, codecpar);
    if (avcodec_open2(codec_ctx, codec, NULL) < 0) {
        printf("Could not open codec\n");
        return -1;
    }

    // Allocate packet and frame
    av_init_packet(&pkt);
    auto frame = av_frame_alloc();



    uint8_t *output_buffer = NULL;
    int output_buffer_size = 0;

    // auto swr_ctx = swr_alloc_set_opts(
    //     // NULL,
    //     // av_get_default_channel_layout(2), // Stereo output
    //     // AV_SAMPLE_FMT_S16,                // PCM 16-bit output
    //     // codec_ctx->sample_rate,           // Keep the same sample rate
    //     // av_get_default_channel_layout(codec_ctx->channels), codec_ctx->sample_fmt, codec_ctx->sample_rate, 0, NULL
    // );
    // swr_init(swr_ctx);


    // SwrContext *swr_ctx = NULL;
    auto wtf1 = (AVChannelLayout)AV_CHANNEL_LAYOUT_STEREO;
    auto wtf2 = (AVChannelLayout)AV_CHANNEL_LAYOUT_5POINT1;
    // int ret = swr_alloc_set_opts2(
    //     &swr_ctx,                                        // we're allocating a new context
    //     &wtf1,  // out_ch_layout
    //     AV_SAMPLE_FMT_S16,                           // out_sample_fmt
    //     44100,                                       // out_sample_rate
    //     &wtf2, // in_ch_layout
    //     AV_SAMPLE_FMT_FLTP,                          // in_sample_fmt
    //     48000,                                       // in_sample_rate
    //     0,                                           // log_offset
    //     NULL
    // );
    auto swr_ctx = swr_alloc();
    av_opt_set_chlayout(swr_ctx, "in_chlayout", &wtf1, 0);
    av_opt_set_chlayout(swr_ctx, "out_chlayout", &wtf2, 0);
    av_opt_set_int(swr_ctx, "in_sample_rate", 48000, 0);
    av_opt_set_int(swr_ctx, "out_sample_rate", 44100, 0);
    av_opt_set_sample_fmt(swr_ctx, "in_sample_fmt", AV_SAMPLE_FMT_FLTP, 0);
    av_opt_set_sample_fmt(swr_ctx, "out_sample_fmt", AV_SAMPLE_FMT_S16, 0);
    swr_init(swr_ctx);

    // Decode and resample loop
    while (av_read_frame(fmt_ctx, &pkt) >= 0) {
        if (pkt.stream_index == audio_stream_idx) {
            if (avcodec_send_packet(codec_ctx, &pkt) == 0) {
                while (avcodec_receive_frame(codec_ctx, frame) == 0) {
                    int dst_nb_samples = av_rescale_rnd(
                        swr_get_delay(swr_ctx, codec_ctx->sample_rate) + frame->nb_samples, codec_ctx->sample_rate,
                        codec_ctx->sample_rate, AV_ROUND_UP
                    );

                    // Allocate buffer if needed
                    int buf_size = av_samples_get_buffer_size(NULL, 2, dst_nb_samples, AV_SAMPLE_FMT_S16, 1);
                    if (!output_buffer) {
                        output_buffer = (uint8_t *)av_malloc(buf_size);
                        output_buffer_size = buf_size;
                    }

                    // Convert to PCM
                    swr_convert(swr_ctx, &output_buffer, dst_nb_samples, (const uint8_t **)frame->data, frame->nb_samples);

                    // Send buffer to waveOut for playback (see below)
                    play_pcm_with_waveout(output_buffer, buf_size);
                }
            }
        }
        av_packet_unref(&pkt);
    }


    // Cleanup
    av_frame_free(&frame);
    avcodec_free_context(&codec_ctx);
    avformat_close_input(&fmt_ctx);
    swr_free(&swr_ctx);
    av_free(output_buffer);
}

int main() {
    ff();
}