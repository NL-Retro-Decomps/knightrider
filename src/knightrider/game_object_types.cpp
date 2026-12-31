// The constructors of the types of some game objects. The class names are the game's (from its RTTI), the
// names of the parameters and members are ours. The first constructor is small enough for the compiler to
// put it in place in the others, as the original does.

#include "davi_menu_node.h"
#include "shared_bases.h"

// The constructor is in leaf_methods_three.cpp.
class CUnkObject0x00488e60 : public CDaviRC {
public:
    CUnkObject0x00488e60(bool p_first, bool p_second);

    char m_unk0x08[0x24 - 0x08];
};

// FUNCTION: KNIGHTRIDER 0x004bdda0
CDaviGameObjectType::CDaviGameObjectType(const DaviString& p_name)
    : m_unk0x04(0), m_name(p_name), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(false), m_unk0x15(false), m_unk0x30(0)
{
}

// SYNTHETIC: KNIGHTRIDER 0x004bdde0
// CDaviGameObjectType::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004bde50
CDaviGameObjectType::~CDaviGameObjectType()
{
}

// VTABLE: KNIGHTRIDER 0x0061310c
class CDaviGameObjectPlaceHolderType : public CDaviGameObjectType {
public:
    CDaviGameObjectPlaceHolderType();

    CDaviRCPtr<CUnkObject0x00488e60> m_unk0x34; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x004bc6a0
CDaviGameObjectPlaceHolderType::CDaviGameObjectPlaceHolderType()
    : CDaviGameObjectType("Replace"), m_unk0x34(new CUnkObject0x00488e60(false, false))
{
}

// SYNTHETIC: KNIGHTRIDER 0x004bc720
// CDaviGameObjectPlaceHolderType::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004b9a20
CDaviGameObjectEntityType::CDaviGameObjectEntityType(const DaviString& p_name) : CDaviGameObjectType(p_name)
{
}

// VTABLE: KNIGHTRIDER 0x00613068
class CDaviGameObjectEntity : public CDaviGameObject {
public:
    CDaviGameObjectEntity(void* p_unk, CDaviGameObjectEntityType* p_type)
        : CDaviGameObject(p_unk, p_type), m_unk0xc4(0), m_unk0xc8(0)
    {
    }

private:
    char m_unk0x04[0xc4 - 0x04];
    void* m_unk0xc4; // 0xc4
    void* m_unk0xc8; // 0xc8
};

// FUNCTION: KNIGHTRIDER 0x004b9a70
CDaviGameObjectEntity* CDaviGameObjectEntityType::Unk0x004b9a70(void* p_unk)
{
    return new CDaviGameObjectEntity(p_unk, this);
}

// FUNCTION: KNIGHTRIDER 0x004bad90
CDaviGameObjectPhantomType::CDaviGameObjectPhantomType(const DaviString& p_name) : CDaviGameObjectType(p_name)
{
}

// The linker kept this copy for all the types without a destructor of their own.
// SYNTHETIC: KNIGHTRIDER 0x004badd0
// CDaviGameObjectPhantomType::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00612f80
class CDaviGameObjectDummyType : public CDaviGameObjectType {
public:
    CDaviGameObjectDummyType(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x004b9960
CDaviGameObjectDummyType::CDaviGameObjectDummyType(const DaviString& p_name) : CDaviGameObjectType(p_name)
{
}

// VTABLE: KNIGHTRIDER 0x00612f4c
class CDaviGameObjectCoronaType : public CDaviGameObjectType {
public:
    CDaviGameObjectCoronaType();
};

// FUNCTION: KNIGHTRIDER 0x004b8e50
CDaviGameObjectCoronaType::CDaviGameObjectCoronaType() : CDaviGameObjectType("Corona")
{
}

// VTABLE: KNIGHTRIDER 0x006131f8
class CDaviGameObjectSunType : public CDaviGameObjectType {
public:
    CDaviGameObjectSunType();
};

// FUNCTION: KNIGHTRIDER 0x004bdc80
CDaviGameObjectSunType::CDaviGameObjectSunType() : CDaviGameObjectType("Sun")
{
}

// VTABLE: KNIGHTRIDER 0x006132a4
class CDaviGameObjectWithVehiclePhysicsWheelType : public CDaviGameObjectType {
public:
    CDaviGameObjectWithVehiclePhysicsWheelType();
};

// FUNCTION: KNIGHTRIDER 0x004be5a0
CDaviGameObjectWithVehiclePhysicsWheelType::CDaviGameObjectWithVehiclePhysicsWheelType() : CDaviGameObjectType("VEHICLEwheel")
{
}

struct CUnkEntryCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkSkyUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkEntryCount* m_uses; // 0x04
};

class CUnkSky : public CDaviRC {
public:
    CUnkSkyUsed* m_used; // 0x08
};

// A reference to a user of an object, which deletes that object when only it and one other still use it.
struct CUnkSkyRef {
    CUnkSkyRef(CUnkSky* p_sky) : m_sky(p_sky) {}
    ~CUnkSkyRef()
    {
        CUnkSky* sky = m_sky.Get();
        if (sky) {
            CUnkSkyUsed* used = sky->m_used;
            if (used && used->m_uses && used->m_uses->m_count - 1 == 1) {
                used->Unk0x00(1);
            }
        }
    }

    CDaviRCPtr<CUnkSky> m_sky;
};

class CDaviGameObjectSkyBoxType : public CDaviGameObjectType {
public:
    CDaviGameObjectSkyBoxType(const DaviString& p_unk);

    virtual void VUnk0x08(void* p_unk); // game_object_sky_box_type.cpp

private:
    int m_unk0x34;
    int m_unk0x38;
    DaviString m_unk0x3c; // LIKELY the name of the sky's model; the argument
    CDaviRCPtr<CDaviRC> m_unk0x40;
    CUnkSkyRef m_unk0x44;
    int m_unk0x48;
};

// SYNTHETIC: KNIGHTRIDER 0x004bd010
// CDaviGameObjectSkyBoxType::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004bcf90
CDaviGameObjectSkyBoxType::CDaviGameObjectSkyBoxType(const DaviString& p_unk)
    : CDaviGameObjectType("SkyBox"), m_unk0x34(0), m_unk0x38(0), m_unk0x3c(p_unk), m_unk0x40(0), m_unk0x44(0),
      m_unk0x48(0)
{
}

// FUNCTION: KNIGHTRIDER 0x004bdf90
CDaviGameObjectWithPhysicsType::CDaviGameObjectWithPhysicsType(const DaviString& p_name)
    : CDaviGameObjectType(p_name), m_unk0x4c(true)
{
}

// SYNTHETIC: KNIGHTRIDER 0x004bdfe0
// CDaviGameObjectWithPhysicsType::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004be080
CDaviGameObjectWithPhysicsType::CDaviGameObjectWithPhysicsType()
    : CDaviGameObjectType("Physics"), m_unk0x4c(true)
{
}
