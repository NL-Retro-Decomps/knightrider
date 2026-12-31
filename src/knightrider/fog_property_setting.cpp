// Gives a node fog. NiFogProperty and NiProperty are the names in the program's RTTI (vtable 0x0060ef28); the others,
// but for the Davi ones, are ours.

#include "davi_rc_ptr.h"

class CUnkNiBase {
public:
    CUnkNiBase();
    virtual ~CUnkNiBase();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    int m_refs;
    int m_unk0x08[3];
};

struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c);
    float m_a;
    float m_b;
    float m_c;
};

class CUnkPropertyA {
public:
    void Unk0x004bf8f0(bool p_set, unsigned char p_bit);
};

class CUnkBitField {
public:
    void Unk0x00403db0(unsigned short p_value, unsigned short p_mask, unsigned short p_shift);
};

class NiProperty : public CUnkNiBase {
public:
    NiProperty() { m_flags = 0; }
    unsigned short m_flags;
};

// VTABLE: KNIGHTRIDER 0x0060ef28
class NiFogProperty : public NiProperty {
public:
    NiFogProperty() : m_colour(0.0f, 0.0f, 0.0f)
    {
        reinterpret_cast<CUnkPropertyA*>(this)->Unk0x004bf8f0(false, 1);
        m_depth = 1.0f;
        reinterpret_cast<CUnkBitField*>(this)->Unk0x00403db0(0, 3, 3);
        m_colour = CUnkThree(0.0f, 0.0f, 0.0f);
    }
    virtual ~NiFogProperty();
    void SetOn(bool p_on)
    {
        if (p_on) {
            m_flags |= 2;
        }
        else {
            m_flags &= ~2;
        }
    }
    void SetMode(int p_mode) { m_flags = (m_flags & ~(3 << 3)) | (p_mode << 3); }
    float m_depth;
    CUnkThree m_colour;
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
    int m_refs;
};

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value);
    int m_unk0x00[2];
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0();
};

struct CUnkFogNode {
    char m_unk0x00[0xbc];
    CUnkCarriedSet m_set;
};

class CUnkFogSettings {
public:
    void Unk0x0041fbc0(CUnkFogNode* p_node);
    bool m_on;
    CUnkThree m_colour;
    float m_depth;
};

// The depth is never below nothing.
// FUNCTION: KNIGHTRIDER 0x0041fbc0
void CUnkFogSettings::Unk0x0041fbc0(CUnkFogNode* p_node)
{
    NiFogProperty* fog = new NiFogProperty;
    fog->SetOn(m_on);
    fog->m_colour = m_colour;
    float depth = m_depth;
    if (depth < 0.0f) {
        depth = 0.0f;
    }
    fog->m_depth = depth;
    fog->SetMode(0);
    p_node->m_set.Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted>(reinterpret_cast<CUnkPlainCounted*>(fog)));
    reinterpret_cast<CUnkSceneNodeTimer*>(p_node)->Unk0x0056b1f0();
    if (p_node) {
        reinterpret_cast<CUnkPlainCounted*>(p_node)->Release();
    }
}
