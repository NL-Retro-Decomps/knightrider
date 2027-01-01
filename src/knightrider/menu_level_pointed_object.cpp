// Telling the objects of a menu level which of them is pointed at. CDaviObjectWithRefProp and CDaviObjectRefProp are
// the game's names (from its RTTI), the others are ours. LIKELY CUnkPageView is the game's CDaviMenuLevel: 0x0049f410
// lies between functions of that class.

#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CFixedProperty;

// The program shares one destructor of a counted pointer (ini_file_system.cpp).
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();
    CFixedProperty* m_object; // 0x00
};

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60(); // leaf_getters_100d.cpp
};

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

class CDaviObjectRefProp;

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

// LIKELY what the last three do: 0x0049f410 calls 0x68 while the object stays the same, 0x70 on the old object when it
// changes and 0x6c on the new one.
class CUnkPageItem {
public:
    virtual void V00(int p_flags);
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual bool Stay(int p_x, int p_y, int p_value);  // 0x68
    virtual bool Enter(int p_x, int p_y, int p_value); // 0x6c
    virtual bool Leave(int p_x, int p_y, int p_value); // 0x70
};

class CDaviObjectRefProp : public CDaviRC {
public:
    CUnkPageItem* m_object; // 0x08
};

// What Unk0x004da710 gives: its end also ends an object that nothing else uses.
struct CUnkFoundRef {
    __forceinline ~CUnkFoundRef()
    {
        CDaviObjectRefProp* proxy = reinterpret_cast<CDaviObjectRefProp*>(m_ref.m_object);
        if (proxy) {
            CUnkPageItem* object = proxy->m_object;
            if (object) {
                int uses = reinterpret_cast<CLeaf0x00401c60*>(object)->Unk0x00401c60();
                if (uses == 1) {
                    // The flag 1 frees the memory. LIKELY the original has a 1 here: the compiler passes the register
                    // that it has just compared with 1.
                    object->V00(uses);
                }
            }
        }
    }

    CDaviRCPtr<CFixedProperty> m_ref; // 0x00
};

typedef CUnkFoundRef (CDaviObjectWithRefProp::*CUnkGetRef)();

struct CUnkHeldRef {
    CUnkHeldRef(const CUnkFoundRef& p_found)
    {
        CDaviRC* object = reinterpret_cast<CDaviRC*>(p_found.m_ref.m_object);
        m_ref.m_object = reinterpret_cast<CFixedProperty*>(object);
        if (object) {
            object->AddRef();
        }
    }

    CDaviRCPtr<CFixedProperty> m_ref; // 0x00
};

// A pointer to an object that may go before the pointer does.
class CUnkObjectPtr {
public:
    bool IsSet() const { return Get() != 0; }
    CUnkPageItem* Get() const { return !m_proxy ? 0 : m_proxy->m_object; }
    CUnkPageItem* operator->() const { return m_proxy->m_object; }

    void Drop()
    {
        if (m_proxy) {
            m_proxy->Release();
        }
        m_proxy = 0;
    }
    void operator=(CUnkPageItem* p_object)
    {
        if (!p_object) {
            Drop();
        }
        else {
            CUnkHeldRef held((reinterpret_cast<CDaviObjectWithRefProp*>(p_object)->*reinterpret_cast<CUnkGetRef>(
                &CDaviObjectWithRefProp::Unk0x004da710))());
            reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(held.m_ref.m_object));
        }
    }

    CDaviObjectRefProp* m_proxy; // 0x00
};

struct CUnkPageWindow;

struct CUnkPageView {
    CUnkPageItem* Unk0x0049f140(); // menu_level_picking.cpp
    bool Unk0x0049f410(int p_x, int p_y);

    char m_unk0x00[0x90];
    int m_value;              // 0x90
    CUnkPageWindow* m_window; // 0x94
    CUnkObjectPtr m_over;     // 0x98
};

// Finds the object that is pointed at now, tells the old and the new one, and keeps a reference to the new one.
// FUNCTION: KNIGHTRIDER 0x0049f410
bool CUnkPageView::Unk0x0049f410(int p_x, int p_y)
{
    bool handled = false;
    CUnkPageItem* object = Unk0x0049f140();
    if (m_over.IsSet()) {
        if (m_over.Get() == object) {
            return object->Stay(p_x, p_y, m_value);
        }
        handled = m_over->Leave(p_x, p_y, m_value);
    }
    m_over = object;
    if (m_over.IsSet()) {
        return m_over->Enter(p_x, p_y, m_value);
    }
    return handled;
}
