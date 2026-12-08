#include <cstdio>
#include <platform/platform.h>
#include <platform/universalsdl.h>
#include <string>

#ifdef PLATFORM_PSP
#include <pspdisplay.h>
#include <pspkernel.h>
#endif
#include "lumina.h"

#ifdef PLATFORM_PC
#include <platform/pc/args.h>
#endif

#ifdef PLATFORM_OSX
#include <limits.h>
#include <unistd.h>
#endif

#ifdef PLATFORM_3DS
#include <3ds.h>
#endif

#ifdef PLATFORM_DREAMCAST
#include <kos.h>
KOS_INIT_FLAGS(INIT_DEFAULT);
#endif

int main(int argc, char *argv[]) {
#ifdef PLATFORM_DREAMCAST
    printf("Hello Lumina\n");
    SDL_SetHint(SDL_HINT_DC_VIDEO_MODE, "SDL_DC_OPENGL_VIDEO");
#endif

#ifdef PLATFORM_ANDROID
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
#endif

#ifdef PLATFORM_PSP
    // freopen("ms0:/log.txt", "w", stdout);
    // setvbuf(stdout, NULL, _IONBF, 0); // unbuffered
    // freopen("ms0:/err.txt", "w", stderr);
#endif

#ifdef PLATFORM_PC
    CurrentArguments::InitArgs();
    if (argc >= 2 && strcmp(argv[1], "--autostart") == 0)
        CurrentArguments::args->enableAutoStartGame();

    if (CurrentArguments::args->autoStartGameEnabled())
        printf("Auto Start Enabled\n");
#endif

    auto gp = new GamePlay();

#ifdef PLATFORM_3DS
    aptSetSleepAllowed(true);

    aptHookCookie hookCookie;
    aptHook(
        &hookCookie,
        [](APT_HookType hook, void *) {
            switch (hook) {
            case APTHOOK_ONSLEEP:
                Mix_PauseMusic();
                Mix_Pause(-1);
                break;
            case APTHOOK_ONWAKEUP:
                Mix_ResumeMusic();
                Mix_Resume(-1);
                break;
            default:
                break;
            }
        },
        nullptr);

    while (gp->gameRunning() && aptMainLoop()) {
        if (aptShouldClose()) {
            gp->Exit();
            return 0;
            break;
        }

        if (!aptIsActive()) {
            // suspended by HOME menu, just wait
            gspWaitForVBlank();
            continue;
        }

        gp->GameLoop();
    }
#else
    while (gp->gameRunning()) {
        gp->GameLoop();
    }
#endif
    gp->Exit();

    return 0;
}
