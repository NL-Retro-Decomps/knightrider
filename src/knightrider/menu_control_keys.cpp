// What the menu controls do with a command. CDaviMenuWindow and the class names of the controls are the game's (from
// its RTTI); members, functions and the rest are ours.

class CDaviMenuControlInteractive;

class CDaviMenuWindow {
public:
    void Unk0x004a6210();
    void Unk0x004a63b0();
    void Unk0x004a6550();
    void Unk0x004a66f0();
    virtual void Unk0x00();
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
    virtual bool OnCommand(struct CUnkMenuCommand* p_command, int p_arg);
    virtual void Unk0x78();
    virtual CDaviMenuWindow* Window();
};

struct CUnkMenuCommandInfo {
    char m_unk0x00[0x0c];
    int m_id; // 0x0c
};

struct CUnkMenuCommand {
    CUnkMenuCommandInfo* m_info; // 0x00
};

class CDaviMenuControlInteractive {
public:
    virtual void Unk0x00();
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
    virtual bool OnCommand(CUnkMenuCommand* p_command, int p_arg);
    virtual void Unk0x78();
    virtual CDaviMenuWindow* Window();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94();
    virtual void Select(bool p_select);
};

// FUNCTION: KNIGHTRIDER 0x0049a050
bool CDaviMenuControlInteractive::OnCommand(CUnkMenuCommand* p_command, int p_arg)
{
    switch (p_command->m_info->m_id) {
    case 1003:
        Window()->Unk0x004a6210();
        return true;
    case 1004:
        Window()->Unk0x004a63b0();
        return true;
    case 1001:
        Window()->Unk0x004a6550();
        return true;
    case 1002:
        Window()->Unk0x004a66f0();
        return true;
    default:
        if (Window() && (void*) Window() != this) {
            return Window()->OnCommand(p_command, p_arg);
        }
        return false;
    }
}

// FUNCTION: KNIGHTRIDER 0x004a5e30
bool CDaviMenuWindow::OnCommand(CUnkMenuCommand* p_command, int p_arg)
{
    switch (p_command->m_info->m_id) {
    case 1003:
        Unk0x004a6210();
        return true;
    case 1004:
        Unk0x004a63b0();
        return true;
    case 1001:
        Unk0x004a6550();
        return true;
    case 1002:
        Unk0x004a66f0();
        return true;
    default:
        if (Window() && (void*) Window() != this) {
            return Window()->OnCommand(p_command, p_arg);
        }
        return false;
    }
}

class CDaviMenuControlButton {
public:
    virtual void Unk0x00();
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
    virtual bool OnCommand(CUnkMenuCommand* p_command, int p_arg);
    virtual void Unk0x78();
    virtual CDaviMenuWindow* Window();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94();
    virtual void Select(bool p_select);
};

// FUNCTION: KNIGHTRIDER 0x00492b50
bool CDaviMenuControlButton::OnCommand(CUnkMenuCommand* p_command, int p_arg)
{
    if (p_command->m_info->m_id != 1005) {
        switch (p_command->m_info->m_id) {
        case 1003:
            Window()->Unk0x004a6210();
            return true;
        case 1004:
            Window()->Unk0x004a63b0();
            return true;
        case 1001:
            Window()->Unk0x004a6550();
            return true;
        case 1002:
            Window()->Unk0x004a66f0();
            return true;
        default:
            if (Window() && (void*) Window() != this) {
                return Window()->OnCommand(p_command, p_arg);
            }
            return false;
        }
    }
    Select(true);
    return true;
}

class CDaviMenuControlCheckBox {
public:
    virtual void Unk0x00();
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
    virtual bool OnCommand(CUnkMenuCommand* p_command, int p_arg);
    virtual void Unk0x78();
    virtual CDaviMenuWindow* Window();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94();
    virtual void Select(bool p_select);

    char m_unk0x04[0x3fa - 0x04];
    bool m_checked; // 0x3fa
};

