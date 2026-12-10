#pragma once
#include <platform/platform.h>

#ifdef PLATFORM_PSP

#include <pspdisplay.h>
#include <psptypes.h>
#include <pspuser.h>
#include <psputility.h>

static const char LuminaPSPEncKey[] =
    "QTAK319JQKJ952H"; // Key to encrypt or decrypt savedata

class LuminaPSPSave {
  public:
    static int SaveToMS();
    static int LoadFromMS();

  private:
    static int ShowPSPUtility(int mode);
};

#endif
