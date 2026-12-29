// Constructors with the same shape as ones matched elsewhere. CGOSafepointTrigger, CEffectAnimatedCorona and
// CDaviStringPool are the game's names (from their RTTI); parameter types and members are ours.

#include "davi_rc.h"
#include "davi_sorted_array.h"
#include "davi_string.h"

class CDGOTriggerVehicleType;
class CGOSafepointTriggerType;
class CEffectAnimatedCoronaType;

// Matched in object_constructors.cpp.
class CDGOTriggerVehicle {
public:
    CDGOTriggerVehicle(void* p_unk, CDGOTriggerVehicleType* p_type);
    virtual ~CDGOTriggerVehicle();

    char m_unk0x04[4];
    bool m_unk0x08;
    char m_unk0x09[0xdf];
};

class CEffect {
public:
    CEffect(void* p_unk, void* p_type);
    virtual ~CEffect();

    char m_unk0x04[0xd0];
};

// VTABLE: KNIGHTRIDER 0x0060f310
class CGOSafepointTrigger : public CDGOTriggerVehicle {
public:
    CGOSafepointTrigger(void* p_unk, CGOSafepointTriggerType* p_type);
};

// VTABLE: KNIGHTRIDER 0x0061412c
class CEffectAnimatedCorona : public CEffect {
public:
    CEffectAnimatedCorona(void* p_unk, CEffectAnimatedCoronaType* p_type);

    int m_unk0xd4;
    int m_unk0xd8;
};

struct CUnkPooledString;

int CompareUnk0x004e10f0(CUnkPooledString* p_item, const DaviString& p_name);

// VTABLE: KNIGHTRIDER 0x00613c04
class CDaviStringPool : public CDaviRC {
public:
    CDaviStringPool();

    DaviSortedArray<CUnkPooledString*, DaviString> m_strings; // 0x08
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004e10f0
int CompareUnk0x004e10f0(CUnkPooledString* p_item, const DaviString& p_name)
{
    return 0;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00426660
CGOSafepointTrigger::CGOSafepointTrigger(void* p_unk, CGOSafepointTriggerType* p_type)
    : CDGOTriggerVehicle(p_unk, reinterpret_cast<CDGOTriggerVehicleType*>(p_type))
{
    m_unk0x08 = false;
}

// FUNCTION: KNIGHTRIDER 0x004ead20
CEffectAnimatedCorona::CEffectAnimatedCorona(void* p_unk, CEffectAnimatedCoronaType* p_type)
    : CEffect(p_unk, p_type), m_unk0xd4(0), m_unk0xd8(0)
{
}

// FUNCTION: KNIGHTRIDER 0x004e1150
CDaviStringPool::CDaviStringPool() : m_strings(CompareUnk0x004e10f0)
{
}
