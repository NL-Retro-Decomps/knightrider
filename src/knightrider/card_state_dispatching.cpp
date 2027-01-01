// The step of the state of the memory card: what it does in each of its 46 states. CMemoryCardGameState is the game's
// name (from its RTTI); the other names are ours. The steps themselves are in several files, each with a class of its
// own for the same object, and have those names here.

class CUnkStateTarget {
public:
    void Unk0x0041de70(void* p_unk); // leaf_getters_50f.cpp

    char m_unk0x00[0x10];
    int m_state;    // 0x10
    bool m_unk0x14; // 0x14
    char m_unk0x15[0x2c - 0x15];
    int m_unk0x2c; // 0x2c
};

// LIKELY CDaviMemoryCard, the game's name: the table of that class (0x0061331c) has 15 functions too.
class CUnkCardData {
public:
    virtual void V00();
    virtual bool V04();
    virtual unsigned int Size();                      // vtable+0x08
    virtual void Write(void* p_buffer, int* p_check); // vtable+0x0c
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual bool V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual bool V38();
};

// small_methods2.cpp
class CUnk0x005337f0 {
public:
    void Unk0x005337f0();
};

class CUnk0x00533c20 {
public:
    void Unk0x00533c20();
};

// flag_calls.cpp
class CUnk0x00532ff0 {
public:
    void Unk0x00532ff0();
    void Unk0x00533000();
    void Unk0x00533070();
    void Unk0x005330d0();
    void Unk0x00533110();
    void Unk0x005332e0();
    void Unk0x005332f0();
    void Unk0x00533330();
    void Unk0x00533340();
    void Unk0x00533380();
    void Unk0x00533390();
    void Unk0x005333c0();
    void Unk0x005333d0();
    void Unk0x00533400();
    void Unk0x00533420();
    void Unk0x00533460();
    void Unk0x00533490();
    void Unk0x005334a0();
    void Unk0x005334f0();
    void Unk0x00533500();
    void Unk0x00533510();
    void Unk0x00533550();
    void Unk0x00533590();
    void Unk0x005335a0();
    void Unk0x005335e0();
    void Unk0x005335f0();
    void Unk0x00533650();
    void Unk0x00533680();
    void Unk0x00533830();
    void Unk0x005339f0();
    void Unk0x00533ad0();
    void Unk0x00533dc0();
};

// form_and_card_steps.cpp
class CUnkCardSteps {
public:
    void Unk0x00533040();
    void Unk0x00533150();
    void Unk0x00533180();
    void Unk0x00533270();
    void Unk0x005332a0();
};

// state_dispatchers.cpp
class CUnkDispatcher {
public:
    void Unk0x005330b0();
    void Unk0x005334b0();
    void Unk0x005334d0();
    void Unk0x00533630();
    void Unk0x00533660();
};

// leaf_methods_choices.cpp
class CUnk0x00533520 {
public:
    void Unk0x00533250();
    void Unk0x00533520();
};

// sibling_shapes.cpp
class CUnkRecordSender {
public:
    void Unk0x005331e0();
};

// small_passers.cpp
class CUnkMenuLeaver {
public:
    void Unk0x00533410();
};

class CMemoryCardGameState {
public:
    void Unk0x00532cc0(void* p_tick);
    void Step5();
    void Step7();
    void Step27();
    void Step43();

    CUnk0x00532ff0* Flags() { return reinterpret_cast<CUnk0x00532ff0*>(this); }

    char m_unk0x00[0x10];
    int m_state; // 0x10
    char m_unk0x14[0x28 - 0x14];
    // 0x28: set when vtable+0x04 of the card gives false; 0x00533890, 0x00533dc0 and 0x00534060 clear it before they call
    // the card, and 0x005336e0 reads it. Not the m_done of CDaviGameState, which is at 0x14 and which 0x00533830 sets.
    bool m_unk0x28;
    char m_unk0x29[0x2c - 0x29];
    int m_kind;              // 0x2c
    char m_unk0x30[0x34 - 0x30];
    // 0x34: the state of the messages, as the constructor (0x00532ba0) gets a CAppGameStateMCMessage for it in
    // menu_and_state_forwards.cpp. The name m_menu is that of card_state_steps.cpp.
    CUnkStateTarget* m_menu;
    CUnkCardData* m_card;    // 0x38
    char m_unk0x3c[0x44 - 0x3c];
    bool m_unk0x44; // 0x44
};

