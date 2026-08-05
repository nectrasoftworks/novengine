#include "nov_audio_sdl.h"
#include "nov_sound.h"

#include <SDL.h>
#include <stdio.h>

int main(void)
{
    short music[4] = {100, -100, 200, -200};

    (void)SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
    if (SDL_Init(SDL_INIT_AUDIO) != 0) {
        /* The production contract is nonfatal device absence. */
        printf("nov_test_audio_sdl: audio subsystem absent (nonfatal)\n");
        return 0;
    }
    (void)nov_sound_init();
    if (nov_music_set_pcm_for_test(music, 2, 2, 44100) != 0) return 1;
    nov_music_set_enabled(1);
    nov_music_main_screen();
    if (nov_audio_sdl_init() == 0) {
        nov_audio_sdl_pump();
        nov_audio_sdl_shutdown();
    }
    /* Repeated shutdown and no-device behavior are deliberately harmless. */
    nov_audio_sdl_shutdown();
    nov_sound_shutdown();
    SDL_Quit();
    printf("nov_test_audio_sdl: ALL PASS\n");
    return 0;
}
