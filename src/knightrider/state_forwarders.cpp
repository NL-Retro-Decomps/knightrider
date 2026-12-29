// Functions that pass a counted pointer on: the three kinds of call of an object that keeps which one it
// is busy with, and a factory. CDaviGameObjectCoronaType is the game's name (from its RTTI); names with Unk in
// them, the members and the functions are ours.

#include "davi_rc_ptr.h"

// As in vehicle_factories.cpp: it goes when the last pointer goes.
class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

// Measures time; only how it is used is known.
class CUnkStopwatch {
public:
    CUnkStopwatch();
    float Unk0x004de360();

    char m_unk0x00[0x20];
};

class CUnkPasser {
public:
    virtual void Unk0x00();
    virtual void Unk0x04(CDaviRCPtr<CDaviGameState> p_passed, int p_first);
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18(CDaviRCPtr<CDaviGameState> p_passed, int p_first, int p_second);
    virtual void Unk0x1c(CDaviRCPtr<CDaviGameState> p_passed, int p_first);
    virtual void Unk0x20(CDaviRCPtr<CDaviGameState> p_passed, int p_first);

    void Unk0x004b6c00(CDaviRCPtr<CDaviGameState> p_passed, int p_first);
    void Unk0x004b6c80(CDaviRCPtr<CDaviGameState> p_passed, int p_first, int p_second);
    void Unk0x004b6ce0(CDaviRCPtr<CDaviGameState> p_passed, int p_first);
    void Unk0x004b6d30(CDaviRCPtr<CDaviGameState> p_passed, int p_first);

    char m_unk0x04[0xd - 0x4];
    bool m_unk0x0d; // 0x0d
    int m_unk0x10;  // 0x10: what it is busy with
};

// FUNCTION: KNIGHTRIDER 0x004b6c00
void CUnkPasser::Unk0x004b6c00(CDaviRCPtr<CDaviGameState> p_passed, int p_first)
{
    CUnkStopwatch stopwatch;
    stopwatch.Unk0x004de360();
    Unk0x04(p_passed, p_first);
    stopwatch.Unk0x004de360();
    m_unk0x0d = true;
}

// FUNCTION: KNIGHTRIDER 0x004b6c80
void CUnkPasser::Unk0x004b6c80(CDaviRCPtr<CDaviGameState> p_passed, int p_first, int p_second)
{
    m_unk0x10 = 0;
    Unk0x18(p_passed, p_first, p_second);
}

// FUNCTION: KNIGHTRIDER 0x004b6ce0
void CUnkPasser::Unk0x004b6ce0(CDaviRCPtr<CDaviGameState> p_passed, int p_first)
{
    m_unk0x10 = 1;
    Unk0x1c(p_passed, p_first);
}

// FUNCTION: KNIGHTRIDER 0x004b6d30
void CUnkPasser::Unk0x004b6d30(CDaviRCPtr<CDaviGameState> p_passed, int p_first)
{
    m_unk0x10 = 2;
    Unk0x20(p_passed, p_first);
    m_unk0x10 = 3;
}

class CDaviGameObjectCoronaType {
public:
    void* Unk0x004b8df0(CDaviRCPtr<CDaviGameState> p_passed, int p_first, int p_second, int p_third);
    void* Unk0x004b8ac0(CDaviRCPtr<CDaviGameState> p_passed, int p_first, int p_second, int p_third, int p_fourth);
};

// FUNCTION: KNIGHTRIDER 0x004b8df0
void* CDaviGameObjectCoronaType::Unk0x004b8df0(CDaviRCPtr<CDaviGameState> p_passed, int p_first, int p_second,
                                               int p_third)
{
    return Unk0x004b8ac0(p_passed, p_first, p_second, p_third, 0);
}

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004de320
CUnkStopwatch::CUnkStopwatch()
{
}

extern const float g_unk0x00613b5c;

// The first slot of its table gives the time.
struct CUnkTimeSource {
    virtual float Now();
};

// FUNCTION: KNIGHTRIDER 0x004de360
float CUnkStopwatch::Unk0x004de360()
{
    float now = reinterpret_cast<CUnkTimeSource*>(this)->Now();
    if (*reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0xc) == g_unk0x00613b5c) {
        *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0xc) = now;
        *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x10) = now;
    }
    return (now - *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x10)) * *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x14) + *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0xc);
}

// STUB: KNIGHTRIDER 0x004b8ac0
void* CDaviGameObjectCoronaType::Unk0x004b8ac0(CDaviRCPtr<CDaviGameState> p_passed, int p_first, int p_second,
                                               int p_third, int p_fourth)
{
    return 0;
}
#pragma auto_inline(on)
