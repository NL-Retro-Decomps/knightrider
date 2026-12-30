// Updates of the dynamic shadows that mark their object as changed. The class names are the game's (from its
// RTTI). The names of the members and functions are ours.

// The object of the shadow. LIKELY a NetImmerse object, of which these are the flags that ask for an update.
struct CUnkShadowObject {
    char m_unk0x00[0x14];   // 0x00
    unsigned short m_flags; // 0x14

    void Unk0xSet(bool p_clear)
    {
        if (!p_clear) {
            m_flags |= 1;
        }
        else {
            m_flags &= ~1;
        }
    }
};

struct CUnkSceneNodeTimer {
    void Unk0x0056b5b0();
};

struct CUnkShadowTarget {
    void Unk0x00582320(struct CUnkSceneNodeTimer* p_child);

    char m_unk0x00[0xe0]; // 0x00
    bool m_unk0xe0;       // 0xe0
};

class CDaviNiDynamicProjectedShadowQuad {
public:
    void Unk0x00602020();

    char m_unk0x00[0x54];        // 0x00
    int m_unk0x54;               // 0x54
    char m_unk0x58[0x38];        // 0x58
    CUnkShadowObject* m_unk0x90; // 0x90
};

class CDaviNiDynamicShadowMap {
public:
    virtual ~CDaviNiDynamicShadowMap();          // vtable+0x00
    virtual void Unk0x00602a60(int p_unused);    // vtable+0x04
    virtual void Unk0x00602a00(bool p_hidden);   // vtable+0x08
    virtual void Unk0x00602a40();                // vtable+0x0c
    virtual void UnkVirtual0x10() = 0;           // vtable+0x10
    virtual void UnkVirtual0x14() = 0;           // vtable+0x14

    void Unk0x006029c0();

    bool m_unk0x04;              // 0x04
    char m_unk0x05[0x2f];        // 0x05
    int m_unk0x34;               // 0x34
    char m_unk0x38[0x14];        // 0x38
    CUnkShadowTarget* m_unk0x4c; // 0x4c
    char m_unk0x50[0x04];        // 0x50
    CUnkShadowObject* m_unk0x54;      // 0x54
    char m_unk0x58[0x04];             // 0x58
    CUnkSceneNodeTimer* m_slots[16]; // 0x5c
};

// FUNCTION: KNIGHTRIDER 0x00602020
void CDaviNiDynamicProjectedShadowQuad::Unk0x00602020()
{
    m_unk0x90->m_flags |= 1;
    m_unk0x54 = 0;
}

// FUNCTION: KNIGHTRIDER 0x00602a00
void CDaviNiDynamicShadowMap::Unk0x00602a00(bool p_hidden)
{
    if (m_unk0x34 == 1) {
        m_unk0x54->Unk0xSet(p_hidden);
    }
    else {
        m_unk0x4c->m_unk0xe0 = p_hidden;
    }
}

// FUNCTION: KNIGHTRIDER 0x00602a40
void CDaviNiDynamicShadowMap::Unk0x00602a40()
{
    Unk0x006029c0();
    m_unk0x54->m_flags |= 1;
}

// FUNCTION: KNIGHTRIDER 0x00602a60
void CDaviNiDynamicShadowMap::Unk0x00602a60(int p_unused)
{
    Unk0x006029c0();
    m_unk0x54->m_flags |= 1;
    if (m_unk0x04) {
        if (!m_unk0x34) {
            UnkVirtual0x10();
        }
        else {
            m_unk0x54->m_flags &= ~1;
            UnkVirtual0x14();
        }
    }
}

// name guessed: Unk0x00609eb0, p_show, m_unk0x6c
class CDaviNiDynamicShadowVolume {
public:
    void Unk0x00609eb0(bool p_show);

    char m_unk0x00[0x54];
    int m_unk0x54; // 0x54
    char m_unk0x58[0x6c - 0x58];
    CUnkShadowObject* m_unk0x6c; // 0x6c
};

// FUNCTION: KNIGHTRIDER 0x00609eb0
void CDaviNiDynamicShadowVolume::Unk0x00609eb0(bool p_show)
{
    CUnkShadowObject* geometry = m_unk0x6c;
    if (!p_show) {
        geometry->m_flags |= 1;
        m_unk0x54 = 0;
    }
    else {
        geometry->m_flags &= ~1;
    }
}

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00582320
void CUnkShadowTarget::Unk0x00582320(CUnkSceneNodeTimer* p_child)
{
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// Takes the filled slots off the target and forgets them.
// FUNCTION: KNIGHTRIDER 0x006029c0
void CDaviNiDynamicShadowMap::Unk0x006029c0()
{
    for (int i = 0; i < 16; i++) {
        if (!m_slots[i]) {
            break;
        }
        m_unk0x4c->Unk0x00582320(m_slots[i]);
        m_slots[i]->Unk0x0056b5b0();
        m_slots[i] = 0;
    }
}
#pragma auto_inline(on)
