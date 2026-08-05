#include "nov_audio_sdl.h"

#include "nov_sound.h"

#include <SDL.h>

enum { AUDIO_FRAMES = 1024, AUDIO_TARGET_BYTES = 8192 };

static SDL_AudioDeviceID g_device;

/*
 * Open the one stereo 44.1 kHz output the mixer renders for. A missing
 * or refusing device is non-fatal: the game runs silent, exactly as the
 * PE does when the Sound Manager gives it nothing.
 *
 * PE: none — SDL device glue; the PE talks to the Sound Manager.
 */
int nov_audio_sdl_init(void)
{
    SDL_AudioSpec want, got;

    SDL_zero(want);
    want.freq = 44100;
    want.format = AUDIO_S16SYS;
    want.channels = 2;
    want.samples = AUDIO_FRAMES;
    g_device = SDL_OpenAudioDevice(NULL, 0, &want, &got, 0);
    if (g_device == 0) {
        return -1;
    }
    if (got.freq != want.freq || got.format != want.format ||
        got.channels != want.channels) {
        SDL_CloseAudioDevice(g_device);
        g_device = 0;
        return -1;
    }
    SDL_PauseAudioDevice(g_device, 0);
    return 0;
}

/*
 * Called once per frame: keep about 8 KiB queued so the device never
 * starves between frames, rendering through the deterministic mixer.
 *
 * PE: none — SDL device glue; the PE's mixer runs on its own thread.
 */
void nov_audio_sdl_pump(void)
{
    short pcm[AUDIO_FRAMES * 2];

    if (g_device == 0 ||
        SDL_GetQueuedAudioSize(g_device) >= AUDIO_TARGET_BYTES) {
        return;
    }
    if (nov_sound_mix_s16(pcm, AUDIO_FRAMES) == AUDIO_FRAMES) {
        (void)SDL_QueueAudio(g_device, pcm, (Uint32)sizeof(pcm));
    }
}

/* PE: none — SDL device glue. Safe to call twice or with no device. */
void nov_audio_sdl_shutdown(void)
{
    if (g_device != 0) {
        SDL_ClearQueuedAudio(g_device);
        SDL_CloseAudioDevice(g_device);
        g_device = 0;
    }
}
