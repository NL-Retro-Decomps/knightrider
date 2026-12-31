#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// A menu property can hand a value to an animation: it makes a reference that holds the property and the
// value, and adds it to the animation of the object that owns the property. CDaviMenuProperty,
// CDaviMenuAnimationRef and CDaviMenuAnimationPropertyRef are the game's names (from its RTTI); members,
// functions and the other classes are ours.

// The sizes of these two are those of the values the functions copy; the members are ours.
class NiPoint2 {
public:
    float x, y;
};

class NiColorA {
public:
    float r, g, b, a;
};

class CDaviMenuControlField;
class CDaviMenuAnimationRef;

class CDaviMenuObject : public CDaviRC {
public:
    CDaviMenuObject(); // director_and_property_steps.cpp
    // The same, put in place where the original does so; the argument is not used.
    CDaviMenuObject(int) {}
};

// The copy of CopyItems (davi_array.h) for these pointers, which the growth below calls.
#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0060a2f0
CDaviMenuAnimationRef** CopyPointers(
    CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end, CDaviMenuAnimationRef** p_to)
{
    for (; p_from != p_end; p_from++) {
        new (p_to) CDaviMenuAnimationRef*(*p_from);
        p_to++;
    }
    return p_to;
}
#pragma auto_inline(on)

// A growing row of references. It grows as DaviArray does, but copies with a call.
class CUnkAnimationRefArray {
public:
    void Add(CDaviMenuAnimationRef* p_ref)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity(1));
        }
        new (m_items + m_count) CDaviMenuAnimationRef*(p_ref);
        m_count++;
    }

    // Grows as Add does, but with the Reserve of the row of pointers that the linker kept.
    void AddThroughRow(CDaviMenuAnimationRef* p_ref);

    int NextCapacity(int p_added) const
    {
        int capacity = m_count + (p_added < m_count ? m_count : p_added);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }

    void Reserve(int p_capacity)
    {
        CDaviMenuAnimationRef** items =
            (CDaviMenuAnimationRef**) operator new(p_capacity * sizeof(CDaviMenuAnimationRef*));
        CopyPointers(m_items, m_items + m_count, items);
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }

    CDaviMenuAnimationRef** m_items; // 0x00
    int m_count;                     // 0x04
    int m_capacity;                  // 0x08
};

struct IniEntry;

// The row of pointers whose Reserve the linker kept for all of them.
template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity); // ini_file.cpp
};

inline void CUnkAnimationRefArray::AddThroughRow(CDaviMenuAnimationRef* p_ref)
{
    if (m_count + 1 > m_capacity) {
        reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(NextCapacity(1));
    }
    new (m_items + m_count) CDaviMenuAnimationRef*(p_ref);
    m_count++;
}

class CUnkMenuAnimation : public CDaviRC {
public:
    void Add(CDaviMenuAnimationRef* p_ref);

    char m_unk0x08[0x1c - 0x08];
    CUnkAnimationRefArray m_refs;           // 0x1c
};

// VTABLE: KNIGHTRIDER 0x00610fdc
class CDaviMenuAnimationRef : public CDaviMenuObject {
public:
    CDaviMenuAnimationRef(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e)
        : CDaviMenuObject(0), m_animation(0), m_unk0x0c(p_unk0x0c), m_unk0x0d(p_unk0x0d), m_unk0x0e(p_unk0x0e)
    {
    }
    // As above, but with a call of the constructor of the base.
    CDaviMenuAnimationRef(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e, int)
        : m_animation(0), m_unk0x0c(p_unk0x0c), m_unk0x0d(p_unk0x0d), m_unk0x0e(p_unk0x0e)
    {
    }

    CUnkMenuAnimation* m_animation; // 0x08
    bool m_unk0x0c;                 // 0x0c
    bool m_unk0x0d;                 // 0x0d
    bool m_unk0x0e;                 // 0x0e
};

inline void CUnkMenuAnimation::Add(CDaviMenuAnimationRef* p_ref)
{
    if (p_ref) {
        p_ref->m_animation = this;
        m_refs.Add(p_ref);
    }
}

template <class T>
class CDaviMenuProperty;

template <class T>
class CDaviMenuAnimationPropertyRef : public CDaviMenuAnimationRef {
public:
    CDaviMenuAnimationPropertyRef(CDaviMenuProperty<T>* p_property, T p_value, bool p_unk0x0c = false,
        bool p_unk0x0d = false, bool p_unk0x0e = true)
        : CDaviMenuAnimationRef(p_unk0x0c, p_unk0x0d, p_unk0x0e), m_property(p_property), m_value(p_value)
    {
    }

    CDaviMenuProperty<T>* m_property; // 0x10
    T m_value;                        // 0x14
};

