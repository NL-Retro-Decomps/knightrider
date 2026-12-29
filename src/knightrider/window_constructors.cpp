// Constructors of a form class and of an overlay element. CFormBaseRequester and
// CDGOOverlayElementAnimableText are the game's names (from its RTTI); the bases' and members' names are ours.

#include "davi_string.h"

class CDGOOverlayElementAnimableTextType;

// Its constructor is in forwarding_constructors_two.cpp.
class CRaceMenuRequester {
public:
    CRaceMenuRequester(void* p_unk, void* p_type);
    virtual ~CRaceMenuRequester();

    char m_unk0x04[0x294];
};

// VTABLE: KNIGHTRIDER 0x00616f80
class CUnkFormRequesterBase : public CRaceMenuRequester {
public:
    CUnkFormRequesterBase(int p_unk0, int p_unk1);
    virtual ~CUnkFormRequesterBase();

    DaviString m_unk0x298;
    DaviString m_unk0x29c;
    int m_unk0x2a0;
    DaviString m_unk0x2a4;
    int m_unk0x2a8;
};

// Matched in control_casts.cpp.
class CUnkObject0x00552a00 {
public:
    CUnkObject0x00552a00(int p_unk, void* p_owner);
    virtual ~CUnkObject0x00552a00();

    char m_unk0x04[0xe4];
};

class CUnkMember0x004a3570 {
public:
    CUnkMember0x004a3570(void* p_owner);
    ~CUnkMember0x004a3570();

    char m_unk0x00[0x98];
};

// VTABLE: KNIGHTRIDER 0x00616d5c
class CFormBaseRequester : public CUnkFormRequesterBase {
public:
    CFormBaseRequester(int p_unk0, int p_unk1, int p_unk2);

    int m_unk0x2ac;
};

// VTABLE: KNIGHTRIDER 0x006187a4
class CDGOOverlayElementAnimableText : public CUnkObject0x00552a00 {
public:
    CDGOOverlayElementAnimableText(void* p_unk, CDGOOverlayElementAnimableTextType* p_type);

    CUnkMember0x004a3570 m_unk0xe8; // 0xe8
    bool m_unk0x180;
    float m_unk0x184;
    bool m_unk0x188;
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x0053eab0
CUnkFormRequesterBase::CUnkFormRequesterBase(int p_unk0, int p_unk1)
    : CRaceMenuRequester(reinterpret_cast<void*>(p_unk0), reinterpret_cast<void*>(p_unk1))
{
}

// STUB: KNIGHTRIDER 0x004a3570
CUnkMember0x004a3570::CUnkMember0x004a3570(void* p_owner)
{
}

// FUNCTION: KNIGHTRIDER 0x0053e130
CFormBaseRequester::CFormBaseRequester(int p_unk0, int p_unk1, int p_unk2)
    : CUnkFormRequesterBase(p_unk0, p_unk1), m_unk0x2ac(p_unk2)
{
}

// FUNCTION: KNIGHTRIDER 0x00552760
CDGOOverlayElementAnimableText::CDGOOverlayElementAnimableText(void* p_unk, CDGOOverlayElementAnimableTextType* p_type)
    : CUnkObject0x00552a00(reinterpret_cast<int>(p_unk), p_type), m_unk0xe8(p_unk), m_unk0x180(false),
      m_unk0x184(1.0f), m_unk0x188(false)
{
}
