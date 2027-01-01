// Making the particle systems of a mine from its settings. CGOMineType, CGOMine, CDaviGameObject, CDaviGameObjectType,
// CParticleSystem and CParticleSystemType are the game's names (from its RTTI), the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"
#include "node_pointer.h"

#include <stdio.h>
#include <string.h>

class CDaviObjectRefProp;
class CDaviGameState;
class CFixedProperty;
class CUnkMarked;

template <class T>
class CDaviObjectPtr;

// The release that the linker kept for all of these pointers (0x0043b940, ini_file_system.cpp).
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940

    CFixedProperty* m_object; // 0x00
};

// The copy that the linker kept (0x004b4340, game_state_tree.cpp), with the release above.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340
    ~CDaviRCPtr() { reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(this)->~CDaviRCPtr<CFixedProperty>(); }

    CDaviGameState* m_object; // 0x00
};

class CDaviGameObject;

// What the look-up of the referred object gives.
template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr();

    CDaviRCPtr<CDaviGameState> m_ref; // 0x00
};

// An object that can be referred to. It holds one reference to its own CDaviObjectRefProp (object_ref_prop.cpp).
class CDaviObjectWithRefProp {
public:
    virtual void Unk0x00(int p_count); // vtable+0x00: the deleting destructor

    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp

    CDaviObjectRefProp* m_prop; // 0x04
};

// What stands for the object in the pointers to it.
class CDaviObjectRefProp {
public:
    virtual ~CDaviObjectRefProp();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs;                       // 0x04
    CDaviObjectWithRefProp* m_object; // 0x08
};

// 0x004da710 is declared with another return type in object_ref_prop.cpp. Here the result is released by 0x0043b680,
// the destructor of a CDaviObjectPtr, so the call goes through a pointer to a member with that return type.
typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*CUnkGetRef)();

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

class CUnk0x0052ee70 {
public:
    int Unk0x0052ee70(); // leaf_getters.cpp: the object of the pointer
};

// A counted pointer to an object, as in attachment_adding.cpp (where CUnkAttached is the CDaviObjectRefProp and
// CUnkHolder the object), with what this file needs to fill one. Its end deletes the object when only the object itself
// and this pointer still refer to it.
struct CUnkAttachedPtr {
    CUnkAttachedPtr() : m_object(0) {}
    CUnkAttachedPtr(const CUnkAttachedPtr& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkAttachedPtr()
    {
        if (m_object) {
            CDaviObjectWithRefProp* object = m_object->m_object;
            if (object) {
                if (object->m_prop) {
                    if (object->m_prop->m_refs - 1 == 1) {
                        object->Unk0x00(object->m_prop->m_refs - 1);
                    }
                }
            }
        }
        if (m_object) {
            m_object->Release();
        }
    }

    __forceinline void Set(CDaviObjectWithRefProp* p_object)
    {
        if (!p_object) {
            if (m_object) {
                void (CDaviRC::*release)() = &CDaviRC::Release;
                (reinterpret_cast<CDaviRC*>(m_object)->*release)();
            }
            m_object = 0;
        }
        else {
            CDaviRCPtr<CDaviGameState> found(
                (p_object->*reinterpret_cast<CUnkGetRef>(&CDaviObjectWithRefProp::Unk0x004da710))().m_ref);
            reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(found.m_object));
        }
    }

    CDaviObjectWithRefProp* Get() const { return !m_object ? 0 : m_object->m_object; }
    CDaviObjectWithRefProp* operator->() const { return m_object->m_object; }

    CDaviObjectRefProp* m_object; // 0x00
};

class CUnkAttachmentOwner {
public:
    void Unk0x00423e00(CUnkAttachedPtr p_attached); // attachment_adding.cpp
};

class CLeaf0x00423470 {
public:
    int Unk0x00423470(); // leaf_getters_50.cpp: the node, when there is one
};

struct CUnkNodeOwner;

class CUnk0x004b7660 {
public:
    void Unk0x004b7660(CUnkNodeOwner* p_owner); // list_member_owner.cpp
};

class CUnk0x004a6b10 {
public:
    CUnk0x004a6b10(void* p_object) : m_object(p_object) {}

    void* m_object;
};

