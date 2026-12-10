#include <cstring>
#include <platform/platform.h>
#include <platform/universalsdl.h>
#include <sound/soundsystem.h>

#include "common/utils.h"

SoundSystem::SoundSystem() {
#ifdef PLATFORM_DREAMCAST
    Mix_OpenAudio(44100, AUDIO_S16LSB, 2, 2048);
#elif defined(PLATFORM_PSP) || defined(PLATFORM_3DS)
    Mix_OpenAudio(22050, MIX_DEFAULT_FORMAT, 2, 2048);
#else
    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);
#endif

    for (int i = 0; i < MAX_SFX; i++) {
        sfxBank[i] = nullptr;
    }

    strncpy(lastSound, "", 64);
}

void SoundSystem::shutdown() {
    unloadAllSFX();
    stopMusic();
    Mix_CloseAudio();
}

void SoundSystem::startMusic(const char *file) {
    if (musicLoaded) {
        stopMusic();
    }
    bgm = Mix_LoadMUS(LuminaUtils::osPath(file).c_str());
    Mix_PlayMusic(bgm, -1);
    Mix_VolumeMusic(64);
    musicLoaded = true;
}

void SoundSystem::stopMusic() {
    if (musicLoaded) {
        Mix_HaltMusic();
        Mix_FreeMusic(bgm);
        musicLoaded = false;
    }
}

int SoundSystem::loadSFX(const char *file) {
    if (sfxCount >= MAX_SFX) {
        sfxCount = 0;
    }

    unloadSFX(sfxCount);

    Mix_Chunk *newSnd = Mix_LoadWAV(file);

    if (newSnd == nullptr) {
        sfxBank[sfxCount] = nullptr;
        return -1;
    }

    sfxBank[sfxCount] = newSnd;

    return sfxCount++;
}

bool SoundSystem::unloadSFX(int index) {
    if (sfxBank[index] == nullptr) {
        return false;
    }
    Mix_FreeChunk(sfxBank[index]);
    sfxBank[index] = nullptr;
    return true;
}

bool SoundSystem::unloadAllSFX() {
    for (int i = 0; i < MAX_SFX; i++) {
        unloadSFX(i);
    }
    return true;
}

void SoundSystem::playSFX(int index) {
    if (index == -1)
        return;
    if (sfxBank[index] != nullptr) {
        Mix_PlayChannel(-1, sfxBank[index], 0);
    }
}

void SoundSystem::playSFX(const char *file) {
    int slot = sfxCount - 1;
    if (strcmp(lastSound, file) != 0) {
        slot = loadSFX(file);
        strncpy(lastSound, file, 64);
    }
    playSFX(slot);
}

void SoundSystem::playSFX(SystemSound sound) {
    switch (sound) {
    case SYSSND_UI_CLICK:
        playSFX("select.wav");
        break;
    case SYSSND_UI_HOVER:
        playSFX("hover.wav");
        break;
    case SYSSND_DIALOGUE:
        playSFX("dialogue.wav");
        break;
    case SYSSND_SYS_DIALOGUE:
        playSFX("sysdial.wav");
        break;
    case SYSSND_UI_BACK:
        playSFX("back.wav");
        break;
    case SYSSND_UI_ERROR:
        playSFX("error.wav");
        break;
    case SYSSND_UI_SAVELOAD:
        playSFX("success.wav");
        break;
    default:
        break;
    }
}
