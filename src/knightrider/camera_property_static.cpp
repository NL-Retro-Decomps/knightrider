// The class names are the game's (from its RTTI). The other names are ours.

#include "davi_array.h"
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

// This is CAppCameraPropertyStaticDebugInfo: 0x00404350 is vtable+0x0c of 0x0060e560.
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
        int number = *reinterpret_cast<int*>(chunk + 8);
        text += DaviString::Format("%d", number);
    }
    m_output->Unk0x00488630(&text);
}

class CUnkEventLines {
public:
    void Unk0x0048bf90(const DaviString& p_line);
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0048bf90
void CUnkEventLines::Unk0x0048bf90(const DaviString& p_line)
{
}
#pragma auto_inline(on)

struct CUnkEventState {
    char m_unk0x00[0x08];
    DaviArray<DaviString> m_lines; // 0x08
};

class CAppCameraPropertyStaticEventView : public CDaviCameraPropertyStatic {
public:
    void Unk0x00403ca0(float* p_time);

    char m_unk0x0c[0x10 - sizeof(CDaviCameraPropertyStatic)];
    CUnkEventLines* m_list;          // 0x10
    CUnkCallee0x00488630* m_output; // 0x14
    int m_shown;                    // 0x18
    DaviString m_line;              // 0x1c
    float m_blink;                  // 0x20
};

// Adds the events that are new and lets a mark blink behind the last one.
// FUNCTION: KNIGHTRIDER 0x00403ca0
void CAppCameraPropertyStaticEventView::Unk0x00403ca0(float* p_time)
{
    char* state = reinterpret_cast<char*>(Unk0x004076e0(p_time));
    DaviArray<DaviString>& lines = (*reinterpret_cast<CUnkEventState**>(state + 0x494))->m_lines;
    while (m_shown < lines.Count()) {
        m_line = lines[m_shown];
        m_list->Unk0x0048bf90(m_line);
        m_shown++;
    }
    DaviString text;
    for (int i = m_line.Length(); i > 0; i--) {
        text += " ";
    }
    float turns = *p_time / m_blink;
    text += turns - static_cast<int>(turns) >= 0.5f ? "_" : " ";
    m_output->Unk0x00488630(&text);
}
