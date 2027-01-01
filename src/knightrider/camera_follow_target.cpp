// The camera that follows a vehicle takes the vehicle it has to follow. The class names are the game's (from its RTTI),
// except those with Unk; the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviObjectWithRefProp;

// What the pointers to a game object count: the object keeps one reference to it itself.
class CDaviRefProxy : public CDaviRC {
public:
    CDaviObjectWithRefProp* GetObject() const { return m_object; }

    CDaviObjectWithRefProp* m_object; // 0x08
};

class CDaviObjectRefProp;

class CDaviObjectWithRefProp {
public:
    virtual void* Delete(unsigned int p_flags); // the deleting destructor

    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp

    CDaviRefProxy* m_proxy; // 0x04
};

class CDaviGameObject : public CDaviObjectWithRefProp {
};

class CVehicle : public CDaviGameObject {
};

// A pointer to a game object that empties when the object goes.
class CUnkTargetPtr {
public:
    CUnkTargetPtr() {}
    ~CUnkTargetPtr()
    {
        if (m_proxy.Get() && m_proxy->GetObject()) {
            CDaviObjectWithRefProp* object = m_proxy->GetObject();
            if (object->m_proxy && object->m_proxy->Refs() - 1 == 1) {
                object->Delete(1);
            }
        }
    }

    CDaviObjectWithRefProp* Held() const { return !m_proxy.Get() ? 0 : m_proxy->GetObject(); }

    void operator=(CDaviObjectWithRefProp* p_object)
    {
        if (!p_object) {
            m_proxy = 0;
        }
        else {
            // 0x004da710 has another return type in object_ref_prop.cpp.
            typedef CUnkTargetPtr (CDaviObjectWithRefProp::*CUnkGetRef)();
            CDaviRCPtr<CDaviRefProxy> found(
                (p_object->*reinterpret_cast<CUnkGetRef>(&CDaviObjectWithRefProp::Unk0x004da710))().m_proxy);
            m_proxy = found;
        }
    }

    CDaviRCPtr<CDaviRefProxy> m_proxy; // 0x00
};

struct CUnkCameraPlace {
    float m_x;
    float m_y;
    float m_z;
};

class CAppCameraPropertyFollowVehicle {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18(void* p_step);

    void Unk0x004030b0(void* p_step);

    char m_unk0x04[0x0c - 0x04];
    CUnkTargetPtr m_object; // 0x0c
    char m_unk0x10[0x2c - 0x10];
    CUnkTargetPtr m_vehicle; // 0x2c
    char m_unk0x30[0x3c - 0x30];
    CUnkCameraPlace m_place; // 0x3c
    CUnkCameraPlace m_wanted; // 0x48
};

// At this depth the release of what 0x004da710 gives stays a call, as in the original; found by trying.
#pragma inline_depth(3)

// FUNCTION: KNIGHTRIDER 0x004030b0
void CAppCameraPropertyFollowVehicle::Unk0x004030b0(void* p_step)
{
    m_vehicle = dynamic_cast<CVehicle*>(static_cast<CDaviGameObject*>(m_object.Held()));
    Unk0x18(p_step);
    m_place = m_wanted;
}
