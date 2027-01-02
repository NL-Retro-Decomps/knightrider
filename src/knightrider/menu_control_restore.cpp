// The three controls that take their choice back from the text kept for them. The class names are the game's
// (from its RTTI); members and the other names are ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

// The widget inside a control, as much of it as is used here.
struct CUnkWidgetOwner {
    char m_unk0x00[0x34];
    struct CUnkWidgetRoot* m_root; // 0x34
};

struct CUnkWidgetRoot {
    char m_unk0x00[0x8c];
    bool m_frozen; // 0x8c
};

class CUnkChoiceWidget {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual bool Ask(int p_value);    // 0x14
    virtual void Show(int p_value);   // 0x18
    virtual void Move(int p_value);   // 0x1c

    void Jump(int p_value)
    {
        Move(p_value);
        Show(p_value);
    }

    void Slide(int p_value)
    {
        if (Ask(p_value)) {
            int old = m_wanted;
            m_wanted = p_value;
            m_old = old;
        }
        Show(p_value);
    }

    void Set(int p_value)
    {
        if (p_value != m_at) {
            if (m_live && !m_owner->m_root->m_frozen) {
                Jump(p_value);
            }
            else {
                Slide(p_value);
            }
            m_at = p_value;
        }
    }

    int m_unk0x04;
    CUnkWidgetOwner* m_owner; // 0x08
    int m_unk0x0c;
    bool m_live; // 0x10
    char m_unk0x14[0x2c - 0x14];
    int m_old;    // 0x2c
    int m_wanted; // 0x30
    int m_at;     // 0x34
};

struct CUnkControlText {
    char m_unk0x00[0x9c];
    DaviString m_text; // 0x9c
};

class CDaviMenuControlCarouselSimple {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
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
    virtual void Changed(bool p_value); // 0x94

    bool Unk0x004943e0(int p_first, int p_second, int p_third);

    char m_unk0x04[0x34 - 0x04];
    CUnkControlText* m_kept; // 0x34
    char m_unk0x38[0x70 - 0x38];
    DaviString m_name; // 0x70
    char m_unk0x74[0x408 - 0x74];
    CUnkChoiceWidget m_widget; // 0x408
    char m_unk0x440[0x4ac - 0x408 - sizeof(CUnkChoiceWidget)];
    int m_count; // 0x4ac

    void Choose(int p_value)
    {
        if (p_value >= 0 && p_value < m_count) {
            m_widget.Set(p_value);
        }
    }
};

// FUNCTION: KNIGHTRIDER 0x004943e0
bool CDaviMenuControlCarouselSimple::Unk0x004943e0(int p_first, int p_second, int p_third)
{
    CUnkControlText* kept = m_kept;
    if (kept) {
        CDaviIniFakeFile* file = new CDaviIniFakeFile(m_name, kept->m_text);
        IniSection* section = file->FindSection("Mouse");
        if (section) {
            IniEntry* entry = section->FindEntry("Item");
            if (entry) {
                Choose(reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt());
            }
        }
        delete file;
    }
    Changed(true);
    return false;
}

class CUnkTextForm {
public:
    void Unk0x004956d0(); // text_style_apply.cpp
};

class CDaviMenuControlCarouselText {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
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
    virtual void Changed(bool p_value); // 0x94

    bool Unk0x00495930(int p_first, int p_second, int p_third);

    char m_unk0x04[0x34 - 0x04];
    CUnkControlText* m_kept; // 0x34
    char m_unk0x38[0x70 - 0x38];
    DaviString m_name; // 0x70
    char m_unk0x74[0x464 - 0x74];
    CUnkChoiceWidget m_widget; // 0x464
    char m_unk0x49c[0x4d0 - 0x464 - sizeof(CUnkChoiceWidget)];
    int m_count; // 0x4d0

    void Choose(int p_value)
    {
        if (p_value >= 0 && p_value < m_count) {
            m_widget.Set(p_value);
            reinterpret_cast<CUnkTextForm*>(this)->Unk0x004956d0();
        }
    }
};

// FUNCTION: KNIGHTRIDER 0x00495930
bool CDaviMenuControlCarouselText::Unk0x00495930(int p_first, int p_second, int p_third)
{
    CUnkControlText* kept = m_kept;
    if (kept) {
        CDaviIniFakeFile* file = new CDaviIniFakeFile(m_name, kept->m_text);
        IniSection* section = file->FindSection("Mouse");
        if (section) {
            IniEntry* entry = section->FindEntry("Item");
            if (entry) {
                Choose(reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt());
            }
        }
        delete file;
    }
    Changed(true);
    return false;
}

class CDaviMenuControlSlider {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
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
    virtual void Changed(bool p_value); // 0x94

    bool Unk0x0049d480(int p_first, int p_second, int p_third);

    char m_unk0x04[0x34 - 0x04];
    CUnkControlText* m_kept; // 0x34
    char m_unk0x38[0x70 - 0x38];
    DaviString m_name; // 0x70
    char m_unk0x74[0x408 - 0x74];
    CUnkChoiceWidget m_widget; // 0x408

    void Choose(int p_value) { m_widget.Set(p_value); }
};

// FUNCTION: KNIGHTRIDER 0x0049d480
bool CDaviMenuControlSlider::Unk0x0049d480(int p_first, int p_second, int p_third)
{
    CUnkControlText* kept = m_kept;
    if (kept) {
        CDaviIniFakeFile* file = new CDaviIniFakeFile(m_name, kept->m_text);
        IniSection* section = file->FindSection("Mouse");
        if (section) {
            IniEntry* entry = section->FindEntry("Position");
            if (entry) {
                Choose(reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt());
            }
        }
        delete file;
    }
    Changed(true);
    return false;
}
