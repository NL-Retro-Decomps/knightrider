// The object and effect types that more than one source file uses. The class names are the game's (from its
// RTTI); the names of all functions are ours. A class holds only what a matched function needs.

#ifndef OBJECT_TYPES_H
#define OBJECT_TYPES_H

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CAppLegalTextWindow;
class CAppMenuWindowInGame;
class CAppMenuWindowLoadingScreen;
class CDaviGameObjectSPOSimWait;
class CDaviGameObjectTrigger;
class CDaviSettingList;
class CDGOTriggerVehicle;
class CEffectAnimatedCorona;
class CEffectAnimatedLight;
class CEffectAnimatedSound;
class CEffectAnimationController;
class CEffectBolt;
class CEffectDeformerBend;
class CEffectDummy;
class CEffectGlowableTexture;
class CEffectPhysics;
class CEffectParticleSystem;
class CEffectPlanetoid;
class CEffectTrail;
class CGOControllerChopper;
class CGOHull;
class CGOSafepointTrigger;
class CGOSoundTrigger;
class CGOSpecialZoneTrigger;
class CGOTarget;
class CStaticCamera;
class CStaticCameraTarget;

// The member at 0x18 has a constructor of its own, at 0x004dd960. Its class is not known.
class CUnk0x004dd960 {
public:
    CUnk0x004dd960();
    ~CUnk0x004dd960()
    {
        Empty();
    }

    // The steps are LIKELY: with this many, the compiler stops putting the calls in place where the original does.
    void Empty() { DropAll(); }
    void DropAll() { Clear(); }
    void Clear()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
    int m_unk0x0c[3];
};

// What CDaviGameObjectType::Unk0x004ad690 releases. Its destructor is the first virtual function and its count is
// at 0x04; which class it is, is not known.
class CUnkReleased0x004ad690 {
public:
    virtual ~CUnkReleased0x004ad690();

    int m_refs; // 0x04
};

// The virtual functions stand in the order of the table at 0x00612e68. Four slots hold the same empty function
// (0x004b9a60) and two the same `return true` (0x0052a690): the original linker merged equal functions. A slot
// whose function has its address on another function of ours is named after its offset in the table.
// VTABLE: KNIGHTRIDER 0x00612e68
class CDaviGameObjectType {
public:
    CDaviGameObjectType(const DaviString& p_name);

    virtual int Unk0x004ad690(CUnkReleased0x004ad690* p_obj, int p_unk1, int p_unk2, int p_unk3); // 0x00
    virtual void VUnk0x04(void* p_unk);                                                           // 0x04
    virtual void VUnk0x08(void* p_unk);                                                           // 0x08
    virtual void VUnk0x0c(CDaviSettingList* p_settings);                                          // 0x0c
    virtual void VUnk0x10(void* p_unk);                                                           // 0x10
    virtual void* Unk0x004bdec0(void* p_unk);                                                     // 0x14
    virtual ~CDaviGameObjectType();                                                               // 0x18
    virtual bool Unk0x0052a690(int p_unk0, int p_unk1, int p_unk2, int p_unk3);                   // 0x1c
    virtual bool Unk0x0052a680(int p_unk0, int p_unk1, int p_unk2, int p_unk3, int p_unk4);       // 0x20
    virtual bool VUnk0x24(int p_unk0, int p_unk1, int p_unk2, int p_unk3);                        // 0x24
    virtual bool VUnk0x28(int p_unk0, int p_unk1);                                                // 0x28
    virtual bool VUnk0x2c(int p_unk0);                                                            // 0x2c

    int m_unk0x04;            // 0x04
    DaviString m_name;        // 0x08
    int m_unk0x0c;            // 0x0c
    int m_unk0x10;            // 0x10
    bool m_unk0x14;           // 0x14
    bool m_unk0x15;           // 0x15
    CUnk0x004dd960 m_unk0x18; // 0x18
    int m_unk0x30;            // 0x30
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

// A counted pointer to an object of the engine.
struct CUnkCountedPart {
    ~CUnkCountedPart()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object; // 0x00
};

// Its constructor is at 0x0048f090, in small_families.cpp.
class CUnk0x0048f090 {
public:
    CUnk0x0048f090();
    ~CUnk0x0048f090() { Empty(); }

