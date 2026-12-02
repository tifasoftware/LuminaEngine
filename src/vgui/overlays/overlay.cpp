#include "overlay.h"

Overlay::Overlay(Renderer *r, IControllable *p) {
    renderer = r;
    sndSystem = r->GetSoundSystem();
    parent = p;

    completed = false;
    engaged = false;
}
