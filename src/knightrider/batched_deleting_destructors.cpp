// Deleting destructors of small classes. The class names are the game's (from its RTTI); members are ours. The
// constructors here only make the compiler write the deleting destructors.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

// A counted object released without the -1.
class CUnkPlainCountedObject {
public:
    virtual ~CUnkPlainCountedObject();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPlainCountedHandle {
    ~CUnkPlainCountedHandle()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkPlainCountedObject* m_object;
};

class CUnkOwnedByNode {
public:
    virtual ~CUnkOwnedByNode();
};

// SYNTHETIC: KNIGHTRIDER 0x004a2620
// CDaviMenuControlTreeNode::`scalar deleting destructor'

class CDaviMenuControlTreeNode : public CDaviObjectVirtual {
public:
    CDaviMenuControlTreeNode();
    virtual ~CDaviMenuControlTreeNode()
    {
        if (m_unk0x08) {
            delete m_unk0x08;
        }
    }

    CUnkPlainCountedHandle m_unk0x04;
    CUnkOwnedByNode* m_unk0x08;
    int m_unk0x0c;
    DaviString m_unk0x10;
};

CDaviMenuControlTreeNode::CDaviMenuControlTreeNode()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004b6bb0
// CDaviGameLevelVizMgr::`scalar deleting destructor'

class CDaviGameLevelVizMgr : public CDaviRC {
public:
    CDaviGameLevelVizMgr();
    virtual ~CDaviGameLevelVizMgr() {}

    DaviString m_unk0x08;
};

CDaviGameLevelVizMgr::CDaviGameLevelVizMgr()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004b87b0
// CDaviGameObjectAnimationPropertyFloatData::`scalar deleting destructor'

class CDaviGameObjectAnimationPropertyFloatData : public CDaviObjectVirtual {
public:
    CDaviGameObjectAnimationPropertyFloatData();

    int m_unk0x04;
    DaviString m_unk0x08;
    char m_unk0x0c[0x20 - 0xc];
    DaviArray<float> m_unk0x20;
};

CDaviGameObjectAnimationPropertyFloatData::CDaviGameObjectAnimationPropertyFloatData()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004bfa50
// CDaviMemoryCardPC::CSaveGamePC::`scalar deleting destructor'

class CDaviMemoryCardPC {
public:
    // VTABLE: KNIGHTRIDER 0x0061335c
    class CSaveGamePC {
    public:
        CSaveGamePC();
        virtual ~CSaveGamePC() {}

        int m_unk0x04;
        DaviArray<char> m_unk0x08;
    };
};

CDaviMemoryCardPC::CSaveGamePC::CSaveGamePC()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004c25a0
// CPhysicsDataElement::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006133f4
class CPhysicsDataElement {
public:
    CPhysicsDataElement();
    virtual ~CPhysicsDataElement() {}

    int m_unk0x04;
    DaviString m_unk0x08;
    DaviString m_unk0x0c;
};

CPhysicsDataElement::CPhysicsDataElement()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0049dc70
// CDaviMenuEvent::`scalar deleting destructor'

#pragma pointers_to_members(full_generality, multiple_inheritance)
class CUnkButtonForm;
typedef void (CUnkButtonForm::*ButtonHandler)();

class CDaviMenuEvent : public CDaviRC {
public:
    CDaviMenuEvent();
    virtual ~CDaviMenuEvent()
    {
        m_form = 0;
        m_handler = 0;
    }

    ButtonHandler m_handler; // 0x08
    CUnkButtonForm* m_form;  // 0x10
};

CDaviMenuEvent::CDaviMenuEvent()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004a8f80
// CDaviMenuPropertyNodeRef::`scalar deleting destructor'

class CDaviMenuPropertyNodeRef : public CDaviObjectVirtual {
public:
    CDaviMenuPropertyNodeRef();

    char m_unk0x04[0x14 - 4];
    CUnkPlainCountedHandle m_unk0x14;
};

CDaviMenuPropertyNodeRef::CDaviMenuPropertyNodeRef()
{
}

// Its destructor is not written yet.
class CUnkMaterialBase {
public:
    CUnkMaterialBase() {}
    CUnkMaterialBase(float p_friction, float p_elasticity);
    virtual ~CUnkMaterialBase();

    char m_unk0x04[0x18];
};

// SYNTHETIC: KNIGHTRIDER 0x004b5a40
// CPhysicalMaterial::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00612d30
class CPhysicalMaterial : public CUnkMaterialBase {
public:
    CPhysicalMaterial();
    CPhysicalMaterial(const DaviString& p_name, float p_friction, float p_elasticity)
        : CUnkMaterialBase(p_friction, p_elasticity), m_unk0x1c(p_name)
    {
    }
    virtual ~CPhysicalMaterial() {}

    DaviString m_unk0x1c;
};

CPhysicalMaterial::CPhysicalMaterial()
{
}

// STUB: KNIGHTRIDER 0x00466640
CUnkMaterialBase::~CUnkMaterialBase()
{
}

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004665e0
CUnkMaterialBase::CUnkMaterialBase(float p_friction, float p_elasticity)
{
}
#pragma auto_inline(on)

class CDaviIniFile;

// The table is annotated in game_level_materials_reading.cpp.
class CDaviGameLevelMaterialHandler : public CDaviRC {
public:
    virtual CPhysicalMaterial* MakeMaterial(
        CDaviIniFile* p_file, const DaviString& p_name, float p_friction, float p_elasticity); // vtable+0x04
};

// The physics of a level, as far as it holds the materials. That the two numbers are the friction and the elasticity
// is STRONGLY SUPPORTED: material_reader.cpp reads them under those names and hands them to MakeMaterial.
class CUnkMaterialShelf {
public:
    CPhysicalMaterial* Unk0x004d1010(const DaviString& p_name, float p_friction, float p_elasticity);
    void Unk0x004d1070(CPhysicalMaterial* p_material);
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004d1070
void CUnkMaterialShelf::Unk0x004d1070(CPhysicalMaterial* p_material)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004b59f0
CPhysicalMaterial* CDaviGameLevelMaterialHandler::MakeMaterial(
    CDaviIniFile* p_file, const DaviString& p_name, float p_friction, float p_elasticity)
{
    return new CPhysicalMaterial(p_name, p_friction, p_elasticity);
}

// FUNCTION: KNIGHTRIDER 0x004d1010
CPhysicalMaterial* CUnkMaterialShelf::Unk0x004d1010(const DaviString& p_name, float p_friction, float p_elasticity)
{
    CPhysicalMaterial* material = new CPhysicalMaterial(p_name, p_friction, p_elasticity);
    Unk0x004d1070(material);
    return material;
}

