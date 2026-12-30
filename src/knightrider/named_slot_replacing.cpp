// An object takes the place of the one that has its name. The names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_sorted_array.h"
#include "davi_string.h"

class CUnkNamedObject : public CDaviRC {
public:
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual DaviString Name();
};

struct CUnkNumberedName {
    int m_number;      // 0x00
    DaviString m_name; // 0x04
};

struct CUnkSlotUser {
    CUnkNamedObject* m_object; // 0x00
    int m_unk0x04;
};

struct CUnkSlotUsers {
    // Whoever used the old object uses the new one.
    void Replace(CDaviRCPtr<CUnkNamedObject>* const& p_objects, int p_index, CUnkNamedObject* p_new)
    {
        int i = -1;
        bool found = false;
        while (i < m_last && !found) {
            i++;
            if (m_items[i].m_object == p_objects[p_index].Get()) {
                found = true;
            }
        }
        m_items[i].m_object = p_new;
    }

    CUnkSlotUser* m_items; // 0x00
    int m_last;            // 0x04
};

class CUnkNamedSlots {
public:
    void Unk0x0041e0e0(CUnkNamedObject* p_object);

    char m_unk0x00[0x0c];
    CUnkSlotUsers m_first; // 0x0c
    char m_unk0x14[0x24 - 0x14];
    CUnkSlotUsers m_second; // 0x24
    char m_unk0x2c[0x3c - 0x2c];
    CDaviRCPtr<CUnkNamedObject>* m_objects; // 0x3c
    char m_unk0x40[0x48 - 0x40];
    DaviSortedArray<CUnkNumberedName, DaviString> m_names; // 0x48
};

// FUNCTION: KNIGHTRIDER 0x0041e0e0
void CUnkNamedSlots::Unk0x0041e0e0(CUnkNamedObject* p_object)
{
    int index = m_names.IndexOf(p_object->Name());
    m_second.Replace(m_objects, index, p_object);
    m_first.Replace(m_objects, index, p_object);
    m_objects[index] = p_object;
}
