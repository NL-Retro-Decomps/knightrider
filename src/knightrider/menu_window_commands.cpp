// The commands of a menu window and of the form with the controls. CAppDbMenuWindowBase and CFormOptionsControls are
// the game's names (from its RTTI); the CUnk names and all members and functions are ours.

#pragma auto_inline(off)

struct CUnkKeyData {
    char m_unk0x00[0x0c];
    int m_command; // 0x0c
};

class CUnkKeyEvent {
public:
    CUnkKeyData* m_data;
};

struct CUnkMenuCommand;

class CDaviMenuWindow {
public:
    virtual bool OnCommand(CUnkMenuCommand* p_command, int p_arg); // menu_control_keys.cpp
};

class CUnkControlsForm {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual bool Unk0xb4();
    virtual bool Unk0xb8();
    virtual bool Unk0xbc();
    virtual bool Unk0xc0();
    virtual bool Unk0xc4();
    virtual bool Unk0xc8();
    virtual void Unk0xcc(int p_unk);

    bool Unk0x0053e2a0(CUnkKeyEvent* p_event, void* p_other);
    bool Unk0x00550e20(void* p_other, CUnkKeyEvent* p_event, int p_unk);
    bool Unk0x00550e90(CUnkKeyEvent* p_event);
    void Unk0x005508b0();
    void Unk0x00551070(short p_key, int p_value); // options_controls.cpp
    void Unk0x00551260();

    char m_unk0x04[0x884 - 4];
    int m_waiting; // 0x884
    char m_unk0x888[4];
    bool m_busy; // 0x88c
};

// FUNCTION: KNIGHTRIDER 0x0053e2a0
bool CUnkControlsForm::Unk0x0053e2a0(CUnkKeyEvent* p_event, void* p_other)
{
    bool done = reinterpret_cast<CDaviMenuWindow*>(this)->CDaviMenuWindow::OnCommand(reinterpret_cast<CUnkMenuCommand*>(p_event), reinterpret_cast<int>(p_other));
    if (!done) {
        switch (p_event->m_data->m_command) {
        case 0xbb8:
            return Unk0xb4();
        case 0x3ed:
            return Unk0xb8();
        case 0xbba:
            return Unk0xc0();
        case 0xbbb:
            return Unk0xbc();
        }
    }
    return done;
}

extern const unsigned short g_unk0x00613400;

class CUnkKeyOwner {
public:
    bool Unk0x00550fb0(short p_type, int p_value) const; // small_fills.cpp
};

class CUnkCodeFilter {
public:
    bool Unk0x00550f40(int p_code); // quad_and_compare_helpers.cpp
};

class CLeaf0x00550f10 {
public:
    void Unk0x00550f10(); // leaf_getters_100c.cpp
};

// FUNCTION: KNIGHTRIDER 0x00550e90
bool CUnkControlsForm::Unk0x00550e90(CUnkKeyEvent* p_event)
{
    Unk0xcc(0);
    int command = p_event->m_data->m_command;
    if (command >= 0x7d3 && command <= 0x7f6) {
        if (!reinterpret_cast<CUnkKeyOwner*>(this)->Unk0x00550fb0(g_unk0x00613400, command - 0x7d0)) {
            Unk0xcc(0);
            Unk0x00551070(g_unk0x00613400, p_event->m_data->m_command - 0x7d0);
        }
        int code = p_event->m_data->m_command;
        return reinterpret_cast<CUnkCodeFilter*>(this)->Unk0x00550f40(code);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x00550e20
bool CUnkControlsForm::Unk0x00550e20(void* p_other, CUnkKeyEvent* p_event, int p_unk)
{
    reinterpret_cast<CLeaf0x00550f10*>(this)->Unk0x00550f10();
    if (m_waiting == 1) {
        int command = p_event->m_data->m_command;
        if (command >= 0x7d3 && command <= 0x7f6) {
            bool done = Unk0x00550e90(p_event);
            m_waiting = 0;
            Unk0x005508b0();
            Unk0x00551260();
            return done;
        }
        return command != 0xbb8 ? true : false;
    }
    return m_busy ? true : false;
}
