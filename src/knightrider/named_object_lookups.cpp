// The name of the object with a given number, from one of two rows of pointers to objects. The names are ours;
// the pointer is the one of menu_window_focus.cpp.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnkNamedObject;

class CUnkObjectProxy : public CDaviRC {
public:
    CUnkNamedObject* m_object; // 0x08
};

class CUnkNamedObject {
public:
    virtual void Delete(int p_flags);

    void DeleteIfUnused()
    {
        if (m_proxy && m_proxy->Refs() - 1 == 1) {
            Delete(1);
        }
    }

    CUnkObjectProxy* m_proxy; // 0x04
    DaviString m_name;        // 0x08
    int m_number;             // 0x0c
};

// A pointer to an object that empties when the object goes.
class CUnkNamedObjectPtr {
public:
    ~CUnkNamedObjectPtr()
    {
        if (m_proxy.Get() && m_proxy->m_object) {
            m_proxy->m_object->DeleteIfUnused();
        }
    }

    CUnkNamedObject* operator->() const { return m_proxy->m_object; }

    CDaviRCPtr<CUnkObjectProxy> m_proxy; // 0x00
};

class CUnkNamedObjects {
public:
    DaviString Unk0x00417e20(int p_number) const;
    DaviString Unk0x00418000(int p_number) const;

    char m_unk0x00[0x124];
    CUnkNamedObjectPtr* m_unk0x124; // 0x124
    int m_unk0x128;                 // 0x128
    char m_unk0x12c[0x144 - 0x12c];
    CUnkNamedObjectPtr* m_unk0x144; // 0x144
    int m_unk0x148;                 // 0x148
};

// FUNCTION: KNIGHTRIDER 0x00417e20
DaviString CUnkNamedObjects::Unk0x00417e20(int p_number) const
{
    for (int i = 0; i < m_unk0x128; i++) {
        CUnkNamedObjectPtr item = m_unk0x124[i];
        if (item->m_number == p_number) {
            return item->m_name;
        }
    }
    return DaviString("");
}

// FUNCTION: KNIGHTRIDER 0x00418000
DaviString CUnkNamedObjects::Unk0x00418000(int p_number) const
{
    for (int i = 0; i < m_unk0x148; i++) {
        CUnkNamedObjectPtr item = m_unk0x144[i];
        if (item->m_number == p_number) {
            return item->m_name;
        }
    }
    return DaviString("");
}
