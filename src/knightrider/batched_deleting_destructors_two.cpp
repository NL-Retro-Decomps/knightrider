// More deleting destructors. The class names are the game's (from its RTTI), except where noted; members are ours.
// The constructors here only make the compiler write the deleting destructors.

#include "ai_goal_cutoff.h"
#include "davi_array.h"

#pragma auto_inline(off)

// A counted object released without the -1.
class CUnkPlainObject {
public:
    virtual ~CUnkPlainObject();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPlainHandle {
    ~CUnkPlainHandle()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkPlainObject* m_object;
};

class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType();

    char m_unk0x04[0x30];
};

// SYNTHETIC: KNIGHTRIDER 0x004f9570
// CEffectRealTimeEnvMapType::`scalar deleting destructor'

class CEffectRealTimeEnvMapType : public CDaviGameObjectType {
public:
    CEffectRealTimeEnvMapType();

    CUnkPlainHandle m_unk0x34;
};

CEffectRealTimeEnvMapType::CEffectRealTimeEnvMapType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00420020
// CDaviGameObjectCinematicDirectorType::`scalar deleting destructor'

class CDaviGameObjectCinematicDirectorType : public CDaviGameObjectType {
public:
    CDaviGameObjectCinematicDirectorType();

    int m_unk0x34;
    CUnkPlainHandle m_unk0x38;
};

CDaviGameObjectCinematicDirectorType::CDaviGameObjectCinematicDirectorType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0052eba0
// CGOCustomTrafficControllerType::`scalar deleting destructor'

class CGOCustomTrafficControllerType : public CDaviGameObjectType {
public:
    CGOCustomTrafficControllerType();
};

CGOCustomTrafficControllerType::CGOCustomTrafficControllerType()
{
}

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

// SYNTHETIC: KNIGHTRIDER 0x004b9cd0
// CDaviGameObjectEntity::`scalar deleting destructor'

class CDaviGameObjectEntity : public CDaviGameObject {
public:
    CDaviGameObjectEntity();

    int m_unk0xc4;
    CDaviRCPtr<CDaviRC> m_unk0xc8;
};

CDaviGameObjectEntity::CDaviGameObjectEntity()
{
}

// What an effect state holds a row of: the pointer of target_settings.cpp.
struct CUnkHullPartPtr {
    ~CUnkHullPartPtr(); // at 0x00490a00

    void* m_object;
};

// SYNTHETIC: KNIGHTRIDER 0x0050e9b0
// CDaviEffectState::`scalar deleting destructor'

class CDaviEffectState : public CDaviObjectVirtual {
public:
    CDaviEffectState();

    int m_unk0x04;
    CUnkPlainHandle m_unk0x08;
    DaviArray<CUnkHullPartPtr> m_unk0x0c;
};

CDaviEffectState::CDaviEffectState()
{
}

// The game's CDaviObjectPtr: the target is let go before the reference is. name of this use guessed
struct CUnkObjectHandle {
    ~CUnkObjectHandle()
    {
        if (m_held.Get()) {
            m_held->LetGo();
        }
    }

    CDaviRCPtr<CUnkHeldCutoff> m_held;
};

// SYNTHETIC: KNIGHTRIDER 0x00513c40
// CVehicleParticleSystemDirector::`scalar deleting destructor'

class CVehicleParticleSystemDirector : public CDaviObjectVirtual {
public:
    CVehicleParticleSystemDirector();

    int m_unk0x04;
    CUnkObjectHandle m_unk0x08;
};

CVehicleParticleSystemDirector::CVehicleParticleSystemDirector()
{
}
