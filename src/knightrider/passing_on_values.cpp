// Methods that hand a value or a counted object on to another method. All names are ours unless noted.

#include <stdlib.h>
#include <string.h>

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"

#pragma auto_inline(off)

// The callees; all are defined in other files.
DaviString Unk0x004dec70(const char* p_text, char p_separator, int p_index);

class CUnkStateOwner414180 {
    friend class CUnk0x00413f70; // it is private in the other file
    void Unk0x004140c0(void* p_unk);
};

class CUnkStatePage {
public:
    void Unk0x004b5210(int p_unk);
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk);
};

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

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value);
};

// DaviString 0x004dd930: the value at a place in the list after the '='.
// FUNCTION: KNIGHTRIDER 0x004dd930
DaviString CDaviSettingInfo::Unk0x004dd930(unsigned int p_index)
{
    const char* values = strchr(((DaviString*) this)->Text(), '=') + 1;
    return Unk0x004dec70(values, ',', p_index);
}

class CUnk0x00413f70 {
public:
    void Unk0x00413f70(float* p_seed);
};

// FUNCTION: KNIGHTRIDER 0x00413f70
void CUnk0x00413f70::Unk0x00413f70(float* p_seed)
{
    srand((int) *p_seed);
    ((CUnkStateOwner414180*) this)->Unk0x004140c0(p_seed);
}

class CUnk0x0049f740 {
public:
    void Unk0x0049f740(const DaviString& p_help);

    char m_unk0x00[0x94];
    CUnkStatePage* m_unk0x94; // 0x94
};

// FUNCTION: KNIGHTRIDER 0x0049f740
void CUnk0x0049f740::Unk0x0049f740(const DaviString& p_help)
{
    if (m_unk0x94) {
        m_unk0x94->Unk0x004b5210((int) &p_help);
    }
    ((CDaviSettingInfo*) this)->Unk0x004b9a60(p_help);
}

struct CUnkPlace {
    float m_x;
    float m_y;
    float m_z;
};

class CUnk0x005ff3e0 {
public:
    void Unk0x005ff3e0(const CUnkPlace& p_place);

    char m_unk0x00[0x50];
    CUnkPlace m_unk0x50; // 0x50
};

// FUNCTION: KNIGHTRIDER 0x005ff3e0
void CUnk0x005ff3e0::Unk0x005ff3e0(const CUnkPlace& p_place)
{
    m_unk0x50 = p_place;
    ((CUnkSceneNode*) this)->Unk0x0056af70(0.0f, true);
}

struct CUnkCarrier {
    char m_unk0x00[0xbc];
    CUnkCarriedSet m_unk0xbc; // 0xbc
};

class CUnk0x0048a1d0 {
public:
    void Unk0x0048a1d0();

    char m_unk0x00[0x08];
    CUnkCarrier* m_unk0x08; // 0x08
    char m_unk0x0c[0x14];
    CUnkPlainCounted* m_unk0x20; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x0048a1d0
void CUnk0x0048a1d0::Unk0x0048a1d0()
{
    CUnkCarrier* carrier = m_unk0x08;
    if (carrier) {
        CUnkPlainCounted* value = m_unk0x20;
        if (value) {
            carrier->m_unk0xbc.Unk0x0043b270(value);
        }
    }
}

class CUnk0x0048d760 {
public:
    void Unk0x0048d760(CUnkPlainCounted* p_value);

    char m_unk0x00[0xbc];
    CUnkCarriedSet m_unk0xbc; // 0xbc
};

// FUNCTION: KNIGHTRIDER 0x0048d760
void CUnk0x0048d760::Unk0x0048d760(CUnkPlainCounted* p_value)
{
    m_unk0xbc.Unk0x0043b270(p_value);
}

class CUnkPoolSource {
public:
    virtual void Unk0x00();
    virtual void Unk0x04(int p_first, int p_count, void* p_data);

    int m_unk0x04; // 0x04
};

class CUnkPooledCopy {
public:
    CUnkPoolSource* Unk0x00602c00();
};

class CUnk0x00602fc0 {
public:
    CUnkPoolSource* Unk0x00602fc0();

    char m_unk0x00[0x08];
    int m_unk0x08;            // 0x08
    unsigned short m_unk0x0c; // 0x0c
    char m_unk0x0e[0x02];
    char m_unk0x10[1];        // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00602fc0
CUnkPoolSource* CUnk0x00602fc0::Unk0x00602fc0()
{
    CUnkPoolSource* source = ((CUnkPooledCopy*) this)->Unk0x00602c00();
    source->Unk0x04(m_unk0x08, m_unk0x0c, m_unk0x10);
    source->m_unk0x04 = 0;
    return source;
}

#pragma auto_inline(on)
