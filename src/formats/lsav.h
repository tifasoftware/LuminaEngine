#pragma once

#include <cstdint>
static const char *LUMINA_ENGINE_DEMO_ID = "infitechppc.luminademo";

struct LSAVHeader {
    char magic[4];
    char gameID[256];
    char currMap[64];
    char music[64];

    int16_t charX;
    int16_t charY;
    int16_t scrnX;
    int16_t scrnY;
};

class LSAVLoader {
  public:
    LSAVLoader() : file("") {}
    LSAVLoader(const char *file);
    LSAVHeader *load();

  private:
    const char *file;
    void convertEndianess(LSAVHeader *lsav);
};

class LSAVWriter {
  public:
    LSAVWriter() : file("") {}
    LSAVWriter(const char *file);
    int write(LSAVHeader *header);

  private:
    void convertEndianess(LSAVHeader *lsav);
    const char *file;
};