class CUnkMenuPropertyOwner {
public:
    char m_unk0x00[0xc4];
    CDaviRCPtr<CUnkMenuAnimation> m_animation; // 0xc4
};

// VTABLE: KNIGHTRIDER 0x00611048
class CDaviMenuAnimationControlRef : public CDaviMenuAnimationRef {
public:
    CDaviMenuAnimationControlRef(CUnkMenuPropertyOwner* p_control)
        : CDaviMenuAnimationRef(true, true, false), m_control(p_control)
    {
    }
    CDaviMenuAnimationControlRef(CUnkMenuPropertyOwner* p_control, int)
        : CDaviMenuAnimationRef(true, true, false, 0), m_control(p_control)
    {
    }

    CUnkMenuPropertyOwner* m_control; // 0x10
};

class CDaviMenuPropertyBase : public CDaviMenuObject {
public:
    CUnkMenuPropertyOwner* m_owner; // 0x08
};

template <class T>
class CDaviMenuProperty : public CDaviMenuPropertyBase {
public:
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void AnimateOwner(T p_value); // vtable+0x18, the value is not used
    virtual void Animate(T p_value); // vtable+0x1c
};

template <class T>
void CDaviMenuProperty<T>::AnimateOwner(T p_value)
{
    CDaviMenuAnimationControlRef* ref = new CDaviMenuAnimationControlRef(m_owner);
    CDaviRCPtr<CUnkMenuAnimation> animation = m_owner->m_animation;
    animation->Add(ref);
}

template <class T>
void CDaviMenuProperty<T>::Animate(T p_value)
{
    CDaviMenuAnimationPropertyRef<T>* ref = new CDaviMenuAnimationPropertyRef<T>(this, p_value);
    CDaviRCPtr<CUnkMenuAnimation> animation = m_owner->m_animation;
    if (ref) {
        ref->m_animation = animation.Get();
        animation->m_refs.Add(ref);
    }
}

// NetImmerse's smart pointer; only what the program shows of it.
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer<T>& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->m_references++;
        }
    }
    ~NiPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    T* m_object;
};

class NiNode {
public:
    virtual ~NiNode();

    int m_references; // 0x04

    void Release()
    {
        if (--m_references == 0) {
            delete this;
        }
    }
};

class CDaviNiFont : public CDaviRC {};

// The constructors that no property of this file calls.
template class CDaviMenuAnimationPropertyRef<int>;
template class CDaviMenuAnimationPropertyRef<CDaviRCPtr<CDaviNiFont> >;
template class CDaviMenuAnimationPropertyRef<NiPointer<NiNode> >;

// VTABLE: KNIGHTRIDER 0x0061280c
// class CDaviMenuAnimationPropertyRef<CDaviRCPtr<CDaviNiFont>>

// VTABLE: KNIGHTRIDER 0x00612824
// class CDaviMenuAnimationPropertyRef<NiPointer<NiNode>>

// TEMPLATE: KNIGHTRIDER 0x004a8590
// CDaviMenuAnimationPropertyRef<int>::CDaviMenuAnimationPropertyRef<int>

// TEMPLATE: KNIGHTRIDER 0x004a8be0
// CDaviMenuAnimationPropertyRef<CDaviRCPtr<CDaviNiFont> >::CDaviMenuAnimationPropertyRef<CDaviRCPtr<CDaviNiFont> >

// TEMPLATE: KNIGHTRIDER 0x004a8cf0
// CDaviMenuAnimationPropertyRef<NiPointer<NiNode> >::CDaviMenuAnimationPropertyRef<NiPointer<NiNode> >

// VTABLE: KNIGHTRIDER 0x00612608
// class CDaviMenuAnimationPropertyRef<bool>

// VTABLE: KNIGHTRIDER 0x00612620
// class CDaviMenuAnimationPropertyRef<int>

// VTABLE: KNIGHTRIDER 0x0061265c
// class CDaviMenuAnimationPropertyRef<char>

// VTABLE: KNIGHTRIDER 0x00612698
// class CDaviMenuAnimationPropertyRef<float>

// VTABLE: KNIGHTRIDER 0x00612794
// class CDaviMenuAnimationPropertyRef<CDaviMenuControlField *>

// TEMPLATE: KNIGHTRIDER 0x004a6bf0
// CDaviMenuProperty<bool>::Animate

// TEMPLATE: KNIGHTRIDER 0x004a6ea0
// CDaviMenuProperty<int>::Animate

// TEMPLATE: KNIGHTRIDER 0x004a7060
// CDaviMenuProperty<char>::Animate

// TEMPLATE: KNIGHTRIDER 0x004a7220
// CDaviMenuProperty<float>::Animate

