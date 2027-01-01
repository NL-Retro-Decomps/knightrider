// Constructors of the game states. The class names and their bases are the game's (from its RTTI); the other
// names are ours. The first argument of a state is LIKELY a number that says what it starts with.

#include "countdown.h"
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "zeroed.h"

// What a state holds on to, LIKELY the state that follows it.
class CUnkHeld : public CDaviRC {
public:
    // The pointer to the member LIKELY only serves the match: it keeps the compiler from putting the function in place.
    void DeleteThisByCall() { (this->*(&CDaviRC::DeleteThis))(); }
    void ReleaseByCall()
    {
        if (--m_refs == 0) {
            DeleteThisByCall();
        }
    }

    CDaviRCPtr<CUnkHeld> m_next; // 0x08
};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // matched in small_methods2.cpp
};

class CUnk0x0051da00 {
public:
    void Unk0x0051da00(); // matched in small_methods2.cpp
};

// The settings of a menu line. name guessed
class CUnkStateLabel {
public:
    CUnkStateLabel();

    DaviString m_text; // 0x00
    int m_unk0x04;     // 0x04
    int m_unk0x08;     // 0x08
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0052dfc0
CUnkStateLabel::CUnkStateLabel()
{
    m_text = "";
    m_unk0x04 = 5;
    m_unk0x08 = 0;
}
#pragma auto_inline(on)

// VTABLE: KNIGHTRIDER 0x00612d54
class CDaviGameState : public CDaviRC {
public:
    CDaviGameState(int p_state, CDaviRCPtr<CUnkHeld> p_held);
    virtual ~CDaviGameState();

    int m_unk0x08;
    CUnkPreset<int> m_unk0x0c;
    int m_step;  // 0x10: as in menu_window_state_building.cpp
    bool m_done; // 0x14: the same
    bool m_unk0x15;
    CUnkPreset<int> m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004be6f0
CDaviGameState::CDaviGameState(int p_state, CDaviRCPtr<CUnkHeld> p_held)
    : m_unk0x08(0), m_unk0x0c(0), m_done(false), m_unk0x15(false), m_unk0x18(0), m_unk0x1c(0), m_unk0x20(0),
      m_unk0x24(0)
{
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(p_state, p_held);
}

class CAppGameState : public CDaviGameState {
public:
    CAppGameState(int p_state, CDaviRCPtr<CUnkHeld> p_held);

    CUnkZeroed<int> m_unk0x28;
};

// FUNCTION: KNIGHTRIDER 0x0040b5c0
CAppGameState::CAppGameState(int p_state, CDaviRCPtr<CUnkHeld> p_held)
    : CDaviGameState(p_state, p_held)
{
}
#pragma auto_inline(on)

class CAppGameStateLoading : public CAppGameState {
public:
    CAppGameStateLoading();

    int m_unk0x2c;
    CUnkZeroed<int> m_unk0x30;
    int m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    int m_unk0x40;
    bool m_unk0x44;
};

// FUNCTION: KNIGHTRIDER 0x0040e7f0
CAppGameStateLoading::CAppGameStateLoading()
    : CAppGameState(0, CDaviRCPtr<CUnkHeld>()), m_unk0x2c(0), m_unk0x34(0), m_unk0x38(0), m_unk0x3c(0),
      m_unk0x40(0), m_unk0x44(false)
{
    reinterpret_cast<CUnk0x0051da00*>(this)->Unk0x0051da00();
}

// VTABLE: KNIGHTRIDER 0x0060e880
class CAppGameStateMain : public CAppGameState {
public:
    CAppGameStateMain();

    CUnkZeroed<int> m_unk0x2c;
    bool m_unk0x30;
    CUnkStateLabel m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x00413e50
CAppGameStateMain::CAppGameStateMain()
    : CAppGameState(0, CDaviRCPtr<CUnkHeld>()), m_unk0x30(true)
{
    reinterpret_cast<CUnk0x0051da00*>(this)->Unk0x0051da00();
}

class CAppGameStateSubmission : public CAppGameState {
public:
    CAppGameStateSubmission(int p_unk);

