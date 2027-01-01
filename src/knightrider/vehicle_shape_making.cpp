// A vehicle gets its graphical vehicle. CDaviGameObjectGraphicalVehicle, its type and CDaviGameState are the game's names
// (from its RTTI), the others are ours.

#include "davi_string.h"

class CDaviGameState;

// LIKELY one type of graphical vehicle, which counts those that it made.
class CDaviGameObjectGraphicalVehicleType {
public:
    char m_unk0x00[0x0c];
    int m_objects; // 0x0c
};

class CDaviGameObjectGraphicalVehicle {
public:
    CDaviGameObjectGraphicalVehicle(void* p_name, CDaviGameObjectGraphicalVehicleType* p_type); // graphical_object_constructor.cpp

    char m_unk0x00[0x174];
    CDaviGameState* m_node; // 0x174
    char m_unk0x178[0x274 - 0x178];
};

class CUnk0x00502af0 {
public:
    CUnk0x00502af0(); // leaf_methods_three.cpp

    char m_unk0x00[0x05];
    bool m_fixed; // 0x05
    char m_unk0x06[0x1c - 0x06];
};

extern CUnk0x00502af0* g_unk0x0065bcc8; // twin_copies.cpp

static inline CUnk0x00502af0* Options()
{
    if (!g_unk0x0065bcc8) {
        g_unk0x0065bcc8 = new CUnk0x00502af0;
    }
    return g_unk0x0065bcc8;
}

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp: the type of that name
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // level_object_adding.cpp
};

struct CUnkNodeOwner;

class CUnk0x004b7660 {
public:
    void Unk0x004b7660(CUnkNodeOwner* p_owner); // list_member_owner.cpp
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

class CDaviGameObject {
public:
    void Unk0x004b9740(void* p_unk, bool p_value); // trigger_factory_methods.cpp
};

class CUnkExtraDataHolder {
public:
    void Unk0x004b7c90(bool p_attached); // leaf_methods_three.cpp
};

struct CUnkShapeContext {
    char m_unk0x00[0x0c];
    CUnkLevelObjects* m_level; // 0x0c
};

class CUnk0x0050f850 {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void SetShape(CDaviGameObjectGraphicalVehicle* p_shape, CUnkShapeContext* p_context); // vtable+0x40
    virtual void V44(); virtual void V48(); virtual void V4c(); virtual void V50(); virtual void V54();
    virtual CDaviGameObjectGraphicalVehicle* MakeShape(int p_settings, CUnkShapeContext* p_context); // vtable+0x58

    void Unk0x0050f850(int p_first, int p_second);

    char m_unk0x04[0x98 - 0x04];
    void* m_node; // 0x98
    char m_unk0x9c[0xd0 - 0x9c];
    CDaviGameObjectGraphicalVehicle* m_shape; // 0xd0
};

// Gives the vehicle its graphical vehicle and adds that to the level. With the option set all get the same type.
// FUNCTION: KNIGHTRIDER 0x0050f850
void CUnk0x0050f850::Unk0x0050f850(int p_first, int p_second)
{
    CUnkShapeContext* context = reinterpret_cast<CUnkShapeContext*>(p_second);
    if (Options()->m_fixed) {
        CDaviGameObjectGraphicalVehicleType* type = static_cast<CDaviGameObjectGraphicalVehicleType*>(
            reinterpret_cast<CUnk0x004b5270*>(context->m_level)->Unk0x004b5270("GraphicVehicle"));
        DaviString name = DaviString::Format("GraphicalVehicle %d", type->m_objects);
        SetShape(new CDaviGameObjectGraphicalVehicle(&name, type), context);
    }
    else {
        SetShape(MakeShape(p_first, context), context);
        reinterpret_cast<CDaviGameObjectSPOSimWait*>(this)->Unk0x004b7820(m_shape->m_node, 1);
    }
    reinterpret_cast<CDaviGameObject*>(this)->Unk0x004b9740(m_node, true);
    reinterpret_cast<CUnkExtraDataHolder*>(this)->Unk0x004b7c90(true);
    context->m_level->Unk0x004b5560(m_shape);
    reinterpret_cast<CUnk0x004b7660*>(m_shape)->Unk0x004b7660(reinterpret_cast<CUnkNodeOwner*>(this));
}
