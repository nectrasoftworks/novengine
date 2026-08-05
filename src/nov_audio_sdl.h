#ifndef NOV_AUDIO_SDL_H
#define NOV_AUDIO_SDL_H

/* Optional physical-output adapter. Failure is non-fatal for headless runs. */
int nov_audio_sdl_init(void);
void nov_audio_sdl_pump(void);
void nov_audio_sdl_shutdown(void);

#endif
