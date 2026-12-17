#pragma once
#include <string>

#include "types.h"

class LuminaUtils {
  public:
    static Orientation FlipOrientation(Orientation orientation);
    static bool IsFacingEachOther(Orientation player, Orientation other);
    const char *appendExtension(const char *filename, const char *extension);
    static void LuminaDelay(int ms);
    static std::string osPath(const char *relpath);
    static std::string osPathW(const char *relpath);
    static std::string osPath(std::string file);
    static std::string osPathW(std::string file);
    static std::string saveSlotPath(int slot);

    static bool fileExists(const char *path);
    static bool saveSlotExists(int slot);

    static int RandomInt(int min, int max);
};