// FUNCTION: KNIGHTRIDER 0x00496160
bool CDaviMenuControlCheckBox::OnCommand(CUnkMenuCommand* p_command, int p_arg)
{
    if (p_command->m_info->m_id != 1005) {
        switch (p_command->m_info->m_id) {
        case 1003:
            Window()->Unk0x004a6210();
            return true;
        case 1004:
            Window()->Unk0x004a63b0();
            return true;
        case 1001:
            Window()->Unk0x004a6550();
            return true;
        case 1002:
            Window()->Unk0x004a66f0();
            return true;
        default:
            if (Window() && (void*) Window() != this) {
                return Window()->OnCommand(p_command, p_arg);
            }
            return false;
        }
    }
    Select(!m_checked);
    return true;
}


class CDaviMenuControlOption {
public:
    virtual void Unk0x00();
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
    virtual bool OnCommand(CUnkMenuCommand* p_command, int p_arg);
    virtual void Unk0x78();
    virtual CDaviMenuWindow* Window();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94();
    virtual void Select(bool p_select);

    char m_unk0x04[0x3fa - 0x04];
    bool m_checked; // 0x3fa
};

// FUNCTION: KNIGHTRIDER 0x0049b850
bool CDaviMenuControlOption::OnCommand(CUnkMenuCommand* p_command, int p_arg)
{
    if (p_command->m_info->m_id != 1005) {
        switch (p_command->m_info->m_id) {
        case 1003:
            Window()->Unk0x004a6210();
            return true;
        case 1004:
            Window()->Unk0x004a63b0();
            return true;
        case 1001:
            Window()->Unk0x004a6550();
            return true;
        case 1002:
            Window()->Unk0x004a66f0();
            return true;
        default:
            if (Window() && (void*) Window() != this) {
                return Window()->OnCommand(p_command, p_arg);
            }
            return false;
        }
    }
    Select(true);
    return true;
}

struct CUnkSliderOwnerData {
    char m_unk0x00[0x8c];
    bool m_unk0x8c;
};

struct CUnkSliderOwner {
    char m_unk0x00[0x34];
    CUnkSliderOwnerData* m_data; // 0x34
};

class CUnkIntProperty {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual bool Accepts(int p_value);
    virtual void Changed(int p_value);
    virtual void Refused(int p_value);

    void Unk0x0043bd60(int p_value);

    void Set(int p_value)
    {
        if (p_value != m_shown) {
            if (m_locked && !m_owner->m_data->m_unk0x8c) {
                Refused(p_value);
            }
            else {
                Unk0x0043bd60(p_value);
            }
            Changed(p_value);
            m_shown = p_value;
        }
    }

    char m_unk0x04[0x08 - 0x04];
    CUnkSliderOwner* m_owner; // 0x08
    char m_unk0x0c[0x10 - 0x0c];
    bool m_locked; // 0x10
    char m_unk0x11[0x2c - 0x11];
    int m_previous; // 0x2c
    int m_value;    // 0x30
    int m_shown;    // 0x34
};

// FUNCTION: KNIGHTRIDER 0x0043bd60
void CUnkIntProperty::Unk0x0043bd60(int p_value)
{
    if (Accepts(p_value)) {
        m_previous = m_value;
        m_value = p_value;
    }
}

class CDaviMenuControlSlider : public CDaviMenuControlInteractive {
public:
    virtual bool OnCommand(CUnkMenuCommand* p_command, int p_arg);

    char m_unk0x04[0x404 - 0x04];
    int m_count; // 0x404
    CUnkIntProperty m_position; // 0x408
};

// FUNCTION: KNIGHTRIDER 0x0049d580
bool CDaviMenuControlSlider::OnCommand(CUnkMenuCommand* p_command, int p_arg)
{
    int value = m_position.m_shown;
    switch (p_command->m_info->m_id) {
    case 1001:
        value--;
        if (value < 0) {
            value = 0;
        }
        m_position.Set(value);
        return true;
    case 1002:
        value++;
        if (value >= m_count) {
            value = m_count - 1;
        }
        m_position.Set(value);
        return true;
    default:
        return CDaviMenuControlInteractive::OnCommand(p_command, p_arg);
    }
}
