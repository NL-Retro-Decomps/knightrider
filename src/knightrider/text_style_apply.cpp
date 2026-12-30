// Handing the values of a form to the text it sets up. All names are ours, but CFixedProperty, the game's.

#include "davi_string.h"

struct CRefCounted;

class CFixedProperty {
public:
    void* m_unk0x00;
    int m_refs;
};

// The pointer whose assignment and destructor are calls here (ini_file_system.cpp).
template <class T>
class CDaviRCPtr;

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr() {}
    ~CDaviRCPtr();
    void operator=(const CDaviRCPtr<CFixedProperty>& p_other);
    bool operator!=(const CDaviRCPtr<CFixedProperty>& p_other) const { return m_object != p_other.m_object; }

    CFixedProperty* m_object; // 0x00
};

class CLeaf0x004a8090 {
public:
    void Unk0x004a8090(CRefCounted** p_out, int p_unk); // leaf_getters_100.cpp
};

class CLeaf0x004a5160 {
public:
    void Unk0x004a5160(unsigned char p_unk); // leaf_getters_100.cpp
};

class CUnkCallee0x004a4630 {
public:
    void Unk0x004a4630(); // small_methods.cpp
};

struct CUnkPair2 {
    int Unk0x00495900(const CUnkPair2& p_other) const; // tiny_methods.cpp

    float m_x;
    float m_y;
};

struct CUnkQuad0x004898c0 {
    int Unk0x004898c0(const CUnkQuad0x004898c0& p_other) const; // record_constructors_small.cpp

    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

typedef bool (CUnkPair2::*CUnkSamePair)(const CUnkPair2&) const;
typedef bool (CUnkQuad0x004898c0::*CUnkSameQuad)(const CUnkQuad0x004898c0&) const;

struct CUnkStyledText {
    char m_unk0x00[0x08];
    int m_unk0x08;
    unsigned char m_unk0x0c;
    char m_unk0x0d[0x10 - 0x0d];
    CUnkPair2 m_unk0x10;
    unsigned char m_unk0x18;
    char m_unk0x19[0x1c - 0x19];
    CUnkQuad0x004898c0 m_unk0x1c;
    unsigned char m_unk0x2c;
    char m_unk0x2d[0x30 - 0x2d];
    CUnkPair2 m_unk0x30;
    unsigned char m_unk0x38;
    unsigned char m_unk0x39;
    char m_unk0x3a[0x3c - 0x3a];
    CDaviRCPtr<CFixedProperty> m_unk0x3c;
    int m_unk0x40;
    float m_unk0x44;
    DaviString m_unk0x48;
    int m_unk0x4c;
    char m_unk0x50;
    bool m_moved;  // 0x51
    bool m_redraw; // 0x52
    bool m_unk0x53;

    void SetFirst(int p_value)
    {
        if (m_unk0x08 != p_value) {
            m_unk0x08 = p_value;
            m_moved = true;
        }
    }
    void SetSecond(unsigned char p_value)
    {
        if (m_unk0x0c != p_value) {
            m_unk0x0c = p_value;
            m_redraw = true;
        }
    }
    void SetFirstPair(CUnkPair2 p_value)
    {
        if (!(m_unk0x10.*reinterpret_cast<CUnkSamePair>(&CUnkPair2::Unk0x00495900))(p_value)) {
            m_unk0x10 = p_value;
            m_moved = true;
        }
    }
    void SetThird(unsigned char p_value)
    {
        if (m_unk0x18 != p_value) {
            m_unk0x18 = p_value;
            m_moved = true;
        }
    }
    void SetQuad(CUnkQuad0x004898c0 p_value)
    {
        if (!(m_unk0x1c.*reinterpret_cast<CUnkSameQuad>(&CUnkQuad0x004898c0::Unk0x004898c0))(p_value)) {
            m_unk0x1c = p_value;
            m_redraw = true;
            m_moved = true;
        }
    }
    void SetFourth(unsigned char p_value)
    {
        if (m_unk0x2c != p_value) {
            m_unk0x2c = p_value;
            m_moved = true;
        }
    }
    void SetSecondPair(CUnkPair2 p_value)
    {
        if (!(m_unk0x30.*reinterpret_cast<CUnkSamePair>(&CUnkPair2::Unk0x00495900))(p_value)) {
            m_unk0x30 = p_value;
            m_moved = true;
        }
    }
    void SetFifth(unsigned char p_value)
    {
        if (m_unk0x38 != p_value) {
            m_unk0x38 = p_value;
            m_moved = true;
            m_redraw = true;
            m_unk0x53 = true;
        }
    }
    void SetSixth(unsigned char p_value)
    {
        if (m_unk0x39 != p_value) {
            m_unk0x39 = p_value;
            m_moved = true;
            m_redraw = true;
            m_unk0x53 = true;
        }
    }
    void SetFont(const CDaviRCPtr<CFixedProperty>& p_value)
    {
        if (m_unk0x3c != p_value) {
            m_unk0x3c = p_value;
            m_moved = true;
            m_redraw = true;
        }
    }
    void SetSeventh(int p_value)
    {
        if (m_unk0x40 != p_value) {
            m_unk0x40 = p_value;
            m_moved = true;
        }
    }
    void SetSize(float p_value)
    {
        if (p_value != m_unk0x44) {
            m_unk0x44 = p_value;
            m_moved = true;
        }
    }
    void SetName(const DaviString& p_value)
    {
        if (m_unk0x48 != p_value) {
            m_unk0x48 = p_value;
            m_moved = true;
        }
    }
    void SetValue(int p_value)
    {
        if (m_unk0x4c != p_value) {
            m_unk0x4c = p_value;
            m_moved = true;
        }
    }
};

class CUnkTextForm {
public:
    void Unk0x004956d0();

