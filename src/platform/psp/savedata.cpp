#include <cstddef>
#include <platform/platform.h>

#ifdef PLATFORM_PSP
#include <cstring>
#include <formats/lsav.h>
#include <platform/psp/savedata.h>
#include <stdio.h>
#include <stdlib.h>

int LuminaPSPSave::ShowPSPUtility(PspUtilitySavedataMode mode,
                                  LSAVHeader *lsav) {
    SceUtilitySavedataParam *savedata = new SceUtilitySavedataParam();
    PspUtilitySavedataListSaveNewData newData;

    char *titleShow = "New Save";

    char nameMultiple[][20] = // End list with ""
        {"0000", "0001", "0002", "0003", "0004", ""};

    savedata->base.size = sizeof(SceUtilitySavedataParam);

    savedata->base.language = PSP_SYSTEMPARAM_LANGUAGE_ENGLISH;
    savedata->base.buttonSwap = PSP_UTILITY_ACCEPT_CROSS;
    savedata->base.graphicsThread = 0x11;
    savedata->base.accessThread = 0x13;
    savedata->base.fontThread = 0x12;
    savedata->base.soundThread = 0x10;

    savedata->mode = mode;
    savedata->overwrite = 1;
    savedata->focus = PSP_UTILITY_SAVEDATA_FOCUS_LATEST;

#if defined(_PSP_FW_VERSION) && _PSP_FW_VERSION >= 200
    strncpy(savedata->key, LuminaPSPEncKey, sizeof(savedata->key));
#endif

    strcpy(savedata->gameName, "LuminaEngine");
    strcpy(savedata->saveName, "slot0");

    savedata->saveNameList = nameMultiple;

    strcpy(savedata->fileName, "SLOT0.LSAV");

    int DATABUFLEN = sizeof(*lsav);
    savedata->dataBuf = malloc(DATABUFLEN);
    savedata->dataBufSize = DATABUFLEN;
    savedata->dataSize = DATABUFLEN;

    if (mode == PSP_UTILITY_SAVEDATA_LISTSAVE) {

        memset(savedata->dataBuf, 0, DATABUFLEN);
        memcpy(savedata->dataBuf, lsav, DATABUFLEN);

        strcpy(savedata->sfoParam.title, "Lumina Engine");
        strcpy(savedata->sfoParam.savedataTitle, "Slot 0");
        strcpy(savedata->sfoParam.detail, "yo mamas house");
        savedata->sfoParam.parentalLevel = 1;

        // No icon1
        savedata->icon1FileData.buf = NULL;
        savedata->icon1FileData.bufSize = 0;
        savedata->icon1FileData.size = 0;

        /*
        savedata->pic1FileData.buf = pic1;
        savedata->pic1FileData.bufSize = size_pic1;
        savedata->pic1FileData.size = size_pic1;

        savedata->icon0FileData.buf = icon0;
        savedata->icon0FileData.bufSize = size_icon0;
        savedata->icon0FileData.size = size_icon0;
        */

        savedata->pic1FileData.buf = NULL;
        savedata->pic1FileData.bufSize = 0;
        savedata->pic1FileData.size = 0;

        savedata->icon0FileData.buf = NULL;
        savedata->icon0FileData.bufSize = 0;
        savedata->icon0FileData.size = 0;

        // No snd0
        savedata->snd0FileData.buf = NULL;
        savedata->snd0FileData.bufSize = 0;
        savedata->snd0FileData.size = 0;

        // set title
        newData.title = titleShow;

        savedata->newData = &newData;

        savedata->focus =
            PSP_UTILITY_SAVEDATA_FOCUS_FIRSTEMPTY; // If saving, set inital
                                                   // focus to the first empty
                                                   // slot
    }

    sceUtilitySavedataInitStart(savedata);

    bool running = true;

    while (running) {
        switch (sceUtilitySavedataGetStatus()) {
        case PSP_UTILITY_DIALOG_VISIBLE:
            sceUtilitySavedataUpdate(1);
            break;

        case PSP_UTILITY_DIALOG_QUIT:
            sceUtilitySavedataShutdownStart();
            break;
        case PSP_UTILITY_DIALOG_FINISHED:
            if (mode == PSP_UTILITY_SAVEDATA_LISTLOAD) {
                memset(lsav, 0, DATABUFLEN);
                memcpy(lsav, savedata->dataBuf, DATABUFLEN);
            }
            break;
        case PSP_UTILITY_DIALOG_NONE:
            running = false;
        }

        sceDisplayWaitVblankStart();
    }

    delete savedata;
    return 0;
}

int LuminaPSPSave::SaveToMS(LSAVHeader *lsav) {
    return ShowPSPUtility(PSP_UTILITY_SAVEDATA_LISTSAVE, lsav);
}

int LuminaPSPSave::LoadFromMS(LSAVHeader *lsav) {
    return ShowPSPUtility(PSP_UTILITY_SAVEDATA_LISTLOAD, lsav);
}

#endif
