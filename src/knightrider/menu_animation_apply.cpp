// What an animation step does to the menu property it refers to: it gives the property its value, if that differs.
// The game's RTTI calls these CDaviMenuAnimationPropertyRef<T>; the classes and member names here are ours. One body
// serves bool and char.

template <class T>
class CUnkAnimatedProperty {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual bool Unk0x14(T p_value);

    void Change(T p_value)
    {
        if (p_value != m_value) {
            Unk0x10();
            if (Unk0x14(p_value)) {
                m_previous = m_value;
                m_value = p_value;
            }
            m_changed = true;
        }
    }

    void Back()
    {
        m_changed = false;
        Unk0x0c();
    }

    char m_unk0x04[0x0d];
    bool m_changed; // 0x11
    char m_unk0x12[0x1a];
    T m_previous; // 0x2c
    T m_value;
};

template <class T>
class CUnkAnimationStep {
public:
    void Apply();
    void Reset();

    char m_unk0x00[0x10];
    CUnkAnimatedProperty<T>* m_property; // 0x10
    T m_value;                           // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004a8920
void CUnkAnimationStep<bool>::Apply()
{
    if (m_property) {
        m_property->Change(m_value);
    }
}

// FUNCTION: KNIGHTRIDER 0x004a8980
void CUnkAnimationStep<float>::Apply()
{
    if (m_property) {
        m_property->Change(m_value);
    }
}

// FUNCTION: KNIGHTRIDER 0x004a8cb0
void CUnkAnimationStep<int>::Apply()
{
    if (m_property) {
        m_property->Change(m_value);
    }
}

// FUNCTION: KNIGHTRIDER 0x004a89d0
void CUnkAnimationStep<bool>::Reset()
{
    if (m_property) {
        m_property->Back();
    }
}

// The carousel's step only does this while its two numbers differ.
class CDaviMenuAnimationCarouselRef {
public:
    void Unk0x00493c30();

    char m_unk0x00[0x10];
    CUnkAnimatedProperty<int>* m_property; // 0x10
    int m_value;                           // 0x14
    int m_unk0x18;                         // 0x18
    int m_unk0x1c;                         // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00493c30
void CDaviMenuAnimationCarouselRef::Unk0x00493c30()
{
    if (m_unk0x18 != m_unk0x1c && m_property) {
        m_property->Change(m_value);
    }
}

// The edit line's step, likewise.
class CDaviMenuAnimationEditRef {
public:
    void Unk0x00496680();

    char m_unk0x00[0x10];
    CUnkAnimatedProperty<bool>* m_property; // 0x10
    bool m_value;                           // 0x14
    char m_unk0x15[3];
    bool m_unk0x18; // 0x18
    bool m_unk0x19; // 0x19
};

// FUNCTION: KNIGHTRIDER 0x00496680
void CDaviMenuAnimationEditRef::Unk0x00496680()
{
    if (m_unk0x18 != m_unk0x19 && m_property) {
        m_property->Change(m_value);
    }
}
