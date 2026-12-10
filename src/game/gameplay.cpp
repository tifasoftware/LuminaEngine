#include <common/utils.h>
#include <game/gameplay.h>
#include <platform/platform.h>

#ifdef PLATFORM_3DS
#include "3ds.h"
#endif

#ifdef PLATFORM_PC
#include <platform/pc/args.h>
#endif

#ifdef PLATFORM_PS2
#include <platform/ps2.h>
#endif

#ifdef PLATFORM_ANDROID
#include <platform/mobile/mdisplay.h>
#endif

GamePlay::GamePlay() {
#ifdef PLATFORM_3DS
    romfsInit();
#endif
#ifdef PLATFORM_PS2
    _reset_IOP();
    init_ps2_filesystem_driver();
#endif
#ifdef LIB_SDL1
    SDL_Init(SDL_INIT_EVERYTHING);
    SDL_InitSubSystem(SDL_INIT_JOYSTICK);
    SDL_JoystickEventState(SDL_ENABLE);
#else
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER);
#endif

    // Enable png support for SDL2_image
    IMG_Init(IMG_INIT_PNG);

#ifdef PLATFORM_PSP
    window = SDL_CreateWindow("window", SDL_WINDOWPOS_UNDEFINED,
                              SDL_WINDOWPOS_UNDEFINED, 480, 272, 0);
#endif
#ifdef PLATFORM_PC
    window = SDL_CreateWindow("Lumina Engine", SDL_WINDOWPOS_UNDEFINED,
                              SDL_WINDOWPOS_UNDEFINED, SCREEN_W * SCREEN_SCALE,
                              SCREEN_H * SCREEN_SCALE, 0);
    SDL_SetWindowFullscreen(window, 0);
    SDL_RaiseWindow(window);
    SDL_SetWindowInputFocus(window);
#endif

#ifdef PLATFORM_ANDROID
    window = SDL_CreateWindow(
        "Lumina Engine", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
        MobileDisplay::GetScreenWidth(), MobileDisplay::GetScreenHeight(), 0);
    SDL_SetWindowFullscreen(window, 1);
#endif

#ifdef PLATFORM_3DS
    window = SDL_CreateWindow("window", SDL_WINDOWPOS_UNDEFINED,
                              SDL_WINDOWPOS_UNDEFINED, SCREEN_W, SCREEN_H, 0);
    SDL_ShowCursor(SDL_DISABLE);
#endif
#if defined(PLATFORM_DREAMCAST) || defined(PLATFORM_GAMECUBE) ||               \
    defined(PLATFORM_PS2) || defined(PLATFORM_XBOX)
    window = SDL_CreateWindow("window", 0, 0, SCREEN_W, SCREEN_H,
                              SDL_WINDOW_FULLSCREEN);
    SDL_ShowCursor(SDL_DISABLE);
#endif

    snd = new SoundSystem();
    r = new Renderer(window);
    r->BindSoundSystem(snd);

    snd->startMusic("bgm0.ogg");

    Splash();

    gps = new GamePlayState();
    controller = new Controller();

#if (defined(PLATFORM_PC) && defined(USER_LIGHTNING)) ||                       \
    defined(PLATFORM_ANDROID)
    osc = new OnScreenControls(r);
    controller->ConnectOSC(osc, r->GetWidth(), r->GetHeight());
#endif

    SDL_BP_SetClearColor(r->getRenderer(), 0, 150, 255);

    for (int i = 0; i < 60; i++) {
        r->clear();
        // f->Render(1.0f / FRAME_RATE);
        r->present();
        LuminaUtils::LuminaDelay(REDRAW_DELAY);
    }

    strncpy(gps->lastMapName, "start", sizeof(gps->lastMapName) - 1);
    gps->newMap = true;

#ifdef PLATFORM_PC
    if (CurrentArguments::args->autoStartGameEnabled()) {
        gps->gameState = WORLD;
        gps->newGameState = WORLD;
        WorldStart();
    } else {
        gps->activeMenu = MAIN_MENU;
        MenuStart();
    }
#else
    gps->activeMenu = MAIN_MENU;
    MenuStart();
#endif
}

void GamePlay::Exit() {
#if (defined(PLATFORM_PC) && defined(USER_LIGHTNING)) ||                       \
    defined(PLATFORM_ANDROID)
    delete osc;
#endif
    snd->shutdown();
    r->shutdown();
    delete controller;
    delete snd;
    delete r;
    delete f;
    delete gps;

#ifdef PLATFORM_3DS
    romfsExit();
#endif
#ifdef LIB_SDL1

    Mix_CloseAudio();
    Mix_Quit();
    IMG_Quit();
#endif
    SDL_DestroyWindow(window);
    SDL_Quit();

#ifdef PLATFORM_3DS
    aptExit();
#endif
}

void GamePlay::GameLoop() {
    if (!gps->inTransition) {
        switch (gps->gameState) {
        case WORLD:
            WorldDraw();
            break;

        case BATTLE:
            BattleDraw();
            break;

        case CINEMATIC:
            break;

        case MENU:
            MenuDraw();
            break;

        case EXIT:
            break;
        }
        if (gps->wantNewMusic)
            ChangeMusic();
    }
    LuminaUtils::LuminaDelay(REDRAW_DELAY);
}

bool GamePlay::gameRunning() {
    if (gps->gameState == EXIT)
        return false;
    return true;
}

void GamePlay::SwitchState() {
    GameState oldState = gps->gameState;
    gps->gameState = TRANSITION;
    switch (oldState) {
    case WORLD:
        WorldExit();
        break;

    case MENU:
        MenuExit();
        break;

    case BATTLE:
        BattleExit();
        break;

    default:
        break;
    }

    r->clear();
    r->present();
    LuminaUtils::LuminaDelay(200);

    switch (gps->newGameState) {
    case WORLD:
        WorldStart();
        break;

    case MENU:
        MenuStart();
        break;

    case BATTLE:
        BattleStart();
        break;

    default:
        break;
    }

    gps->gameState = gps->newGameState;
    gps->wantNewState = false;
}

void GamePlay::ChangeMusic(const char *newMusic) {
    if (strcmp(gps->music, newMusic) != 0 && strcmp(gps->music, "") != 0) {
        strncpy(gps->music, newMusic, sizeof(gps->music) - 1);
        snd->stopMusic();
        snd->startMusic(gps->music);
    }
}

void GamePlay::ChangeMusic() {
    snd->stopMusic();
    snd->startMusic(gps->music);
    gps->wantNewMusic = false;
}
