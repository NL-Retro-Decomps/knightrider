// Making the vehicles of the cheap traffic. CAICheapTrafficGenerator is the game's name (from its RTTI), the others are
// ours.

#include "davi_rc.h"
#include "cheap_traffic_rows.h"

#include <stdlib.h>

class CUnkObject0x00488e60 : public CDaviRC {
public:
    CUnkObject0x00488e60(bool p_first, bool p_second); // leaf_methods_three.cpp

    char m_unk0x08[0x24 - 0x08];
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object);
};

struct CUnkMakingWorld {
    char m_unk0x00[0x0c];
    CUnkLevelObjects* m_objects; // 0x0c: cheap_traffic_description.cpp has the same as m_types
};

class CUnkStarted {
public:
    void Unk0x00520580(); // leaf_methods_three.cpp: takes the vehicle off the road
};

class CUnk0x00520600 {
public:
    void Unk0x00520600(float p_unk); // trivial_methods.cpp: sets the speed limit
};

// Makes all vehicles of all kinds and lets them wait. Each gets a speed limit (0x2c0) between those of its kind. That it
// is one is STRONGLY SUPPORTED: 0x00520f60 caps the wanted speed with it (0x005212df, 0x005212ee), and 0x0051f3f0 reads
// it with 0x00520610 and gives it to 0x00526e10, which compares it with a speed.
// Does not match yet: the original works out the address of the kind again for the last m_min (0x0051f27b), here it is
// kept from before the call of rand. With the product in a variable of its own that is right, but then the code at
// 0x0051f23b and 0x0051f264 uses other registers and instructions.
// FUNCTION: KNIGHTRIDER 0x0051f1d0
void CAICheapTrafficGenerator::Unk0x0051f1d0(CUnkMakingWorld* p_world)
{
    m_unk0x4c = new CUnkObject0x00488e60(false, false);
    for (int i = 0; i < m_kinds.m_count; i++) {
        for (int n = m_kinds[i].m_count; n > 0; n--) {
            void* vehicle = Unk0x0051f050(&m_kinds[i].m_names, p_world);
            p_world->m_objects->Unk0x004b5560(vehicle);
            reinterpret_cast<CUnkStarted*>(vehicle)->Unk0x00520580();
            reinterpret_cast<CUnk0x00520600*>(vehicle)->Unk0x00520600(
                m_kinds[i].Span() * (rand() % 1000 * 0.001f) + m_kinds[i].m_min);
            CUnkHolderRef holder(PropertyOf(reinterpret_cast<CDaviObjectWithRefProp*>(vehicle)));
            m_waiting.Add(holder.m_user);
        }
    }
    m_unk0x4c = 0;
}