// FUNCTION: KNIGHTRIDER 0x00532cc0
void CMemoryCardGameState::Unk0x00532cc0(void* p_tick)
{
    if (m_card) {
        m_unk0x28 = m_unk0x28 || !m_card->V04();
        if (m_card->V38()) {
            if (m_kind == 2 || m_kind == 3) {
                m_unk0x44 = true;
            }
            reinterpret_cast<CUnk0x005337f0*>(this)->Unk0x005337f0();
            return;
        }
    }
    if (m_menu->m_state != 1) {
        m_menu->Unk0x0041de70(p_tick);
    }

    CUnk0x00532ff0* flags = reinterpret_cast<CUnk0x00532ff0*>(this);
    CUnkCardSteps* steps = reinterpret_cast<CUnkCardSteps*>(this);
    CUnkDispatcher* dispatcher = reinterpret_cast<CUnkDispatcher*>(this);
    CUnk0x00533520* choices = reinterpret_cast<CUnk0x00533520*>(this);
    switch (m_state) {
    case 0:
        reinterpret_cast<CUnkMenuLeaver*>(this)->Unk0x00533410();
        break;
    case 1:
        flags->Unk0x00533070();
        break;
    case 2:
        steps->Unk0x00533270();
        break;
    case 3:
        dispatcher->Unk0x005334d0();
        break;
    case 4:
        flags->Unk0x005334f0();
        break;
    case 5:
        Step5();
        break;
    case 6:
        dispatcher->Unk0x00533630();
        break;
    case 44:
        flags->Unk0x005334a0();
        break;
    case 45:
        dispatcher->Unk0x005334b0();
        break;
    case 8:
        choices->Unk0x00533250();
        break;
    case 9:
        flags->Unk0x00533550();
        break;
    case 10:
        flags->Unk0x00533590();
        break;
    case 11:
        flags->Unk0x005335a0();
        break;
    case 12:
        flags->Unk0x00532ff0();
        break;
    case 13:
        flags->Unk0x00533000();
        break;
    case 25:
        reinterpret_cast<CUnkRecordSender*>(this)->Unk0x005331e0();
        break;
    case 14:
        flags->Unk0x005333d0();
        break;
    case 15:
        steps->Unk0x00533150();
        break;
    case 16:
        flags->Unk0x005333c0();
        break;
    case 17:
        flags->Unk0x00533400();
        break;
    case 19:
        flags->Unk0x00533500();
        break;
    case 18:
        flags->Unk0x00533510();
        break;
    case 20:
        flags->Unk0x005332e0();
        break;
    case 21:
        flags->Unk0x005332f0();
        break;
    case 22:
        flags->Unk0x005330d0();
        break;
    case 28:
        flags->Unk0x00533110();
        break;
    case 23:
        choices->Unk0x00533520();
        break;
    case 26:
        flags->Unk0x005335e0();
        break;
    case 27:
        Step27();
        break;
    case 24:
        flags->Unk0x005335f0();
        break;
    case 29:
        flags->Unk0x00533680();
        break;
    case 30:
        steps->Unk0x005332a0();
        break;
    case 31:
        dispatcher->Unk0x00533660();
        break;
    case 32:
        flags->Unk0x00533650();
        break;
    case 33:
        steps->Unk0x00533040();
        break;
    case 34:
        flags->Unk0x00533460();
        break;
    case 35:
        steps->Unk0x00533180();
        break;
    case 36:
        flags->Unk0x00533490();
        break;
    case 37:
        flags->Unk0x00533420();
        break;
    case 38:
        flags->Unk0x00533330();
        break;
    case 39:
        flags->Unk0x00533340();
        break;
    case 40:
        flags->Unk0x00533390();
        break;
    case 41:
        dispatcher->Unk0x005330b0();
        break;
    case 42:
        flags->Unk0x00533380();
        break;
    case 43:
        Step43();
        break;
    case 7:
        Step7();
        break;
    }
}

#pragma auto_inline(off)
// The steps of the states 5, 7, 27 and 43 are the same code as those of 3, 19, 21 and 32. STRONGLY SUPPORTED that they are
// functions of their own, which the linker folded: with one function for both, the compiler also puts the two cases of
// the switch together (tried), and in the original each has its own. They have no annotation and must not get one: the
// addresses 0x005334d0, 0x00533500, 0x005332f0 and 0x00533650 belong to the twins in state_dispatchers.cpp and
// flag_calls.cpp. reccmp sees that the linker folded each of these with its twin, so the match of 0x00532cc0 depends on
// those four.
void CMemoryCardGameState::Step5()
{
    if (m_menu->m_unk0x14) {
        if (m_kind == 1) {
            Flags()->Unk0x00533830();
        }
        else {
            reinterpret_cast<CUnk0x00533c20*>(this)->Unk0x00533c20();
        }
    }
}

void CMemoryCardGameState::Step7()
{
    if (m_menu->m_unk0x14) {
        Flags()->Unk0x00533830();
    }
}

void CMemoryCardGameState::Step27()
{
    if (m_card->V24()) {
        if (!m_menu->m_unk0x2c) {
            Flags()->Unk0x00533dc0();
        }
        else {
            Flags()->Unk0x005339f0();
        }
    }
    else {
        Flags()->Unk0x00533ad0();
    }
}

void CMemoryCardGameState::Step43()
{
    if (m_menu->m_unk0x14) {
        Flags()->Unk0x005339f0();
    }
}
#pragma auto_inline(on)
