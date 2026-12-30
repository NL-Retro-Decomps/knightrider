// Putting the choice of the mission form back on its first entry. The names are ours.

struct CUnkRootOfChoice {
    char m_unk0x00[0x8c];
    bool m_frozen; // 0x8c
};

struct CUnkOwnerOfChoice {
    char m_unk0x00[0x34];
    CUnkRootOfChoice* m_root; // 0x34
};

class CUnkResetWidget {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual bool Ask(int p_value);    // 0x14
    virtual void Show(int p_value);   // 0x18
    virtual void Move(int p_value);   // 0x1c

    void Set(int p_value)
    {
        if (p_value != m_at) {
            if (m_live && !m_owner->m_root->m_frozen) {
                Move(p_value);
                Show(p_value);
            }
            else {
                if (Ask(p_value)) {
                    int old = m_wanted;
                    m_wanted = p_value;
                    m_old = old;
                }
                Show(p_value);
            }
            m_at = p_value;
        }
    }

    int m_unk0x04;
    CUnkOwnerOfChoice* m_owner; // 0x08
    int m_unk0x0c;
    bool m_live; // 0x10
    char m_unk0x14[0x2c - 0x14];
    int m_old;    // 0x2c
    int m_wanted; // 0x30
    int m_at;     // 0x34
};

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065aa20;

// A record of the class of an object: its name and the record of the class it comes from.
struct CUnkClassRecord {
    const char* m_name;
    const CUnkClassRecord* m_base;
};

class CUnkChoiceControl {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual const CUnkClassRecord* GetType() const; // 0x3c

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkClassRecord* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x04[0x408 - 0x04];
    CUnkResetWidget m_widget; // 0x408
    char m_unk0x440[0x4ac - 0x408 - sizeof(CUnkResetWidget)];
    int m_count; // 0x4ac
};

static inline CUnkChoiceControl* CastChoice(CUnkChoiceControl* p_control)
{
    return p_control ? (p_control->IsKindOf(&g_unk0x0065aa20) ? p_control : 0) : 0;
}

class CFormSelectMission {
public:
    void Unk0x00547c40(); // form_mission_texts.cpp
    void Unk0x00547ca0();

    char m_unk0x00[0x4a4];
    CUnkChoiceControl* m_choice; // 0x4a4
};

// FUNCTION: KNIGHTRIDER 0x00547ca0
void CFormSelectMission::Unk0x00547ca0()
{
    Unk0x00547c40();
    CUnkChoiceControl* choice = CastChoice(m_choice);
    if (choice->m_count > 0) {
        choice->m_widget.Set(0);
    }
}
