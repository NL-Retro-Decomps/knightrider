// The class names are the game's (from its RTTI). The other names are ours.

#include "camera_property_static_base.h"

struct CameraTargetState {
    char m_unk0x000[0x3b0];
    char m_unk0x3b0;
};

class CAppCameraPropertyStaticDisableKitt : public CDaviCameraPropertyStatic {
public:
    void Unk0x00438e50(void* p_unk);
    void Unk0x00438e70(void* p_unk);

public:
    virtual ~CAppCameraPropertyStaticDisableKitt();
};

// FUNCTION: KNIGHTRIDER 0x00438e50
void CAppCameraPropertyStaticDisableKitt::Unk0x00438e50(void* p_unk)
{
    CameraTargetState* state = CDaviCameraPropertyStatic::Unk0x004076e0(p_unk);
    state->m_unk0x3b0 = 0;
}

// FUNCTION: KNIGHTRIDER 0x00438e70
void CAppCameraPropertyStaticDisableKitt::Unk0x00438e70(void* p_unk)
{
    CameraTargetState* state = CDaviCameraPropertyStatic::Unk0x004076e0(p_unk);
    state->m_unk0x3b0 = 1;
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00438df0
CAppCameraPropertyStaticDisableKitt::~CAppCameraPropertyStaticDisableKitt()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00438dd0
// CAppCameraPropertyStaticDisableKitt::`scalar deleting destructor'

#pragma auto_inline(on)