    char m_unk0x000[0x3cc];
    CUnkStyledText m_text; // 0x3cc
    char m_unk0x420[0x498 - 0x420];
    int m_at; // 0x498
    char m_unk0x49c[0x568 - 0x49c];
    int m_unk0x568;
    char m_unk0x56c[0x59a - 0x56c];
    unsigned char m_unk0x59a;
    char m_unk0x59b[0x608 - 0x59b];
    CUnkPair2 m_unk0x608;
    char m_unk0x610[0x63e - 0x610];
    unsigned char m_unk0x63e;
    char m_unk0x63f[0x6bc - 0x63f];
    CUnkQuad0x004898c0 m_unk0x6bc;
    char m_unk0x6cc[0x6fa - 0x6cc];
    unsigned char m_unk0x6fa;
    char m_unk0x6fb[0x738 - 0x6fb];
    CUnkPair2 m_unk0x738;
    char m_unk0x740[0x76e - 0x740];
    unsigned char m_unk0x76e;
    char m_unk0x76f[0x7ce - 0x76f];
    unsigned char m_unk0x7ce;
    char m_unk0x7cf[0x800 - 0x7cf];
    char m_fonts[0x86c - 0x800]; // 0x800
    int m_unk0x86c;
    char m_unk0x870[0x8a4 - 0x870];
    float m_unk0x8a4;
    char m_unk0x8a8[0x90e - 0x8a8];
    unsigned char m_unk0x90e;
    char m_unk0x90f[0x940 - 0x90f];
    DaviString* m_names; // 0x940
    char m_unk0x944[0x94c - 0x944];
    int* m_values; // 0x94c
};

// FUNCTION: KNIGHTRIDER 0x004956d0
void CUnkTextForm::Unk0x004956d0()
{
    CDaviRCPtr<CFixedProperty> font;
    reinterpret_cast<CLeaf0x004a8090*>(m_fonts)->Unk0x004a8090(reinterpret_cast<CRefCounted**>(&font), 2);
    CUnkStyledText* text = &m_text;
    text->SetFirst(m_unk0x568);
    text->SetSecond(m_unk0x59a);
    text->SetFirstPair(m_unk0x608);
    text->SetThird(m_unk0x63e);
    text->SetQuad(m_unk0x6bc);
    text->SetFourth(m_unk0x6fa);
    text->SetSecondPair(m_unk0x738);
    text->SetFifth(m_unk0x76e);
    text->SetSixth(m_unk0x7ce);
    text->SetFont(font);
    text->SetSeventh(m_unk0x86c);
    text->SetSize(m_unk0x8a4);
    text->SetName(m_names[m_at]);
    text->SetValue(m_values[m_at]);
    reinterpret_cast<CLeaf0x004a5160*>(text)->Unk0x004a5160(m_unk0x90e);
    reinterpret_cast<CUnkCallee0x004a4630*>(text)->Unk0x004a4630();
}
