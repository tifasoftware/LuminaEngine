#include <formats/lsav.h>
#include <iostream>
#include <platform/platform.h>
#include <platform/universalsdl.h>
#include <stdio.h>

#ifdef PLATFORM_3DS
#include "3ds.h"
#endif

#include "common/utils.h"

LSAVLoader::LSAVLoader(const char *file) { this->file = file; }

LSAVHeader *LSAVLoader::load() {
    LSAVHeader *lsav = (LSAVHeader *)malloc(sizeof(LSAVHeader));
    if (!lsav) {
        return nullptr;
    }

    FILE *in = fopen(LuminaUtils::osPathW(file).c_str(), "rb");
    if (!in) {
        free(lsav);
#ifdef PLATFORM_3DS
        svcBreak(USERBREAK_PANIC);
#endif
#ifdef PLATFORM_PC
        SDL_Log("Error opening file %s", LuminaUtils::osPathW(file).c_str());
#endif
        return nullptr;
    }
    fread(lsav, sizeof(LSAVHeader), 1, in);
    fclose(in);

#if defined(__BYTE_ORDER) && __BYTE_ORDER == __BIG_ENDIAN ||                   \
    defined(__BIG_ENDIAN__) || defined(__ARMEB__) || defined(__THUMBEB__) ||   \
    defined(__AARCH64EB__) || defined(_MIBSEB) || defined(__MIBSEB) ||         \
    defined(__MIBSEB__)
    convertEndianess(lsav);
#endif

    return lsav;
}

LSAVWriter::LSAVWriter(const char *file) { this->file = file; }

int LSAVWriter::write(LSAVHeader *lsav) {
    if (!lsav) {
        return -1;
    }

#if defined(__BYTE_ORDER) && __BYTE_ORDER == __BIG_ENDIAN ||                   \
    defined(__BIG_ENDIAN__) || defined(__ARMEB__) || defined(__THUMBEB__) ||   \
    defined(__AARCH64EB__) || defined(_MIBSEB) || defined(__MIBSEB) ||         \
    defined(__MIBSEB__)
    convertEndianess(lsav);
#endif

    FILE *out = fopen(LuminaUtils::osPathW(file).c_str(), "wb");
    if (!out) {
        return -1;
    }

    fwrite(lsav, sizeof(LSAVHeader), 1, out);
    fclose(out);

    return 0;
}

void LSAVLoader::convertEndianess(LSAVHeader *lsav) {
    lsav->charX = __builtin_bswap16(lsav->charX);
    lsav->charY = __builtin_bswap16(lsav->charY);
    lsav->scrnX = __builtin_bswap16(lsav->scrnX);
    lsav->scrnY = __builtin_bswap16(lsav->scrnY);
}

void LSAVWriter::convertEndianess(LSAVHeader *lsav) {
    lsav->charX = __builtin_bswap16(lsav->charX);
    lsav->charY = __builtin_bswap16(lsav->charY);
    lsav->scrnX = __builtin_bswap16(lsav->scrnX);
    lsav->scrnY = __builtin_bswap16(lsav->scrnY);
}
