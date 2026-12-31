// The application starts its mission compiler, once, and gives it the time and itself. The class names are the
// game's (from its RTTI); the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"

class CApplication;

// What the compiler and the state are told.
struct CUnkStartTime {
    float m_first;        // 0x00
    float m_second;       // 0x04
    CApplication* m_from; // 0x08
};

class CAppMissionCompiler : public CDaviRC {
public:
    CAppMissionCompiler();

    void Unk0x00555fe0(const CUnkStartTime& p_time);

    char m_unk0x08[0x74 - 0x08];
    bool m_unk0x74; // 0x74
    char m_unk0x75[0xc0 - 0x75];
};

class CUnkClock {
public:
    void Unk0x004b44f0(); // leaf_methods_thirteen.cpp

    char m_unk0x00[0x20];
    float First() const { return m_first; }
    float Second() const { return m_second; }

    float m_first;  // 0x20
    float m_second; // 0x24
};

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // hundred_byte_methods.cpp
};

class CDaviGameState;

class CUnkStateWindow {
public:
    CDaviGameState* Unk0x00419eb0(); // game_state_forwards.cpp
};

class CUnkStateTarget {
public:
    void Unk0x0041de70(void* p_unk); // leaf_getters_50f.cpp
};

class CApplication {
public:
    void Unk0x0041a260();

    char m_unk0x00[0x3b0];
    CDaviRCPtr<CAppMissionCompiler> m_compiler; // 0x3b0
    CUnkClock m_clock;                          // 0x3b4
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00555fe0
void CAppMissionCompiler::Unk0x00555fe0(const CUnkStartTime& p_time)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0041a260
void CApplication::Unk0x0041a260()
{
    m_clock.Unk0x004b44f0();
    CUnkStartTime time;
    time.m_first = m_clock.First();
    time.m_second = m_clock.Second();
    time.m_from = this;
    if (!m_compiler.Get()) {
        m_compiler = new CAppMissionCompiler;
        bool on = reinterpret_cast<CUnk0x00483ec0*>(this)
                      ->Unk0x00483ec0()
                      ->Unk0x004dc210("DaemonCompiler")
                      ->Unk0x004dca10("GenerateEventMessages", "0")
                      ->Unk0x004dd850()
                      .ToBool();
        if (on) {
            m_compiler->m_unk0x74 = true;
        }
        else {
            m_compiler->m_unk0x74 = false;
        }
    }
    m_compiler->Unk0x00555fe0(time);
    reinterpret_cast<CUnkStateTarget*>(reinterpret_cast<CUnkStateWindow*>(this)->Unk0x00419eb0())
        ->Unk0x0041de70(&time);
}