    int m_unk0x2c;
    int m_unk0x30;
    int m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    CUnkPreset<int> m_unk0x40;
};

// FUNCTION: KNIGHTRIDER 0x00418140
CAppGameStateSubmission::CAppGameStateSubmission(int p_unk)
    : CAppGameState(0, CDaviRCPtr<CUnkHeld>()), m_unk0x2c(p_unk), m_unk0x30(0), m_unk0x34(0), m_unk0x40(-1)
{
    reinterpret_cast<CUnk0x0051da00*>(this)->Unk0x0051da00();
}

class CAppGameStatePlaying : public CAppGameState {
public:
    CAppGameStatePlaying(int p_unk);

    int m_unk0x2c;
    int m_unk0x30;
    CUnkZeroed<int> m_unk0x34;
    bool m_unk0x38;
};

// FUNCTION: KNIGHTRIDER 0x00415c00
CAppGameStatePlaying::CAppGameStatePlaying(int p_unk)
    : CAppGameState(0, CDaviRCPtr<CUnkHeld>()), m_unk0x2c(p_unk), m_unk0x30(0), m_unk0x38(false)
{
    reinterpret_cast<CUnk0x0051da00*>(this)->Unk0x0051da00();
}

// VTABLE: KNIGHTRIDER 0x0060e730
class CAppGameStateGame : public CAppGameState {
public:
    CAppGameStateGame();
    virtual ~CAppGameStateGame(); // game_state_game_end.cpp

    int m_unk0x2c;
    int m_unk0x30;
    int m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    CUnkPreset<int> m_unk0x40;
    int m_unk0x44;
    int m_unk0x48;
    int m_unk0x4c;
    DaviString m_unk0x50;
    int m_unk0x54;
    int m_unk0x58;
};

// FUNCTION: KNIGHTRIDER 0x0040db10
CAppGameStateGame::CAppGameStateGame()
    : CAppGameState(1, CDaviRCPtr<CUnkHeld>()), m_unk0x2c(0), m_unk0x30(0), m_unk0x34(0), m_unk0x38(0), m_unk0x40(-1),
      m_unk0x44(0), m_unk0x48(0), m_unk0x4c(0), m_unk0x54(0), m_unk0x58(0)
{
}

// What this holds on to counts its references itself; its release does not mark the count.
class CUnkVideoPart {
public:
    virtual ~CUnkVideoPart();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00613c4c
class CDaviVideoGameState : public CDaviGameState {
public:
    CDaviVideoGameState(const DaviString& p_video);
    virtual ~CDaviVideoGameState() {}

    DaviString m_video; // 0x28
    CDaviRCPtr<CUnkVideoPart> m_unk0x2c;
    CDaviRCPtr<CDaviRC> m_unk0x30;
};

// SYNTHETIC: KNIGHTRIDER 0x004e2080
// CDaviVideoGameState::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004e2040
CDaviVideoGameState::CDaviVideoGameState(const DaviString& p_video)
    : CDaviGameState(0, CDaviRCPtr<CUnkHeld>()), m_video(p_video)
{
}

class CAppGameStateLegalText : public CAppGameState {
public:
    CAppGameStateLegalText(int p_unk);
    virtual ~CAppGameStateLegalText();

    void Unk0x0040e5b0(int p_unk);

    int m_unk0x2c;
    CDaviRCPtr<CDaviRC> m_text; // 0x30
    int m_unk0x34;
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0040e5b0
void CAppGameStateLegalText::Unk0x0040e5b0(int p_unk)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0040e3e0
CAppGameStateLegalText::CAppGameStateLegalText(int p_unk)
    : CAppGameState(0, CDaviRCPtr<CUnkHeld>()), m_unk0x34(0)
{
    m_done = false;
    Unk0x0040e5b0(p_unk);
    m_unk0x2c = 0;
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(1, CDaviRCPtr<CUnkHeld>());
}

class CDaviGameClock {
public:
    CDaviGameClock(float p_maxStep); // base_derived_constructors.cpp
    virtual ~CDaviGameClock();

    char m_unk0x04[0x34 - 4];
};

class CAppGameStatePause : public CAppGameState {
public:
    CAppGameStatePause(CDaviRCPtr<CUnkHeld> p_next, int p_unk);
    virtual ~CAppGameStatePause();

    void Unk0x00415750(int p_unk); // pause_state_start.cpp