class CUnkSetMember {
public:
    void Unk0x004b7630(CUnk0x004a6b10 p_next); // kind_and_state_steps.cpp
};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // level_object_adding.cpp
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

class CUnkStateMaker {
public:
    void* Unk0x004bded0(CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second,
                        int p_third); // state_maker_forward.cpp
};

// The same function with a pointer whose constructor is a call (0x00490050). What is passed is no game state but a node
// (STRONGLY SUPPORTED: that is the constructor of CDaviRCPtr<NiNode>; that it is exactly an NiNode is LIKELY).
// CDaviGameState only stands in for it in the declaration: it is the type that the folded functions of such pointers have
// in our symbols (game_state_tree.cpp).
typedef void* (CUnkStateMaker::*CUnkMakeObject)(CDaviRCPtr<NiNode> p_state, int p_first, int p_second, int p_third);

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CParticleSystem : public CDaviGameObject {};

class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType();
};

// GLOBAL: KNIGHTRIDER 0x00634940
// ??_R0?AVCParticleSystemType@@@8

class CParticleSystemType : public CDaviGameObjectType {};

class CGOMine;

// That 0x004231c0 is a member of this class is LIKELY: its only caller is 0x00423490, the first function in the vtable
// of CGOMineType, which passes its own `this`.
class CGOMineType {
public:
    void Unk0x004231c0(CGOMine* p_mine, CDaviIniFile* p_file, CUnkLevelObjects* p_level, CUnk0x004844c0* p_application);
};

// The section ParticleSystem names a file in the folder Ini for each system, under the keys 0, 1, 2 and so on; the
// first key without one ends the list, and is added to the section with the value None.
// FUNCTION: KNIGHTRIDER 0x004231c0
void CGOMineType::Unk0x004231c0(
    CGOMine* p_mine, CDaviIniFile* p_file, CUnkLevelObjects* p_level, CUnk0x004844c0* p_application)
{
    CUnkAttachedPtr system;
    int number = 0;
    DaviString name;
    CParticleSystemType* type = dynamic_cast<CParticleSystemType*>(static_cast<CDaviGameObjectType*>(
        reinterpret_cast<CUnk0x004b5270*>(p_level)->Unk0x004b5270("ParticleSystem")));
    CDaviSettingCategory* section = reinterpret_cast<CDaviSettingCategory*>(p_file->FindSection("ParticleSystem"));
    if (section) {
        do {
            char key[8];
            sprintf(key, "%d", number);
            name = section->Unk0x004dca10(key, "None")->Unk0x004dd850();
            if (_strcmpi(name.Text(), "None")) {
                DaviString path = p_application->Unk0x004844c0(name, "Ini");
                CDaviIniFile* settings = CDaviIniFileSystem::Default()->Open(path);
                system.Set(reinterpret_cast<CDaviObjectWithRefProp*>(
                    dynamic_cast<CParticleSystem*>(static_cast<CDaviGameObject*>(
                        (reinterpret_cast<CUnkStateMaker*>(type)->*reinterpret_cast<CUnkMakeObject>(
                            &CUnkStateMaker::Unk0x004bded0))(
                            reinterpret_cast<NiNode*>(reinterpret_cast<CLeaf0x00423470*>(p_mine)->Unk0x00423470()),
                            reinterpret_cast<int>(settings), reinterpret_cast<int>(p_level),
                            reinterpret_cast<int>(p_application))))));
                // As in the original: when what was made is no CParticleSystem, Set has cleared the pointer, and this
                // reads through it all the same (0x00423387). The test for that, in Get, only comes further on.
                reinterpret_cast<CUnk0x004b7660*>(system.operator->())
                    ->Unk0x004b7660(reinterpret_cast<CUnkNodeOwner*>(p_mine));
                reinterpret_cast<CUnkSetMember*>(reinterpret_cast<CUnk0x0052ee70*>(&system)->Unk0x0052ee70())
                    ->Unk0x004b7630(p_mine);
                p_level->Unk0x004b5560(system.Get());
                reinterpret_cast<CUnkAttachmentOwner*>(p_mine)->Unk0x00423e00(system);
            }
            number++;
        } while (_strcmpi(name.Text(), "None"));
    }
}
