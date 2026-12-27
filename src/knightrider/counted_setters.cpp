// Functions that keep a counted object in a member. The classes and the types of the objects are not known:
// the offsets come from the functions, the names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnk0x00410820 {
public:
    void Unk0x00410820(CDaviRCPtr<CDaviRC> p_object);

    char m_unk0x00[0xc];
    CDaviRCPtr<CDaviRC> m_unk0xc; // 0xc
};

// FUNCTION: KNIGHTRIDER 0x00410820
void CUnk0x00410820::Unk0x00410820(CDaviRCPtr<CDaviRC> p_object)
{
    m_unk0xc = p_object;
}

class CUnk0x00432f50 {
public:
    void Unk0x00432f50(CDaviRCPtr<CDaviRC> p_object);

    char m_unk0x00[0xbc];
    CDaviRCPtr<CDaviRC> m_unk0xbc; // 0xbc
};

// FUNCTION: KNIGHTRIDER 0x00432f50
void CUnk0x00432f50::Unk0x00432f50(CDaviRCPtr<CDaviRC> p_object)
{
    m_unk0xbc = p_object;
}

class CUnk0x00432fb0 {
public:
    void Unk0x00432fb0(CDaviRCPtr<CDaviRC> p_object);

    char m_unk0x00[0xc4];
    CDaviRCPtr<CDaviRC> m_unk0xc4; // 0xc4
};

// FUNCTION: KNIGHTRIDER 0x00432fb0
void CUnk0x00432fb0::Unk0x00432fb0(CDaviRCPtr<CDaviRC> p_object)
{
    m_unk0xc4 = p_object;
}

class CUnk0x00433010 {
public:
    void Unk0x00433010(CDaviRCPtr<CDaviRC> p_object);

    char m_unk0x00[0xc8];
    CDaviRCPtr<CDaviRC> m_unk0xc8; // 0xc8
};

// FUNCTION: KNIGHTRIDER 0x00433010
void CUnk0x00433010::Unk0x00433010(CDaviRCPtr<CDaviRC> p_object)
{
    m_unk0xc8 = p_object;
}

class CUnk0x004aad60 {
public:
    void Unk0x004aad60(CDaviRCPtr<CDaviRC> p_object);

    char m_unk0x00[0x4c];
    CDaviRCPtr<CDaviRC> m_unk0x4c; // 0x4c
};

// FUNCTION: KNIGHTRIDER 0x004aad60
void CUnk0x004aad60::Unk0x004aad60(CDaviRCPtr<CDaviRC> p_object)
{
    m_unk0x4c = p_object;
}

class CUnk0x00529090 {
public:
    void Unk0x00529090(CDaviRCPtr<CDaviRC> p_object);

    char m_unk0x00[0xf4];
    CDaviRCPtr<CDaviRC> m_unk0xf4; // 0xf4
};

// FUNCTION: KNIGHTRIDER 0x00529090
void CUnk0x00529090::Unk0x00529090(CDaviRCPtr<CDaviRC> p_object)
{
    m_unk0xf4 = p_object;
}