    CDaviRCPtr<CUnkHeld> m_unk0x2c;
    char m_unk0x30[8];
    CUnkZeroed<int> m_unk0x38;
    int m_unk0x3c;
    CDaviGameClock m_clock; // 0x40
    int m_unk0x74;
    int m_unk0x78;
    bool m_unk0x7c;
    char m_unk0x7d[0xb0 - 0x7d];
    int m_unk0xb0;
};

// FUNCTION: KNIGHTRIDER 0x004152f0
CAppGameStatePause::CAppGameStatePause(CDaviRCPtr<CUnkHeld> p_next, int p_unk)
    : CAppGameState(0, CDaviRCPtr<CUnkHeld>()), m_unk0x2c(p_next), m_unk0x3c(0), m_clock(0.2f),
      m_unk0x74(0), m_unk0x78(0), m_unk0x7c(false), m_unk0xb0(0)
{
    m_done = false;
    Unk0x00415750(p_unk);
}

class CMemoryCardGameState : public CDaviGameState {
public:
    CMemoryCardGameState(int p_unk0, CUnkHeld* p_unk1, CUnkHeld* p_unk2, int p_unk3);
    virtual ~CMemoryCardGameState();

    void Unk0x00533920(); // card_state_steps.cpp

    bool m_unk0x28;
    int m_unk0x2c;
    CDaviRCPtr<CUnkHeld> m_unk0x30;
    CDaviRCPtr<CUnkHeld> m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    int m_unk0x40;
    bool m_unk0x44;
    int m_unk0x48;
};

#pragma auto_inline(off)
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00532ba0
CMemoryCardGameState::CMemoryCardGameState(int p_unk0, CUnkHeld* p_unk1, CUnkHeld* p_unk2, int p_unk3)
    : CDaviGameState(-1, CDaviRCPtr<CUnkHeld>()), m_unk0x28(false), m_unk0x2c(p_unk0), m_unk0x30(p_unk1),
      m_unk0x34(p_unk2), m_unk0x38(0), m_unk0x3c(0), m_unk0x40(0), m_unk0x44(false), m_unk0x48(p_unk3)
{
    Unk0x00533920();
}

class CUnk0x004ddfc0 {
public:
    CUnk0x004ddfc0(); // davi_language.cpp
    virtual ~CUnk0x004ddfc0();

    int m_unk0x00[3];
};

class CUnk0x005327f0 {
public:
    void Unk0x005327f0(); // small_methods2.cpp
};

// VTABLE: KNIGHTRIDER 0x00616744
class CMCMessageGameState : public CDaviGameState {
public:
    CMCMessageGameState();

    bool m_unk0x28;
    int m_unk0x2c;
    DaviString m_unk0x30;
    CUnkPreset<bool> m_unk0x34;
    CUnkCountdown m_unk0x38;
    CUnk0x004ddfc0 m_unk0x48;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x005323f0
CMCMessageGameState::CMCMessageGameState()
    : CDaviGameState(-1, CDaviRCPtr<CUnkHeld>()), m_unk0x28(false), m_unk0x2c(-1), m_unk0x34(false),
      m_unk0x38(g_unk0x00613b5c)
{
    reinterpret_cast<CUnk0x005327f0*>(this)->Unk0x005327f0();
}
#pragma auto_inline(on)

// The object a message keeps, which marks itself before it goes.
struct CUnkMessageTarget {
    virtual ~CUnkMessageTarget();
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkMessageTargetRef {
    CUnkMessageTargetRef(CUnkMessageTarget* p_object) : m_object(p_object) {}
    ~CUnkMessageTargetRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    void Reset()
    {
        if (m_object) {
            m_object->Release();
        }
        m_object = 0;
    }

    CUnkMessageTarget* m_object;
};

class CUnkScriptSpeaker {
public:
    CUnkScriptSpeaker(); // mission_compiler.cpp
    void Unk0x004e83e0(); // leaf_methods_three.cpp

    static CUnkScriptSpeaker* Get()
    {
        extern CUnkScriptSpeaker* g_unk0x0065bbf0;
        if (!g_unk0x0065bbf0) {
            g_unk0x0065bbf0 = new CUnkScriptSpeaker;
        }
        return g_unk0x0065bbf0;
    }

    char m_unk0x00[0x50];
};

class CSndEngine {
public:
    void Unk0x004d2f20(); // sound_engine_destructor.cpp
    void Unk0x004d2ec0(); // leaf_methods_three.cpp
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

// VTABLE: KNIGHTRIDER 0x00617324
class CAppGameStateMCMessage : public CMCMessageGameState {
public:
    CAppGameStateMCMessage();
    virtual ~CAppGameStateMCMessage();

