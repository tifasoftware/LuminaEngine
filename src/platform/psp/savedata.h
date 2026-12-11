#pragma once
#include <platform/platform.h>

#ifdef PLATFORM_PSP

#include <formats/lsav.h>
#include <pspdisplay.h>
#include <psptypes.h>
#include <pspuser.h>
#include <psputility.h>

static const char LuminaPSPEncKey[] =
    "QTAK319JQKJ952H"; // Key to encrypt or decrypt savedata

class LuminaPSPSave {
  public:
    static int SaveToMS(LSAVHeader *lsav);
    static int LoadFromMS(LSAVHeader *lsav);

  private:
    static int ShowPSPUtility(PspUtilitySavedataMode mode, LSAVHeader *lsav);
};

#endif
