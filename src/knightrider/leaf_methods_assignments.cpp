// Small methods that put an object in a counted pointer. The class names are not known; they and the member names
// are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

// An object that stays marked while it is deleted, and one that does not. name guessed
class CUnkMarked {
public:
    virtual ~CUnkMarked();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkPlain {
public:
    virtual ~CUnkPlain();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnk0x00502870 {
public:
    void Unk0x00502870(CUnkMarked* p_value);

    char m_unk0x00[8];
    CDaviRCPtr<CUnkMarked> m_object;
};

// FUNCTION: KNIGHTRIDER 0x00502870
void CUnk0x00502870::Unk0x00502870(CUnkMarked* p_value)
{
    m_object = p_value;
}

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value);

    CDaviRCPtr<CUnkPlain> m_object;
};

// FUNCTION: KNIGHTRIDER 0x00517f80
void CUnk0x00517f80::Unk0x00517f80(CUnkPlain* p_value)
{
    m_object = p_value;
}

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value);

    CDaviRCPtr<CUnkMarked> m_object;
};

// FUNCTION: KNIGHTRIDER 0x004c5b50
void CUnk0x004c5b50::Unk0x004c5b50(CUnkMarked* p_value)
{
    m_object = p_value;
}

struct CUnkHolding0x004b6de0 {
    char m_unk0x00[0x40];
    CDaviRCPtr<CUnkMarked> m_object; // 0x40
};

// FUNCTION: KNIGHTRIDER 0x004b6de0
void Unk0x004b6de0(CUnkHolding0x004b6de0* p_holder, CUnkMarked* p_value)
{
    p_holder->m_object = p_value;
}
