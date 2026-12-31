// Handing a colour to the property of a menu control that an animation drives. All the names here are ours; the class
// CUnkColourRef is CDaviMenuAnimationPropertyRef<NiColorA> in the game (from its RTTI).

struct CUnkColour {
    bool operator==(const CUnkColour& p_other) const
    {
        return r == p_other.r && g == p_other.g && b == p_other.b && a == p_other.a;
    }
    bool operator!=(const CUnkColour& p_other) const { return !(*this == p_other); }

    float r;
    float g;
    float b;
    float a;
};

class CUnkColourProperty {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual bool V14(CUnkColour p_value);

    void Set(CUnkColour p_value)
    {
        if (p_value != m_value) {
            V10();
            if (V14(p_value)) {
                m_old = m_value;
                m_value = p_value;
            }
            m_changed = true;
        }
    }

    char m_unk0x04[0x11 - 0x04];
    bool m_changed; // 0x11
    char m_unk0x12[0x2c - 0x12];
    CUnkColour m_old;   // 0x2c
    CUnkColour m_value; // 0x3c
};

class CUnkColourRef {
public:
    void Unk0x004a8a60();

    char m_unk0x00[0x10];
    CUnkColourProperty* m_property; // 0x10
    CUnkColour m_value;             // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004a8a60
void CUnkColourRef::Unk0x004a8a60()
{
    if (m_property) {
        m_property->Set(m_value);
    }
}
