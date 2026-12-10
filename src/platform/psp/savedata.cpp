#include <platform/platform.h>

#ifdef PLATFORM_PSP
#include <platform/psp/savedata.h>

LuminaPSPSave::ShowPSPUtility(int mode) {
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
    strncpy(savedata->key, key, sizeof(savedata->key));
#endif

    strcpy(savedata->gameName, "LuminaEngine");
    strcpy(savedata->saveName, "slot0");

    savedata->saveNameList = nameMultiple;

    strcpy(savedata->fileName, "SLOT0.LSAV");

    savedata->dataBuf = malloc(DATABUFLEN);
    savedata->dataBufSize = DATABUFFLEN;
    savedata->dataSize = DATABUFFLEN;

    if (mode == PSP_UTILITY_SAVEDATA_LISTSAVE) {
        // LSAV WRITER HERE

        strcpy(saveData->sfoParam.title, "Lumina Engine");
        strcpy(saveData->sfoParam.savedataTitle, "Slot 0");
        strcpy(saveData->sfoParam.detail, "yo mamas house");
        savedata->sfoParam.parentalLevel = 1;

        // No icon1
        savedata->icon1FileData.buf = NULL;
        savedata->icon1FileData.bufSize = 0;
        savedata->icon1FileData.size = 0;

        savedata->pic1FileData.buf =
            pic1; // We need to figure out how to load this;
        savedata->pic1FileData.bufSize = size_pic1;
        savedata->pic1FileData.size = size_pic1;

        savedata->icon0FileData.buf = icon0;
        savedata->icon0FileData.bufSize = size_icon0;
        savedata->icon0FileData.size = size_icon0;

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
    } else
        (mode == PSP_UTILITY_SAVEDATA_LISTLOAD) {
            // LSAV READER HERE
        }
}

LuminaPSPSave::SaveToMS() {
    return ShowPSPUtility(PSP_UTILITY_SAVEDATA_LISTSAVE);
}

LuminaPSPSave::LoadFromMS() {
    return ShowPSPUtility(PSP_UTILITY_SAVEDATA_LISTLOAD);
}

#endif
