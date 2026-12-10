#pragma once
#include <platform/platform.h>
#include <platform/universalsdl.h>

static const int MAX_SFX = 8;

enum SystemSound : uint8_t {
    SYSSND_UI_HOVER,
    SYSSND_UI_CLICK,
    SYSSND_UI_BACK,
    SYSSND_UI_SAVELOAD,
    SYSSND_UI_ERROR,
    SYSSND_DIALOGUE,
    SYSSND_SYS_DIALOGUE
};

class SoundSystem {
  public:
    SoundSystem();
    void shutdown();
    void startMusic(const char *file);
    void pauseMusic();
    void resumeMusic();
    void stopMusic();
    void setMusicVolume(int vol);

    int loadSFX(const char *file);
    bool unloadAllSFX();
    bool unloadSFX(int index);
    void playSFX(int index);
    void playSFX(const char *file);
    void playSFX(SystemSound sound);

  private:
    Mix_Music *bgm;
    Mix_Chunk *sfxBank[MAX_SFX];
    char lastSound[64];
    bool musicLoaded = false;
    int sfxCount = 0;
};
