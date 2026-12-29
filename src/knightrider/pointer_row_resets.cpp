// Giving up every counted object of a row. The class and member names are ours.

#include "davi_rc_ptr.h"

class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnk0x0043b300 {
public:
    void Unk0x0043b300();

    int m_unk0x00;
    CDaviRCPtr<CUnkPlainCounted>* m_items; // 0x04
    int m_unk0x08;
    unsigned int m_count; // 0x0c
    int m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x0043b300
void CUnk0x0043b300::Unk0x0043b300()
{
    for (unsigned int i = 0; i < m_count; i++) {
        m_items[i] = 0;
    }
    m_count = 0;
    m_unk0x10 = 0;
}
