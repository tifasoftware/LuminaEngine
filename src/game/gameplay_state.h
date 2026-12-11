#pragma once
#include "../vgui/overlays/overlay.h"
#include "common/types.h"
#include "entities/party.h"
#include <formats/lsav.h>

class GamePlayState {
  public:
    GamePlayState();
    ~GamePlayState();

    int characterX = 0;
    int characterY = 0;
    int screenX = 0;
    int screenY = 0;

    void moveCharacter(int x, int y) {
        characterX += x;
        characterY += y;
    }
    void moveScreen(int x, int y) {
        screenX += x;
        screenY += y;
    }

    void RequestSwitchState(GameState newState);
    void RequestMapChange(const char *newMapName);
    void RequestRunScript(const char *scriptName);
    void RequestChangeMusic(const char *newMusic);
    void RequestStartMenu(MenuClass mc);

    void DispatchOverlay(Overlay *ov);
    Overlay *GetOverlay() { return overlay; }

    int LoadFromFile(const char *file);
    int LoadFromFile(int slot);
    int SaveToFile(const char *file);
    int SaveToFile(int slot);

    int LoadFromLSAV(LSAVHeader *lsav);
    void SaveToLSAV(LSAVHeader *lsav);

    void ResetGame();
    void InitGame();

    GameState gameState = MENU;
    GameState newGameState = MENU;
    bool wantNewState = false;
    bool inTransition = true;
    bool wantCallScript = false;
    bool wantNewMusic = false;
    bool newMap = false;

    char mapName[64] = "scrolltest.lmap";
    char nextScript[64] = "";
    char lastMapName[64] = "start";
    char music[64] = "bgm0.ogg";

    MenuClass activeMenu = PAUSE_MENU;
    MenuClass prevMenu = MAIN_MENU;

    Overlay *overlay;

    Party *party;

    bool introShown = false;

    bool unpauseScript = false;
};
