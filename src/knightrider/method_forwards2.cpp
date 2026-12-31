// Methods that only hand their argument to another method of the same object. All names are ours: these
// methods are in no virtual table that gives their class a name.

#include "button_form.h"
#include "davi_string.h"

class CUnk0x00421e70 {
public:
    void* Unk0x00421e20(void* p_unk);
    void* Unk0x00421e70(void* p_unk);

    char m_unk0x00[0xc];
    struct CUnkNamed0x00421e20** m_items; // 0x0c
    int m_count;                          // 0x10
};

// The named objects that the search below goes through. name guessed
struct CUnkNamed0x00421e20 {
    int m_unk0x00[2];
    DaviString m_name; // 0x08

    const DaviString& Name() const { return m_name; }
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00421e20
void* CUnk0x00421e70::Unk0x00421e20(void* p_unk)
{
    for (int i = 0; i < m_count; i++) {
        CUnkNamed0x00421e20* item = m_items[i];
        if (item->Name() == *static_cast<DaviString*>(p_unk)) {
            return m_items[i];
        }
    }
    return 0;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00421e70
void* CUnk0x00421e70::Unk0x00421e70(void* p_unk)
{
    return Unk0x00421e20(p_unk);
}

class CUnk0x0050c4d0 {
public:
    void* Unk0x0050c4a0(void* p_unk);
    void* Unk0x0050c4d0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050c4d0
void* CUnk0x0050c4d0::Unk0x0050c4d0(void* p_unk)
{
    return Unk0x0050c4a0(p_unk);
}


// FUNCTION: KNIGHTRIDER 0x0053b9f0
void CUnkFormSlider::Unk0x0053b9f0(float p_value)
{
    Unk0x0053baa0(p_value);
}

class CUnk0x0054a450 {
public:
    void Unk0x0054a460(int p_unk);
    void Unk0x0054a450(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0054a450
void CUnk0x0054a450::Unk0x0054a450(int p_unk)
{
    Unk0x0054a460(p_unk);
}

class CUnk0x0060a290 {
public:
    void* Unk0x00569840(void* p_unk);
    void* Unk0x0060a290(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0060a290
void* CUnk0x0060a290::Unk0x0060a290(void* p_unk)
{
    return Unk0x00569840(p_unk);
}
