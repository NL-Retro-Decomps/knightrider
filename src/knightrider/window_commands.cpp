// The command handlers of the database form requester and the memory card message window: what the menu window
// does not handle, they handle by the command's number. The class names are the game's (from its RTTI).

struct CUnkMenuCommandInfo {
    int m_unk0x00[3];
    int m_number; // 0x0c
};

struct CUnkMenuCommand {
    CUnkMenuCommandInfo* m_info; // 0x00
};

class CDaviMenuWindow {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual bool Unk0xac();
    virtual bool Unk0xb0();

    virtual bool OnCommand(CUnkMenuCommand* p_command, int p_arg);
};

class CAppDbFormRequesterBase : public CDaviMenuWindow {
public:
    bool Unk0x0053ec60(CUnkMenuCommand* p_command, int p_arg);
};

// FUNCTION: KNIGHTRIDER 0x0053ec60
bool CAppDbFormRequesterBase::Unk0x0053ec60(CUnkMenuCommand* p_command, int p_arg)
{
    bool handled = CDaviMenuWindow::OnCommand(p_command, p_arg);
    if (!handled) {
        switch (p_command->m_info->m_number) {
        case 0x3ed:
            return Unk0xac();
        case 0xbb8:
            return Unk0xb0();
        }
    }
    return handled;
}

class CAppMCMessageWindow : public CDaviMenuWindow {
public:
    bool Unk0x00549930(CUnkMenuCommand* p_command, int p_arg);

    char m_unk0x04[0x2a8];
    int m_answer; // 0x2ac
};

// FUNCTION: KNIGHTRIDER 0x00549930
bool CAppMCMessageWindow::Unk0x00549930(CUnkMenuCommand* p_command, int p_arg)
{
    bool handled = CDaviMenuWindow::OnCommand(p_command, p_arg);
    if (!handled) {
        switch (p_command->m_info->m_number) {
        case 0x3ed:
            m_answer = 1;
            return true;
        case 0xbb8:
            m_answer = 2;
            return true;
        }
    }
    return handled;
}