    char m_unk0x58[0x68 - 0x58];
    CUnkMessageTargetRef m_unk0x68; // 0x68
    int m_unk0x6c;
    int m_unk0x70;
    float m_unk0x74;
    bool m_unk0x78;
    CUnkPreset<int> m_unk0x7c;
    int m_unk0x80;
};

// FUNCTION: KNIGHTRIDER 0x0053f4e0
CAppGameStateMCMessage::CAppGameStateMCMessage()
    : m_unk0x68(0), m_unk0x6c(0), m_unk0x74(-1.0f), m_unk0x78(false), m_unk0x7c(-1), m_unk0x80(-1)
{
}

// SYNTHETIC: KNIGHTRIDER 0x0053f510
// CAppGameStateMCMessage::`scalar deleting destructor'

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0053f530
CAppGameStateMCMessage::~CAppGameStateMCMessage()
{
    m_unk0x68.Reset();
    m_unk0x6c = 0;
    if (m_unk0x78) {
        CUnkScriptSpeaker::Get()->Unk0x004e83e0();
        reinterpret_cast<CSndEngine*>(g_unk0x0065b5f4)->Unk0x004d2f20();
        reinterpret_cast<CSndEngine*>(g_unk0x0065b5f4)->Unk0x004d2ec0();
    }
}
#pragma auto_inline(on)

// VTABLE: KNIGHTRIDER 0x00612cec
class CDaviGameLevelStateCreateObjects : public CDaviGameState {
public:
    CDaviGameLevelStateCreateObjects(CDaviRCPtr<CUnkHeld> p_level);
    virtual ~CDaviGameLevelStateCreateObjects();

    CDaviRCPtr<CUnkHeld> m_level; // 0x28
    int m_unk0x2c;
    int m_unk0x30;
    int m_unk0x34;
    int m_unk0x38;
    CUnkPreset<int> m_unk0x3c;
    int m_unk0x40;
    bool m_unk0x44;
    int m_unk0x48;
    int m_unk0x4c;
    int m_unk0x50;
    int m_unk0x54;
    CUnkPreset<int> m_unk0x58;
    int m_unk0x5c;
    int m_unk0x60;
};

// FUNCTION: KNIGHTRIDER 0x004b6040
CDaviGameLevelStateCreateObjects::CDaviGameLevelStateCreateObjects(CDaviRCPtr<CUnkHeld> p_level)
    : CDaviGameState(0, CDaviRCPtr<CUnkHeld>()), m_level(p_level), m_unk0x2c(0), m_unk0x30(0), m_unk0x34(0),
      m_unk0x38(0), m_unk0x3c(0), m_unk0x40(0), m_unk0x44(false), m_unk0x48(-1), m_unk0x4c(0), m_unk0x50(0),
      m_unk0x54(0), m_unk0x58(0), m_unk0x5c(0), m_unk0x60(0)
{
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(1, CDaviRCPtr<CUnkHeld>());
}

// What the state owns and deletes: CDaviMenuControlTreeNode, for which see menu_window_state_building.cpp.
class CUnkOwnedByState {
public:
    virtual ~CUnkOwnedByState();
};

// SYNTHETIC: KNIGHTRIDER 0x004a2760
// CDaviMenuStateCreateWindow::`scalar deleting destructor'

struct CUnkTextInfo;

// A counted pointer whose end lets go through a call of DeleteThis (0x00401c20).
struct CUnkHeldByCall {
    CUnkHeldByCall(const CDaviRCPtr<CUnkHeld>& p_other) : m_object(p_other.Get())
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkHeldByCall()
    {
        if (m_object) {
            m_object->ReleaseByCall();
        }
    }

    void operator=(CUnkHeld* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkHeld* m_object; // 0x00
};

// menu_window_state_building.cpp has the work of this state, and a declaration of its own with the same names of members;
// it says why there are two. There m_level, m_lines, m_type and m_window have the types that the work shows.
// VTABLE: KNIGHTRIDER 0x00612458
class CDaviMenuStateCreateWindow : public CDaviGameState {
public:
    CDaviMenuStateCreateWindow(CDaviRCPtr<CUnkHeld> p_level, int p_type);
    virtual ~CDaviMenuStateCreateWindow()
    {
        for (int i = 0; i < m_tree.Count(); i++) {
            delete m_tree[i];
        }
        m_tree.Clear(false);
        m_level = 0;
        m_lines = 0;
    }
    virtual void Unk0x004a3080(const CUnkTextInfo* p_info); // vtable+0x04

