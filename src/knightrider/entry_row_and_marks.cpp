// Destroys a row of entries, and draws between two marks of a body. The names are ours.

#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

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

struct CUnkRowEntry {
    CDaviRCPtr<CUnkPlainCounted> m_unk0x00;
    CDaviRCPtr<CUnkPlainCounted> m_unk0x04;
    int m_unk0x08[2];
    DaviString m_unk0x10;
    int m_unk0x14;
};

// FUNCTION: KNIGHTRIDER 0x004fb5a0
void Unk0x004fb5a0(CUnkRowEntry* p_first, CUnkRowEntry* p_last)
{
    for (; p_first != p_last; ++p_first) {
        p_first->~CUnkRowEntry();
    }
}

struct CUnkMarkData {
    char m_unk0x00[0x2c];
    char m_unk0x2c[0x24];
    char m_unk0x50[1];
};

struct CUnkMarkedBody {
    CUnkMarkData* Data() const { return m_unk0x94 ? m_unk0x98 : 0; }

    char m_unk0x00[0x94];
    bool m_unk0x94;
    CUnkMarkData* m_unk0x98;
};

class CUnkLineDrawer {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void Unk0x14(char* p_from, char* p_to);
};

class CUnkMarkLine {
public:
    void Unk0x004bc5e0();

    int m_unk0x00;
    CUnkMarkedBody* m_body; // 0x04
    int m_unk0x08[3];
    CUnkLineDrawer* m_drawer; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004bc5e0
void CUnkMarkLine::Unk0x004bc5e0()
{
    m_drawer->Unk0x14(m_body->Data()->m_unk0x50, m_body->Data()->m_unk0x2c);
}

class CUnkVehicleMarkLine {
public:
    void Unk0x004c0ee0();

    int m_unk0x00;
    CUnkMarkedBody* m_body; // 0x04
    int m_unk0x08[3];
    CUnkLineDrawer* m_drawer; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004c0ee0
void CUnkVehicleMarkLine::Unk0x004c0ee0()
{
    CUnkLineDrawer* drawer = m_drawer;
    drawer->Unk0x14(m_body->Data()->m_unk0x50, m_body->Data()->m_unk0x2c);
}
