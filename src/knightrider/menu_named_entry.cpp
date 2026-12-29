// Looks up the entry of a list by the name a menu property gives. Names with Unk in them, the members and the
// functions are ours.

#include "davi_string.h"

#include <string.h>

struct CUnkNamedEntry {
    char m_unk0x00[0x08];
    DaviString m_name; // 0x08
};

struct CUnkNamedEntries {
    CUnkNamedEntry* Find(const DaviString& p_name)
    {
        for (int i = 0; i < m_count; i++) {
            int difference;
            {
                DaviString name = m_items[i]->m_name;
                difference = _strcmpi(name.Text(), p_name.Text());
            }
            if (difference == 0) {
                return m_items[i];
            }
        }
        return 0;
    }

    char m_unk0x00[0x10];
    CUnkNamedEntry** m_items; // 0x10
    int m_count;              // 0x14
};

// Slot 32 gives the name.
class CUnkNameProperty {
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6();
    virtual void Unk7();
    virtual void Unk8();
    virtual void Unk9();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual DaviString GetName();
};

class CUnkEntryControl {
public:
    CUnkNamedEntry* Unk0x004a1830();

    char m_unk0x00[0x08];
    CUnkNamedEntries* m_entries;  // 0x08
    int m_unk0x0c;
    CUnkNameProperty* m_property; // 0x10
};

// Does not match yet: the registers of the loop differ.
// FUNCTION: KNIGHTRIDER 0x004a1830
CUnkNamedEntry* CUnkEntryControl::Unk0x004a1830()
{
    CUnkNameProperty* property = m_property;
    if (property) {
        CUnkNamedEntries* entries = m_entries;
        return entries->Find(property->GetName());
    }
    return 0;
}
