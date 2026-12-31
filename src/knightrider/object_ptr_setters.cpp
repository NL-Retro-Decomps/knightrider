// Pointing at a game object through its reference. CDaviObjectWithRefProp and CDaviObjectRefProp are the game's
// names (from its RTTI) and so is CDaviObjectPtr (from its templates); the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviObjectRefProp;

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

// What an object that can be held has: the count of its holders.
class CUnkHeldObject {
public:
    virtual void Delete(int p_flags);

    int Unk0x00401c60() const;

    CDaviRC* m_prop; // 0x04
};

class CDaviObjectRefProp : public CDaviRC {
public:
    CUnkHeldObject* m_object; // 0x08
};

struct CUnkCounts : public CDaviRC {
    int Count() const { return m_refs; }
};

inline int CUnkHeldObject::Unk0x00401c60() const
{
    return m_prop ? static_cast<const CUnkCounts*>(m_prop)->Count() - 1 : 0;
}

template <class T>
class CDaviObjectPtr {
public:
    CDaviObjectPtr(T* p_object) : m_prop(reinterpret_cast<CDaviObjectWithRefProp*>(p_object)->Unk0x004da710()) {}
    ~CDaviObjectPtr()
    {
        CDaviObjectRefProp* prop = m_prop.Get();
        if (prop && prop->m_object) {
            CUnkHeldObject* object = prop->m_object;
            if (object->Unk0x00401c60() == 1) {
                object->Delete(1);
            }
        }
    }

    CDaviObjectPtr<T>& operator=(T* p_object);

    CDaviRCPtr<CDaviObjectRefProp> m_prop; // 0x00
};

// What the reference is taken as. The steps are LIKELY: with two of them, the compiler stops putting DeleteThis in
// place where the original does.
template <class T>
struct CUnkTakenRefBase {
    ~CUnkTakenRefBase() {}

    CDaviObjectPtr<T> m_ref; // 0x00
};

template <class T>
struct CUnkTakenRef : public CUnkTakenRefBase<T> {
    ~CUnkTakenRef() {}
    const CDaviRCPtr<CDaviObjectRefProp>& Prop() const { return m_ref.m_prop; }
};

template <class T>
__forceinline CDaviObjectPtr<T>& CDaviObjectPtr<T>::operator=(T* p_object)
{
    if (!p_object) {
        m_prop = static_cast<CDaviObjectRefProp*>(0);
    }
    else {
        typedef CUnkTakenRef<T> (CDaviObjectWithRefProp::*GetRef)();
        CDaviRCPtr<CDaviObjectRefProp> prop((reinterpret_cast<CDaviObjectWithRefProp*>(p_object)->*reinterpret_cast<GetRef>(
            &CDaviObjectWithRefProp::Unk0x004da710))().Prop());
        m_prop = prop;
    }
    return *this;
}

class CUnkTarget0x0043b770 : public CUnkHeldObject {};

// Three steps more here, where the assignment is a function of its own. LIKELY as well.
template <int Steps>
struct CUnkDeeperRef : public CUnkDeeperRef<Steps - 1> {
    ~CUnkDeeperRef() {}
};

template <>
struct CUnkDeeperRef<0> : public CUnkTakenRefBase<CUnkTarget0x0043b770> {
    ~CUnkDeeperRef() {}
};

template <>
struct CUnkTakenRef<CUnkTarget0x0043b770> : public CUnkDeeperRef<2> {
    ~CUnkTakenRef() {}
    const CDaviRCPtr<CDaviObjectRefProp>& Prop() const { return m_ref.m_prop; }
};

// TEMPLATE: KNIGHTRIDER 0x0043b770
// CDaviObjectPtr<CUnkTarget0x0043b770>::operator=
CDaviObjectPtr<CUnkTarget0x0043b770>& (CDaviObjectPtr<CUnkTarget0x0043b770>::*g_setTarget)(CUnkTarget0x0043b770*) =
    &CDaviObjectPtr<CUnkTarget0x0043b770>::operator=;

class CUnkTarget0x0041e570 : public CUnkHeldObject {};
class CUnkTarget0x00602210 : public CUnkHeldObject {};

class CUnkHolder0x0041e570 {
public:
    void Unk0x0041e570(CUnkTarget0x0041e570* p_object);

    char m_unk0x00[0x0c];
    CDaviObjectPtr<CUnkTarget0x0041e570> m_object; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0041e570
void CUnkHolder0x0041e570::Unk0x0041e570(CUnkTarget0x0041e570* p_object)
{
    m_object = p_object;
}

class CUnkHolder0x00602210 {
public:
    void Unk0x00602210(CUnkTarget0x00602210* p_object);

    char m_unk0x00[0x48];
    CDaviObjectPtr<CUnkTarget0x00602210> m_object; // 0x48
};

// FUNCTION: KNIGHTRIDER 0x00602210
void CUnkHolder0x00602210::Unk0x00602210(CUnkTarget0x00602210* p_object)
{
    m_object = p_object;
}