    void Empty() { DropAll(); }
    void DropAll() { Clear(); }
    void Clear()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkCountedPart* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
    int m_unk0x0c[3];
};

// The type of an object that takes part in the physics. Without a name it is called Physics.
// VTABLE: KNIGHTRIDER 0x0061322c
class CDaviGameObjectWithPhysicsType : public CDaviGameObjectType {
public:
    CDaviGameObjectWithPhysicsType();
    CDaviGameObjectWithPhysicsType(const DaviString& p_name);

    CUnk0x0048f090 m_physics; // 0x34
    bool m_unk0x4c;           // 0x4c
};

// VTABLE: KNIGHTRIDER 0x00616038
class CDaviGameObjectSPOSimWaitType : public CDaviGameObjectWithPhysicsType {
public:
    CDaviGameObjectSPOSimWaitType();
    CDaviGameObjectSPOSimWait* Unk0x0052a9d0(void* p_unk);
};

// Declared only as far as needed here. The classes between these and CDaviGameObjectType are left out,
// except where the RTTI name is used below.
// VTABLE: KNIGHTRIDER 0x00612528
class CDaviMenuWindowType : public CDaviGameObjectType {
public:
    CDaviMenuWindowType(const DaviString& p_name);
};

// VTABLE: KNIGHTRIDER 0x00612fb4
class CDaviGameObjectPhantomType : public CDaviGameObjectType {
public:
    CDaviGameObjectPhantomType(const DaviString& p_name);
};

// VTABLE: KNIGHTRIDER 0x006163cc
class CDGOTriggerVehicleType : public CDaviGameObjectPhantomType {
public:
    CDGOTriggerVehicleType(const DaviString& p_name);
    virtual ~CDGOTriggerVehicleType();
    CDGOTriggerVehicle* Unk0x0052e280(void* p_unk); // name guessed
};

// VTABLE: KNIGHTRIDER 0x00616128
class CDaviGameObjectTriggerType : public CDaviGameObjectPhantomType {
public:
    CDaviGameObjectTriggerType(const DaviString& p_name);
    CDaviGameObjectTrigger* Unk0x0052b800(void* p_unk); // name guessed
};

// VTABLE: KNIGHTRIDER 0x00616508
class CDaviGameObjectPlayerTriggerType : public CDaviGameObjectTriggerType {
public:
    CDaviGameObjectPlayerTriggerType(const DaviString& p_name);
};

// VTABLE: KNIGHTRIDER 0x0060ea04
class CAppLegalTextWindowType : public CDaviMenuWindowType {
public:
    CAppLegalTextWindowType();
    CAppLegalTextWindow* Unk0x00419410(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x0060ebf8
class CAppMenuWindowInGameType : public CDaviMenuWindowType {
public:
    CAppMenuWindowInGameType();
    CAppMenuWindowInGame* Unk0x0041afe0(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x0060ecd8
class CAppMenuWindowLoadingScreenType : public CDaviMenuWindowType {
public:
    CAppMenuWindowLoadingScreenType();
    CAppMenuWindowLoadingScreen* Unk0x0041b600(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x006140f8
class CEffectAnimatedCoronaType : public CDaviGameObjectType {
public:
    CEffectAnimatedCoronaType();
    void Unk0x004eaab0(CDaviSettingList* p_settings);
    CEffectAnimatedCorona* Unk0x004eab30(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x00614178
class CEffectAnimatedLightType : public CDaviGameObjectType {
public:
    CEffectAnimatedLightType();
    void Unk0x004eaf70(CDaviSettingList* p_settings);
    CEffectAnimatedLight* Unk0x004eaff0(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x006141fc
class CEffectAnimatedSoundType : public CDaviGameObjectType {
public:
    CEffectAnimatedSoundType();
    CEffectAnimatedSound* Unk0x004eb9a0(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x00614078
class CEffectAnimationControllerType : public CDaviGameObjectType {
public:
    CEffectAnimationControllerType();
    CEffectAnimationController* Unk0x004e9b30(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x00614280
class CEffectBoltType : public CDaviGameObjectType {
public:
    CEffectBoltType();
    CEffectBolt* Unk0x004ebe70(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x00614324
class CEffectDeformerBendType : public CDaviGameObjectType {
public:
    CEffectDeformerBendType();
    CEffectDeformerBend* Unk0x004eef10(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x00614414
class CEffectDummyType : public CDaviGameObjectType {
public:
    CEffectDummyType();
    CEffectDummy* Unk0x004ef9d0(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x006144a4
class CEffectGlowableTextureType : public CDaviGameObjectType {
public:
    CEffectGlowableTextureType();
    void Unk0x004f08d0(CDaviSettingList* p_settings);
    CEffectGlowableTexture* Unk0x004f0950(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x006146d0
class CEffectPhysicsType : public CDaviGameObjectWithPhysicsType {
public:
    CEffectPhysicsType();
    CEffectPhysics* Unk0x004f8c60(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x0061474c
class CEffectPlanetoidType : public CDaviGameObjectType {
public:
    CEffectPlanetoidType();
    void Unk0x004f9020(CDaviSettingList* p_settings);
    CEffectPlanetoid* Unk0x004f90a0(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x00614604
class CEffectParticleSystemType : public CDaviGameObjectType {
public:
    CEffectParticleSystemType();
    CEffectParticleSystem* Unk0x004f2db0(void* p_unk);

    CDaviRCPtr<CDaviRC> m_unk0x34; // 0x34
    CDaviRCPtr<CDaviRC> m_unk0x38; // 0x38
};

// SYNTHETIC: KNIGHTRIDER 0x004f2d40
// CEffectParticleSystemType::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00614868
class CEffectTrailType : public CDaviGameObjectType {
public:
    CEffectTrailType();
    void Unk0x004eee90(CDaviSettingList* p_settings);
    CEffectTrail* Unk0x004f9f10(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x00616350
class CGOControllerType : public CDaviGameObjectType {
public:
    CGOControllerType();
    CGOControllerType(const DaviString& p_name);
};

// VTABLE: KNIGHTRIDER 0x0060f9dc
class CGOControllerChopperType : public CGOControllerType {
public:
    CGOControllerChopperType();
    CGOControllerChopper* Unk0x00435ab0(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x0060fad8
class CGOHullType : public CDaviGameObjectType {
public:
    CGOHullType();
    CGOHull* Unk0x00436480(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x0060f2d8
class CGOSafepointTriggerType : public CDGOTriggerVehicleType {
public:
    CGOSafepointTriggerType();
    CGOSafepointTrigger* Unk0x00426620(void* p_unk);

public:
    virtual ~CGOSafepointTriggerType();
};

// VTABLE: KNIGHTRIDER 0x0060f3c8
class CGOSoundTriggerType : public CDaviGameObjectPlayerTriggerType {
public:
    CGOSoundTriggerType();
    CGOSoundTrigger* Unk0x004268a0(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x0060f454
class CGOSpecialZoneTriggerType : public CDaviGameObjectPlayerTriggerType {
public:
    CGOSpecialZoneTriggerType();
    CGOSpecialZoneTrigger* Unk0x00426c30(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x0060f914
class CGOTargetType : public CDaviGameObjectType {
public:
    CGOTargetType();
    CGOTarget* Unk0x00433370(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x0060f858
class CStaticCameraTargetType : public CDaviGameObjectType {
public:
    CStaticCameraTargetType();
    CStaticCameraTarget* Unk0x00432770(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x0060f7e4
class CStaticCameraType : public CDaviGameObjectType {
public:
    CStaticCameraType();
    CStaticCamera* Unk0x00432480(void* p_unk);
};

#endif
