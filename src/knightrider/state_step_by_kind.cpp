// The step of an object that works on a state of the game: what it does goes by the kind of the state. All names are
// ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkKindState : public CDaviRC {
public:
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();

    char m_unk0x08[0x14 - 0x08];
    bool m_done; // 0x14
    char m_unk0x15[0x58 - 0x15];
    int m_kind; // 0x58
};

class CUnkStateTarget {
public:
    void Unk0x0041de70(void* p_state); // leaf_getters_50f.cpp
};

class CUnkStatePause {
public:
    void Unk0x00414ae0(void* p_state); // state_keeper_update.cpp
};

class CUnk0x00414ed0 {
public:
    void Unk0x00414ed0(int p_state); // small_methods2.cpp
};

class CUnkStateScreen {
public:
    void Unk0x00414d10(void* p_unk); // leaf_methods_three.cpp
};

class CUnkTargetScreen {
public:
    void Unk0x00414360(void* p_event); // leaf_methods_three.cpp
};

struct CUnkSavingSource;

class CUnkStateOwner414840 {
public:
    void Unk0x00414770(const CUnkSavingSource* p_source); // next_state_steps.cpp
};

class CUnkKindRunner {
public:
    CDaviRCPtr<CUnkKindState> State() const { return m_state; }
    void Unk0x004146a0(void* p_state);

    char m_unk0x00[0x0c];
    CDaviRCPtr<CUnkKindState> m_state; // 0x0c
    char m_unk0x10[0x2c - 0x10];
    CDaviRCPtr<CDaviRC> m_held; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004146a0
void CUnkKindRunner::Unk0x004146a0(void* p_state)
{
    CUnkKindState* state = State().Get();
    reinterpret_cast<CUnkStateTarget*>(state)->Unk0x0041de70(p_state);
    if (state->m_done) {
        state->Unk0x80();
        switch (state->m_kind) {
        case 4:
            reinterpret_cast<CUnkStatePause*>(this)->Unk0x00414ae0(p_state);
            break;
        case 1:
            reinterpret_cast<CUnk0x00414ed0*>(this)->Unk0x00414ed0(reinterpret_cast<int>(p_state));
            break;
        case 2:
            reinterpret_cast<CUnkStateScreen*>(this)->Unk0x00414d10(p_state);
            break;
        case 0:
            reinterpret_cast<CUnkTargetScreen*>(this)->Unk0x00414360(p_state);
            break;
        default:
            reinterpret_cast<CUnkStateOwner414840*>(this)->Unk0x00414770(static_cast<const CUnkSavingSource*>(p_state));
            break;
        }
        m_held = 0;
    }
}
