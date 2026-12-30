// The class names are the game's (from its RTTI). The other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "camera_property_static_base.h"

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

// VTABLE: KNIGHTRIDER 0x0060e674
class CAppCameraPropertyStaticMissionResultView : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticMissionResultView();
    void Unk0x0040b460(int p_unused, int p_value);

private:
    CDaviRCPtr<CDaviRC> m_unk0x0c; // 0x0c: a CameraStaticEffect
    bool m_unk0x10;

public:
    virtual ~CAppCameraPropertyStaticMissionResultView();
};

// FUNCTION: KNIGHTRIDER 0x0040aef0
CAppCameraPropertyStaticMissionResultView::CAppCameraPropertyStaticMissionResultView()
    : CDaviCameraPropertyStatic(""), m_unk0x10(false)
{
}

// FUNCTION: KNIGHTRIDER 0x0040b460
void CAppCameraPropertyStaticMissionResultView::Unk0x0040b460(int p_unused, int p_value)
{
    if (p_value == 1) {
        static_cast<CameraStaticEffect*>(m_unk0x0c.Get())->Unk0x004884d0();
    }
}

struct CUnkKittSink { // name guessed
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10(int p_first, int p_second);
};

class CUnkVoiceRestarter {
public:
    void Unk0x0041c480();
};

class CAppCameraPropertyStaticKittInfo {
public:
    void Unk0x00404aa0(int p_unk);
    void Unk0x00404ae0(int p_first, int p_message); // name guessed

private:
    void Unk0x00404510(int p_unk);

    char m_unk0x04[0x8];
    bool m_unk0x0c;
    char m_unk0x0d[0xb];
    CUnkKittSink* m_unk0x18;       // name guessed
    CUnkVoiceRestarter* m_unk0x1c; // name guessed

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

// FUNCTION: KNIGHTRIDER 0x00404ae0
void CAppCameraPropertyStaticKittInfo::Unk0x00404ae0(int p_first, int p_message)
{
    if (p_message == 1) {
        m_unk0x18->Unk0x10(p_first, 1);
        m_unk0x1c->Unk0x0041c480();
    }
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// SYNTHETIC: KNIGHTRIDER 0x00404040
// CAppCameraPropertyStaticDebugInfo::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x00404450
// CAppCameraPropertyStaticKittInfo::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0040af50
CAppCameraPropertyStaticMissionResultView::~CAppCameraPropertyStaticMissionResultView()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0040af30
// CAppCameraPropertyStaticMissionResultView::`scalar deleting destructor'

#pragma auto_inline(on)

class CUnkCallee0x00488630 {
public:
    bool Unk0x00488630(const DaviString* p_unk);
};

class CUnkChunkView : public CDaviCameraPropertyStatic {
public:
    void Unk0x00404350(void* p_unk);

    char m_unk0x0c[0x10 - sizeof(CDaviCameraPropertyStatic)];
    CUnkCallee0x00488630* m_output; // 0x10
};

// Shows the number of the chunk the target is in, or "-" outside one.
// FUNCTION: KNIGHTRIDER 0x00404350
void CUnkChunkView::Unk0x00404350(void* p_unk)
{
    DaviString text("");
    text += "Chunk: #";
    char* state = reinterpret_cast<char*>(Unk0x004076e0(p_unk));
    char* chunk = *reinterpret_cast<char**>(state + 0x254);
    if (!chunk) {
        text += "-";
    }
    else {
        text += DaviString::Format("%d", *reinterpret_cast<int*>(chunk + 8));
    }
    m_output->Unk0x00488630(&text);
}

