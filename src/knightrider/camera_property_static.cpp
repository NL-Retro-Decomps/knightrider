// The class names are the game's (from its RTTI). The other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CameraStaticEffect : public CDaviRC {
public:
    void Unk0x004884d0();
};

class CAppCameraPropertyStaticDebugInfo {
public:
    void Unk0x004043e0(int p_unused, int p_value);

private:
    char m_unk0x04[0xc];
    CameraStaticEffect* m_unk0x10;

public:
    virtual ~CAppCameraPropertyStaticDebugInfo();
};

// FUNCTION: KNIGHTRIDER 0x004043e0
void CAppCameraPropertyStaticDebugInfo::Unk0x004043e0(int p_unused, int p_value)
{
    if (p_value == 1) {
        m_unk0x10->Unk0x004884d0();
    }
}

// As far as the destructor below shows it: it calls the destructor of this class (0x40af7c).
class CAppCameraPropertyStaticDummy {
public:
    virtual ~CAppCameraPropertyStaticDummy();

    char m_unk0x04[0x8];
};

// VTABLE: KNIGHTRIDER 0x0060e674
class CAppCameraPropertyStaticMissionResultView : public CAppCameraPropertyStaticDummy {
public:
    void Unk0x0040b460(int p_unused, int p_value);

private:
    CDaviRCPtr<CDaviRC> m_unk0x0c; // 0x0c: a CameraStaticEffect

public:
    virtual ~CAppCameraPropertyStaticMissionResultView();
};

// FUNCTION: KNIGHTRIDER 0x0040b460
void CAppCameraPropertyStaticMissionResultView::Unk0x0040b460(int p_unused, int p_value)
{
    if (p_value == 1) {
        static_cast<CameraStaticEffect*>(m_unk0x0c.Get())->Unk0x004884d0();
    }
}

class CAppCameraPropertyStaticKittInfo {
public:
    void Unk0x00404aa0(int p_unk);

private:
    void Unk0x00404510(int p_unk);

    char m_unk0x04[0x8];
    bool m_unk0x0c;

public:
    virtual ~CAppCameraPropertyStaticKittInfo();
};

// FUNCTION: KNIGHTRIDER 0x00404aa0
void CAppCameraPropertyStaticKittInfo::Unk0x00404aa0(int p_unk)
{
    if (!m_unk0x0c) {
        Unk0x00404510(p_unk);
    }
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00404060
CAppCameraPropertyStaticDebugInfo::~CAppCameraPropertyStaticDebugInfo()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00404040
// CAppCameraPropertyStaticDebugInfo::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x00404470
CAppCameraPropertyStaticKittInfo::~CAppCameraPropertyStaticKittInfo()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00404450
// CAppCameraPropertyStaticKittInfo::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0040af50
CAppCameraPropertyStaticMissionResultView::~CAppCameraPropertyStaticMissionResultView()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0040af30
// CAppCameraPropertyStaticMissionResultView::`scalar deleting destructor'

#pragma auto_inline(on)
