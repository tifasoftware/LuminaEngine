#pragma once
#include <platform/platform.h>

#ifdef PLATFORM_PC
class Arguments {
  public:
    Arguments() {}
    void enableAutoStartGame() { autoStartGame = true; }
    bool autoStartGameEnabled() { return autoStartGame; }

  private:
    bool autoStartGame = false;
};

class CurrentArguments {
  public:
    static Arguments *args;
    static void InitArgs() { args = new Arguments(); }
};
#endif