// TEMPLATE: KNIGHTRIDER 0x004a80c0
// CDaviMenuProperty<CDaviMenuControlField *>::Animate

// VTABLE: KNIGHTRIDER 0x006126d4
// class CDaviMenuAnimationPropertyRef<NiPoint2>

// VTABLE: KNIGHTRIDER 0x00612710
// class CDaviMenuAnimationPropertyRef<NiColorA>

// VTABLE: KNIGHTRIDER 0x006127f4
// class CDaviMenuAnimationPropertyRef<DaviString>

// TEMPLATE: KNIGHTRIDER 0x004a8b30
// CDaviMenuAnimationPropertyRef<DaviString>::CDaviMenuAnimationPropertyRef<DaviString>

// TEMPLATE: KNIGHTRIDER 0x004a74e0
// CDaviMenuProperty<NiPoint2>::Animate

// TEMPLATE: KNIGHTRIDER 0x004a77d0
// CDaviMenuProperty<NiColorA>::Animate

// TEMPLATE: KNIGHTRIDER 0x004a7b00
// CDaviMenuProperty<DaviString>::Animate

// TEMPLATE: KNIGHTRIDER 0x004a6db0
// CDaviMenuProperty<int>::AnimateOwner

// TEMPLATE: KNIGHTRIDER 0x004a73f0
// CDaviMenuProperty<NiPoint2>::AnimateOwner

// TEMPLATE: KNIGHTRIDER 0x004a76e0
// CDaviMenuProperty<NiColorA>::AnimateOwner

// TEMPLATE: KNIGHTRIDER 0x004a7a10
// CDaviMenuProperty<DaviString>::AnimateOwner

template class CDaviMenuProperty<bool>;
template class CDaviMenuProperty<int>;
template class CDaviMenuProperty<char>;
template class CDaviMenuProperty<float>;
template class CDaviMenuProperty<CDaviMenuControlField*>;
template class CDaviMenuProperty<NiPoint2>;
template class CDaviMenuProperty<NiColorA>;
template class CDaviMenuProperty<DaviString>;

// For these two values the original adds the reference through the row of pointers of davi_array.h, whose
// growth is a call of the copy that the linker kept (that of IniEntry's).
struct IniEntry;

#define UNK_ANIMATE_THROUGH_ROW(VALUE)                                                                          \
    template <>                                                                                                 \
    void CDaviMenuProperty<VALUE >::Animate(VALUE p_value)                                                       \
    {                                                                                                           \
        CDaviMenuAnimationPropertyRef<VALUE >* ref = new CDaviMenuAnimationPropertyRef<VALUE >(this, p_value);    \
        CDaviRCPtr<CUnkMenuAnimation> animation = m_owner->m_animation;                                         \
        if (ref) {                                                                                              \
            ref->m_animation = animation.Get();                                                                 \
            animation->m_refs.AddThroughRow(ref);                                                               \
        }                                                                                                       \
    }

// TEMPLATE: KNIGHTRIDER 0x004a7ed0
// CDaviMenuProperty<CDaviRCPtr<CDaviNiFont> >::Animate

UNK_ANIMATE_THROUGH_ROW(CDaviRCPtr<CDaviNiFont>)

// TEMPLATE: KNIGHTRIDER 0x004a83b0
// CDaviMenuProperty<NiPointer<NiNode> >::Animate

UNK_ANIMATE_THROUGH_ROW(NiPointer<NiNode>)

#define UNK_ANIMATE_OWNER_THROUGH_ROW(VALUE)                                                                    \
    template <>                                                                                                 \
    void CDaviMenuProperty<VALUE >::AnimateOwner(VALUE p_value)                                                  \
    {                                                                                                           \
        CDaviMenuAnimationControlRef* ref = new CDaviMenuAnimationControlRef(m_owner, 0);                       \
        CDaviRCPtr<CUnkMenuAnimation> animation = m_owner->m_animation;                                         \
        if (ref) {                                                                                              \
            ref->m_animation = animation.Get();                                                                 \
            animation->m_refs.AddThroughRow(ref);                                                               \
        }                                                                                                       \
    }

// TEMPLATE: KNIGHTRIDER 0x004a7df0
// CDaviMenuProperty<CDaviRCPtr<CDaviNiFont> >::AnimateOwner

UNK_ANIMATE_OWNER_THROUGH_ROW(CDaviRCPtr<CDaviNiFont>)

// TEMPLATE: KNIGHTRIDER 0x004a82d0
// CDaviMenuProperty<NiPointer<NiNode> >::AnimateOwner

UNK_ANIMATE_OWNER_THROUGH_ROW(NiPointer<NiNode>)
