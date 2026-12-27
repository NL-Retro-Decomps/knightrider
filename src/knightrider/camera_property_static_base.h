// The class name CDaviCameraPropertyStatic is the game's (from its RTTI). The other names are ours.

#ifndef CAMERA_PROPERTY_STATIC_BASE_H
#define CAMERA_PROPERTY_STATIC_BASE_H

#include "davi_string.h"

struct CameraTargetState;

class CDaviCameraPropertyStatic {
public:
    CDaviCameraPropertyStatic(const DaviString& p_name);
    virtual ~CDaviCameraPropertyStatic();

    // LIKELY a member of this class: the derived classes call it with their own this pointer.
    CameraTargetState* Unk0x004076e0(void* p_unk);
};

#endif