    CUnkHeldByCall m_level;              // 0x28
    DaviArray<CUnkOwnedByState*> m_tree; // 0x2c
    CDaviRCPtr<CUnkHeld> m_lines;        // 0x38
    int m_type;                          // 0x3c: a pointer
    int m_window;                        // 0x40: a pointer
    int m_count;                         // 0x44
    int m_next;                          // 0x48
};

// FUNCTION: KNIGHTRIDER 0x004a26e0
CDaviMenuStateCreateWindow::CDaviMenuStateCreateWindow(CDaviRCPtr<CUnkHeld> p_level, int p_type)
    : CDaviGameState(0, CDaviRCPtr<CUnkHeld>()), m_level(p_level), m_type(p_type), m_window(0), m_count(0), m_next(0)
{
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(1, CDaviRCPtr<CUnkHeld>());
}

class CUnkFading {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10(float p_value);
    virtual void V14();
    virtual void V18();
    virtual void V1c(float p_value);

    void Unk0x00509c20(const struct CUnkFrameTime* p_time);

    char m_unk0x04[0x10 - 4];
    float m_gas; // 0x10: LIKELY, as m_unk0x10 in vehicle_controller_strategy.h
    char m_unk0x14[0x80 - 0x14];
    bool m_fading;  // 0x80
    float m_first;  // 0x84
    float m_second; // 0x88
};

struct CUnkFrameTime {
    char m_unk0x00[4];
    float m_delta; // 0x04
};

extern const float g_unk0x0060e420;

// Lets two factors grow with time until one of them reaches one.
// FUNCTION: KNIGHTRIDER 0x00509c20
void CUnkFading::Unk0x00509c20(const CUnkFrameTime* p_time)
{
    float delta = p_time->m_delta;
    float step = delta * 2.75f;
    if (m_fading) {
        float gas = m_gas;
        V10(gas * m_first);
        V1c(m_second);
        float first = m_first += step;
        float second = m_second += step;
        if (first > g_unk0x0060e420 || second > g_unk0x0060e420) {
            m_fading = false;
            m_first = 1.0f;
            m_second = 1.0f;
        }
    }
}

class CDaviMenuWindow {
public:
    void Unk0x004a5ed0(); // menu_window_focus.cpp
    void Unk0x004a6070();
};

struct CUnkPress {
    char m_unk0x00[8];
    int m_key; // 0x08
};

struct CUnkPressEvent {
    CUnkPress* m_press; // 0x00
};

class CUnkPressedControl {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c(), V30(), V34(),
        V38(), V3c(), V40(), V44(), V48(), V4c(), V50(), V54();
    virtual bool V58(void* p_first, CUnkPressEvent* p_event, int p_back);
    virtual void V5c(), V60(), V64(), V68(), V6c(), V70(), V74(), V78();
    virtual CUnkPressedControl* V7c();
    virtual void V80(), V84(), V88(), V8c(), V90(), V94();
    virtual void V98(int p_unk);

    bool Unk0x00492a60(void* p_first, CUnkPressEvent* p_event, int p_back);

    CDaviMenuWindow* Window() { return reinterpret_cast<CDaviMenuWindow*>(V7c()); }

    char m_unk0x04[0x42c - 4];
    bool m_unk0x42c; // 0x42c
};

// FUNCTION: KNIGHTRIDER 0x00492a60
bool CUnkPressedControl::Unk0x00492a60(void* p_first, CUnkPressEvent* p_event, int p_back)
{
    switch (p_event->m_press->m_key) {
    case 0:
        m_unk0x42c = false;
        V98(0);
        return true;
    case 0xe:
        if (p_back) {
            Window()->Unk0x004a6070();
        }
        else {
            Window()->Unk0x004a5ed0();
        }
        return true;
    }
    if (V7c() && V7c() != this) {
        return V7c()->V58(p_first, p_event, p_back);
    }
    return false;
}
