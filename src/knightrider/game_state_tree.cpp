#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkHeld : public CDaviRC {};

// As in small_methods2.cpp: the change of the state above this one.
class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held);
};

// The walks over the tree of game states. That the class is CDaviGameState is ours (LIKELY: it is counted, and
// the walks use the table slots that only the game states have filled in). Member and function names are ours.
class CDaviGameState : public CDaviRC {
public:
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual bool Unk0x1c(int p_unk0, int p_unk1, int p_unk2);
    virtual bool Unk0x20(int p_unk0, int p_unk1, int p_unk2);
    virtual bool Unk0x24(int p_unk0, int p_unk1, int p_unk2);
    virtual bool Unk0x28(int p_unk0, int p_unk1, int p_unk2);
    virtual bool Unk0x2c(int p_unk0, int p_unk1, int p_unk2);
    virtual bool Unk0x30(int p_unk0, int p_unk1, int p_unk2, int p_unk3);
    virtual bool Unk0x34(int p_unk0, int p_unk1, int p_unk2, int p_unk3);
    virtual bool Unk0x38(int p_unk0, int p_unk1);
    virtual bool Unk0x3c(int p_unk0, int p_unk1);

    void Unk0x004beb00();
    bool Unk0x004bec10(int p_unk0, int p_unk1, int p_unk2);
    bool Unk0x004bed80(int p_unk0, int p_unk1, int p_unk2);
    bool Unk0x004beef0(int p_unk0, int p_unk1, int p_unk2);
    bool Unk0x004bf070(int p_unk0, int p_unk1, int p_unk2);
    bool Unk0x004bf1f0(int p_unk0, int p_unk1, int p_unk2);
    bool Unk0x004bf370(int p_unk0, int p_unk1, int p_unk2, int p_unk3);
    bool Unk0x004bf4f0(int p_unk0, int p_unk1, int p_unk2, int p_unk3);
    bool Unk0x004bf670(int p_unk0, int p_unk1);
    bool Unk0x004bf7b0(int p_unk0, int p_unk1);

    // FUNCTION: KNIGHTRIDER 0x004bebf0
    CDaviRCPtr<CDaviGameState> GetChild() const { return m_child; }
    CDaviRCPtr<CDaviGameState> GetNext() const { return m_next; }
    bool IsUnk0x24Bit0() const { return m_unk0x24Bit0; }
    bool IsUnk0x24Bit1() const { return m_unk0x24Bit1; }
    bool IsUnk0x24Bit2() const { return m_unk0x24Bit2; }

    CDaviRCPtr<CDaviGameState> GetDeepest()
    {
        CDaviRCPtr<CDaviGameState> state = this;
        while (state.Get() && state->GetChild() != 0) {
            state = state->GetChild();
        }
        return state;
    }

    CDaviRCPtr<CDaviGameState> m_next;  // 0x08
    CDaviRCPtr<CDaviGameState> m_child; // 0x0c
    int m_unk0x10;                      // 0x10
    int m_unk0x14[4];                   // 0x14
    unsigned int m_unk0x24Bit0 : 1;     // 0x24
    unsigned int m_unk0x24Bit1 : 1;
    unsigned int m_unk0x24Bit2 : 1;
};

// Takes every state above this one away, the topmost first.
// FUNCTION: KNIGHTRIDER 0x004beb00
void CDaviGameState::Unk0x004beb00()
{
    CDaviGameState* state = GetDeepest().Get();
    while (state != this) {
        CDaviGameState* next = state->GetNext().Get();
        state = next;
        reinterpret_cast<CUnkCallee0x004be8a0*>(state)->Unk0x004be8a0(-1, 0);
    }
}

// FUNCTION: KNIGHTRIDER 0x004bec10
bool CDaviGameState::Unk0x004bec10(int p_unk0, int p_unk1, int p_unk2)
{
    CDaviRCPtr<CDaviGameState> state = GetDeepest();
    while (state != 0) {
        if (state->Unk0x1c(p_unk0, p_unk1, p_unk2)) {
            return true;
        }
        if (state->IsUnk0x24Bit0()) {
            return false;
        }
        state = state->GetNext();
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004bed80
bool CDaviGameState::Unk0x004bed80(int p_unk0, int p_unk1, int p_unk2)
{
    CDaviRCPtr<CDaviGameState> state = GetDeepest();
    while (state != 0) {
        if (state->Unk0x20(p_unk0, p_unk1, p_unk2)) {
            return true;
        }
        if (state->IsUnk0x24Bit0()) {
            return false;
        }
        state = state->GetNext();
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004beef0
bool CDaviGameState::Unk0x004beef0(int p_unk0, int p_unk1, int p_unk2)
{
    CDaviRCPtr<CDaviGameState> state = GetDeepest();
    while (state != 0) {
        if (state->Unk0x24(p_unk0, p_unk1, p_unk2)) {
            return true;
        }
        if (state->IsUnk0x24Bit1()) {
            return false;
        }
        state = state->GetNext();
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004bf070
bool CDaviGameState::Unk0x004bf070(int p_unk0, int p_unk1, int p_unk2)
{
    CDaviRCPtr<CDaviGameState> state = GetDeepest();
    while (state != 0) {
        if (state->Unk0x28(p_unk0, p_unk1, p_unk2)) {
            return true;
        }
        if (state->IsUnk0x24Bit1()) {
            return false;
        }
        state = state->GetNext();
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004bf1f0
bool CDaviGameState::Unk0x004bf1f0(int p_unk0, int p_unk1, int p_unk2)
{
    CDaviRCPtr<CDaviGameState> state = GetDeepest();
    while (state != 0) {
        if (state->Unk0x2c(p_unk0, p_unk1, p_unk2)) {
            return true;
        }
        if (state->IsUnk0x24Bit1()) {
            return false;
        }
        state = state->GetNext();
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004bf370
bool CDaviGameState::Unk0x004bf370(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
{
    CDaviRCPtr<CDaviGameState> state = GetDeepest();
    while (state != 0) {
        if (state->Unk0x30(p_unk0, p_unk1, p_unk2, p_unk3)) {
            return true;
        }
        if (state->IsUnk0x24Bit2()) {
            return false;
        }
        state = state->GetNext();
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004bf4f0
bool CDaviGameState::Unk0x004bf4f0(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
{
    CDaviRCPtr<CDaviGameState> state = GetDeepest();
    while (state != 0) {
        if (state->Unk0x34(p_unk0, p_unk1, p_unk2, p_unk3)) {
            return true;
        }
        if (state->IsUnk0x24Bit2()) {
            return false;
        }
        state = state->GetNext();
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004bf670
bool CDaviGameState::Unk0x004bf670(int p_unk0, int p_unk1)
{
    CDaviRCPtr<CDaviGameState> state = GetDeepest();
    while (state != 0) {
        if (state->Unk0x38(p_unk0, p_unk1)) {
            return true;
        }
        state = state->GetNext();
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004bf7b0
bool CDaviGameState::Unk0x004bf7b0(int p_unk0, int p_unk1)
{
    CDaviRCPtr<CDaviGameState> state = GetDeepest();
    while (state != 0) {
        if (state->Unk0x3c(p_unk0, p_unk1)) {
            return true;
        }
        state = state->GetNext();
    }
    return false;
}

// TEMPLATE: KNIGHTRIDER 0x004b4340
// CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>
