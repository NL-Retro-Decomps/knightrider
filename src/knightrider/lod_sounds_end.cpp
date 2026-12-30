// The end of the sounds of a level of detail of a vehicle. The names are ours.

#include "davi_array.h"
#include "davi_string.h"

class CUnkSoundObject {
public:
    virtual ~CUnkSoundObject();
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A counted pointer to such an object.
struct CUnkSoundPtr {
    ~CUnkSoundPtr() { Drop(); }
    void Drop()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    void Reset()
    {
        Drop();
        m_object = 0;
    }

    CUnkSoundObject* m_object;
};

// The records of the two rows, which are ended by the functions of record_range_destroying.cpp and tiny_calls.cpp.
struct CUnkRecord0x00518b10 {
    char m_unk0x00[0x2c];
};

struct CUnkIdTextLong {
    char m_unk0x00[0x1c];
};

void Unk0x00518b10(CUnkRecord0x00518b10* p_first, CUnkRecord0x00518b10* p_last);
void Unk0x00518ae0(CUnkIdTextLong* p_first, CUnkIdTextLong* p_last);

struct CUnkIdTextRows {
    ~CUnkIdTextRows()
    {
        Unk0x00518ae0(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkIdTextLong* m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

struct CUnkRecordRows {
    ~CUnkRecordRows()
    {
        Unk0x00518b10(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkRecord0x00518b10* m_items; // 0x00
    int m_count;                   // 0x04
    int m_capacity;                // 0x08
};

class CUnkLodSounds {
public:
    ~CUnkLodSounds();

    int m_unk0x00;
    CUnkIdTextRows m_unk0x04;  // 0x04
    CUnkSoundPtr m_unk0x10;    // 0x10
    CUnkSoundPtr m_unk0x14;    // 0x14
    CUnkSoundPtr m_unk0x18;    // 0x18
    int m_unk0x1c;             // 0x1c
    CUnkRecordRows m_unk0x20;  // 0x20
    DaviArray<int> m_unk0x2c;  // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x00511930
CUnkLodSounds::~CUnkLodSounds()
{
    m_unk0x10.Reset();
    m_unk0x14.Reset();
    m_unk0x18.Reset();
}
