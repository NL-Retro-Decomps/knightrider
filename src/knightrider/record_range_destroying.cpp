// Ending a range of records that each hold counted objects. The names are ours.

#include "davi_string.h"

// Releases through a call (tiny_calls.cpp) or through the member put in place here.
class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();
    void Unk0x00403d90();
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkCalledObject {
    void Drop()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
        m_object = 0;
    }
    ~CUnkCalledObject()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object;
};

struct CUnkPlacedObject {
    void Drop()
    {
        if (m_object) {
            m_object->Release();
        }
        m_object = 0;
    }
    ~CUnkPlacedObject()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkOwnCounted* m_object;
};

// Emptied with the release put in place, ended with a call.
struct CUnkFirstObject {
    void Drop()
    {
        if (m_object) {
            m_object->Release();
        }
        m_object = 0;
    }
    ~CUnkFirstObject()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object;
};

// The same pointer, which the record only empties itself.
struct CUnkBareObject {
    void Drop()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
        m_object = 0;
    }

    CUnkOwnCounted* m_object;
};

struct CUnkRecord0x00518b10 {
    ~CUnkRecord0x00518b10()
    {
        m_unk0x10.Drop();
        m_unk0x14.Drop();
        m_unk0x18.Drop();
        m_unk0x28.Drop();
    }

    char m_unk0x00[0xc];
    DaviString m_unk0x0c;
    CUnkFirstObject m_unk0x10;
    CUnkPlacedObject m_unk0x14;
    CUnkCalledObject m_unk0x18;
    CUnkCalledObject m_unk0x1c;
    CUnkCalledObject m_unk0x20;
    CUnkCalledObject m_unk0x24;
    CUnkBareObject m_unk0x28;
};

// FUNCTION: KNIGHTRIDER 0x00518b10
void Unk0x00518b10(CUnkRecord0x00518b10* p_first, CUnkRecord0x00518b10* p_last)
{
    for (; p_first != p_last; ++p_first) {
        p_first->~CUnkRecord0x00518b10();
    }
}
