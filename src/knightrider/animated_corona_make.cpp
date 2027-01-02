// Making an animated corona from the settings file. The class names of the effect are the game's (from its RTTI);
// members and the other names are ours.

#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "ini_file.h"

// The state the effect is made in, counted.
class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

void Unk0x004e9570(void* p_state, CDaviIniFile* p_file); // sound_settings.cpp

class CAppGameObjectDedicated {
public:
    void Unk0x004b7b40(bool p_value); // small_defaults.cpp
};

class CDaviGameObjectFloatAnimationProperty : public CDaviRC {
public:
    CDaviGameObjectFloatAnimationProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    char m_unk0x08[0x1c - 0x08];
};

class CUnkReadThenDone {
public:
    void Unk0x004b8340(IniSection* p_section, void* p_unk); // tiny_calls2.cpp
};

class CDaviGameObject;
class CDaviObjectRefProp;
class CFixedProperty;

template <class T>
class CDaviObjectPtr;

// What the look-up of the referred object gives.
template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr();

    CFixedProperty* m_object; // 0x00
};

class CFixedProperty : public CDaviRC {};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr(CFixedProperty* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr();

    CFixedProperty* m_object; // 0x00
};

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*CUnkGetRef)();

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

struct CUnkTargetObject {
    char m_unk0x00[0xc4];
    CDaviGameState* m_node; // 0xc4
};

class CUnkStateMaker {
public:
    void* Unk0x004bded0(CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second, int p_third);
};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp
};

class CUnkCoronaEffect {
public:
    void Unk0x004eae50(); // effect_updates.cpp
};

class CUnkTreePart {
public:
    void Unk0x004b7d50(CUnkTreePart* p_part); // part_tree.cpp
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // object_node_setting.cpp
};

class CUnkAnimatedCorona {
public:
    virtual void V00();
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
    virtual void Read(CDaviGameState* p_state, CDaviIniFile* p_file); // 0x40
    virtual bool IsOn();                                              // 0x44

    char m_unk0x04[0xcc - 0x04];
    int m_unk0xcc;
    char m_unk0xd0[0xd4 - 0xd0];
    CDaviRCPtr<CDaviGameObjectFloatAnimationProperty> m_enable; // 0xd4
    CFixedProperty* m_target;               // 0xd8
};

class CEffectAnimatedCoronaType {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual CUnkAnimatedCorona* Create(const DaviString& p_name); // 0x14

    CUnkAnimatedCorona* Unk0x004eab60(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, void* p_level, int p_unk);

    char m_unk0x04[0x0c - 0x04];
    int m_number; // 0x0c

    int Number() const { return m_number; }
};

// FUNCTION: KNIGHTRIDER 0x004eab60
CUnkAnimatedCorona* CEffectAnimatedCoronaType::Unk0x004eab60(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, void* p_level, int p_unk)
{
    Unk0x004e9570(p_state.Get(), p_file);
    CUnkAnimatedCorona* corona = Create(DaviString::Format("EffectAnimatedCorona%d", Number()));
    corona->Read(p_state.Get(), p_file);
    IniSection* section = p_file->FindSection("CoronaEnableAnimation");
    if (section) {
        corona->m_enable = new CDaviGameObjectFloatAnimationProperty;
        reinterpret_cast<CUnkReadThenDone*>(corona->m_enable.Get())->Unk0x004b8340(section, p_state.Get());
    }
    CUnkStateMaker* maker =
        static_cast<CUnkStateMaker*>(reinterpret_cast<CUnk0x004b5270*>(p_level)->Unk0x004b5270("Corona"));
    if (maker) {
        CUnkTargetObject* object = static_cast<CUnkTargetObject*>(maker->Unk0x004bded0(
            p_state, reinterpret_cast<int>(p_file), reinterpret_cast<int>(p_level), p_unk));
        if (object) {
            {
                CUnk0x004c5b50* target = reinterpret_cast<CUnk0x004c5b50*>(&corona->m_target);
                CDaviRCPtr<CFixedProperty> found(
                    (reinterpret_cast<CDaviObjectWithRefProp*>(object)->*reinterpret_cast<CUnkGetRef>(
                         &CDaviObjectWithRefProp::Unk0x004da710))()
                        .m_object);
                target->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(found.m_object));
            }
            reinterpret_cast<CDaviGameObjectSPOSimWait*>(corona)->Unk0x004b7820(object->m_node, corona->m_unk0xcc);
            reinterpret_cast<CUnkTreePart*>(corona)->Unk0x004b7d50(reinterpret_cast<CUnkTreePart*>(object));
            reinterpret_cast<CUnkCoronaEffect*>(corona)->Unk0x004eae50();
        }
    }
    reinterpret_cast<CAppGameObjectDedicated*>(corona)->Unk0x004b7b40(corona->IsOn());
    return corona;
}
