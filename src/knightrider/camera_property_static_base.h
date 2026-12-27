// CDaviCameraProperty and CDaviCameraPropertyStatic. The class names and their bases are the game's (from its
// RTTI). The other names are ours.

#ifndef CAMERA_PROPERTY_STATIC_BASE_H
#define CAMERA_PROPERTY_STATIC_BASE_H

#include "davi_rc.h"
#include "davi_string.h"

struct CameraTargetState;

// VTABLE: KNIGHTRIDER 0x0060ee0c
class CDaviCameraProperty : public CDaviRC {
public:
    CDaviCameraProperty();
    CDaviCameraProperty(const DaviString& p_name);
    virtual ~CDaviCameraProperty();

    DaviString m_unk0x08; // 0x08
};

// VTABLE: KNIGHTRIDER 0x0060eef8
class CDaviCameraPropertyStatic : public CDaviCameraProperty {
public:
    CDaviCameraPropertyStatic();
    CDaviCameraPropertyStatic(const DaviString& p_name);
    virtual ~CDaviCameraPropertyStatic();

    // LIKELY a member of this class: the derived classes call it with their own this pointer.
    CameraTargetState* Unk0x004076e0(void* p_unk);
};

#endif
