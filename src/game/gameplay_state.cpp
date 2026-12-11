#include "gameplay_state.h"

#include <cstdlib>
#include <cstring>

#include "common/types.h"
#include "common/utils.h"
#include "formats/lsav.h"

#include <platform/platform.h>

#ifdef PLATFORM_PSP
#include <platform/psp/savedata.h>
#endif

GamePlayState::GamePlayState() {
    overlay = nullptr;

    party = new Party();
}

GamePlayState::~GamePlayState() {
    if (overlay != nullptr)
        delete overlay;
    if (party != nullptr)
        delete party;
}

void GamePlayState::RequestMapChange(const char *newMapName) {
    wantNewState = true;
    newMap = true;
    strncpy(lastMapName, mapName, 63); // copy current into last
    strncpy(mapName, newMapName, 63);
}

void GamePlayState::RequestSwitchState(GameState newState) {
    newGameState = newState;
    wantNewState = true;
}

void GamePlayState::RequestRunScript(const char *scriptName) {
    strncpy(nextScript, scriptName, 63);
    wantCallScript = true;
}

void GamePlayState::DispatchOverlay(Overlay *ov) {
    if (overlay != nullptr)
        delete overlay;
    overlay = ov;
}

int GamePlayState::LoadFromFile(const char *file) {
    LSAVLoader loader = LSAVLoader(file);
    LSAVHeader *lsav = loader.load();

    if (!lsav || lsav == nullptr)
        return -1;

    int r = LoadFromLSAV(lsav);

    delete lsav;

    return r;
}

int GamePlayState::LoadFromLSAV(LSAVHeader *lsav) {
    if (strncmp(lsav->magic, "LSAV", 4) != 0)
        return -1;
    if (strncmp(lsav->gameID, LUMINA_ENGINE_DEMO_ID, 255) != 0)
        return -1;

    this->characterX = lsav->charX;
    this->characterY = lsav->charY;
    this->screenX = lsav->scrnX;
    this->screenY = lsav->scrnY;

    strncpy(mapName, lsav->currMap, 63);
    strncpy(music, lsav->music, 63);

    newMap = false;
    newGameState = WORLD;
    introShown = true;
    wantNewState = true;

    return 0;
}

int GamePlayState::SaveToFile(const char *file) {
    LSAVWriter writer = LSAVWriter(file);
    LSAVHeader *lsav = (LSAVHeader *)malloc(sizeof(LSAVHeader));

    if (!lsav) {
        return -1;
    }

    SaveToLSAV(lsav);

    writer.write(lsav);
    free(lsav);
    return 0;
}

void GamePlayState::SaveToLSAV(LSAVHeader *lsav) {
    strncpy(lsav->magic, "LSAV", 4);
    strncpy(lsav->gameID, LUMINA_ENGINE_DEMO_ID, 255);

    lsav->charX = this->characterX;
    lsav->charY = this->characterY;
    lsav->scrnX = this->screenX;
    lsav->scrnY = this->screenY;

    strncpy(lsav->currMap, mapName, 63);
    strncpy(lsav->music, music, 63);
}

void GamePlayState::RequestChangeMusic(const char *newMusic) {
    if (strcmp(music, newMusic) != 0 && strcmp(music, "") != 0) {
        strncpy(music, newMusic, sizeof(music) - 1);
        wantNewMusic = true;
    }
}

void GamePlayState::RequestStartMenu(MenuClass mc) {
    if (gameState != MENU) {
        newGameState = MENU;
    }
    wantNewState = true;
    activeMenu = mc;
}

int GamePlayState::LoadFromFile(int slot) {
#ifdef PLATFORM_PSP
    LSAVHeader *lsav = (LSAVHeader *)malloc(sizeof(LSAVHeader));
    int r = LuminaPSPSave::LoadFromMS(lsav);

    if (r == 0) {
        r = LoadFromLSAV(lsav);
    }

    delete lsav;

    return r;
#else
    return LoadFromFile(LuminaUtils::saveSlotPath(slot).c_str());
#endif
}

int GamePlayState::SaveToFile(int slot) {
#ifdef PLATFORM_PSP
    LSAVHeader *lsav = (LSAVHeader *)malloc(sizeof(LSAVHeader));
    SaveToLSAV(lsav);

    delete lsav;

    return LuminaPSPSave::SaveToMS(lsav);
#else
    return SaveToFile(LuminaUtils::saveSlotPath(slot).c_str());
#endif
}

void GamePlayState::ResetGame() {

    if (overlay != nullptr)
        delete overlay;
    if (party != nullptr)
        delete party;

    overlay = nullptr;

    party = new Party();

    InitGame();
}

void GamePlayState::InitGame() {
    RequestChangeMusic("bgm0.ogg");

    newMap = true;
    introShown = false;

    strncpy(lastMapName, "start", 63); // copy current into last
    strncpy(mapName, "scrolltest.lmap", 63);
    strncpy(nextScript, "", 63);

    RequestStartMenu(MAIN_MENU);
}
