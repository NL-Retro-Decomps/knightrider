// CGOMine: what a mine does in each of its states. CGOMine and the CDavi... classes are named by the game's
// RTTI; names with Unk in them, the members and the functions are ours.

#include "app_game_object_dedicated.h"

struct CUnkMineEvent {
    float m_unk0x00; // 0x00: the time
    float m_unk0x04; // 0x04: the time since the last one
    char m_unk0x08[0x0c - 0x08];
    struct CUnkMineContact* m_unk0x0c; // 0x0c

    float Time() const { return m_unk0x00; }
    float Delta() const { return m_unk0x04; }
};

struct CUnkMineVector {
    float x;
    float y;
    float z;

    CUnkMineVector() {}
    CUnkMineVector(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}
    CUnkMineVector operator-(const CUnkMineVector& p_other) const
    {
        return CUnkMineVector(x - p_other.x, y - p_other.y, z - p_other.z);
    }
    float LengthSq() const { return x * x + y * y + z * z; }
};

// The node of the engine that an object is drawn with.
class CUnkMineNode {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60(float p_time, int p_unk);

    char m_unk0x04[0x84 - 0x04];
    CUnkMineVector m_unk0x84; // 0x84: where it is
};

struct CUnkMineNodeRef {
    CUnkMineNode* Get() const { return m_unk0x00 ? m_unk0x04 : 0; }

    bool m_unk0x00;
    CUnkMineNode* m_unk0x04; // 0x04
};

struct CUnkMineProxy {
    char m_unk0x00[0x8];
    void* m_object; // 0x08
};

template <class T>
class CUnkMinePtr {
public:
    T* Object() const { return static_cast<T*>(m_proxy->m_object); }
    T* Get() const { return !m_proxy ? 0 : Object(); }

    CUnkMineProxy* m_proxy;
};

struct CUnkHeldCount {
    int m_unk0x00;
    int m_refs; // 0x04
};

// The part as far as its own reaction to an event shows it.
class CUnkMinePartView {
public:
    virtual void V00();
    virtual void V04(CUnkMineEvent* p_event);

    char m_unk0x04[0x6c - 4];
    CUnkHeldCount* m_held; // 0x6c
    char m_unk0x70[0xa4 - 0x70];
    bool m_unk0xa4;
    int m_unk0xa8;
    bool m_unk0xac;
    char m_unk0xad[0xc1 - 0xad];
    bool m_unk0xc1;
};

class CUnkMinePart {
public:
    void Unk0x004b7510(CUnkMineEvent* p_event);
    void Unk0x004e7340(bool p_on);
};

class CUnkTreeNode {
public:
    void Unk0x004b7a60(); // leaf_methods_ten.cpp
};

class CUnkOrders {
public:
    void Unk0x004e5a50(); // leaf_methods_three.cpp
};

struct CUnkShownNode {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
};

struct CUnkPinned {
    char m_unk0x00[0x19];
    bool m_keep; // 0x19
};

struct CUnkMinePartState {
    char m_unk0x00[0x98];
    CUnkShownNode* m_node; // 0x98
    char m_unk0x9c[0x104 - 0x9c];
    bool m_on; // 0x104
    char m_unk0x105[0x1f0 - 0x105];
    int m_left; // 0x1f0
    char m_unk0x1f4[0x3dc - 0x1f4];
    CUnkPinned* m_pinned; // 0x3dc
};

class CDaviGameObjectVizInfo {
public:
    virtual ~CDaviGameObjectVizInfo();
};

class CDaviRaceGameObjectVizInfo : public CDaviGameObjectVizInfo {
public:
    char m_unk0x04[0x8 - 0x4];
    int m_unk0x08; // 0x08: how far along the road
};

struct CUnkMineVehicle {
    char m_unk0x00[0x40];
    CDaviGameObjectVizInfo* m_unk0x40; // 0x40
};

struct CUnkMineRoadPart {
    char m_unk0x00[0x34];
    CUnkMinePtr<void>* m_unk0x34; // 0x34
    int m_unk0x38;                // 0x38
};

struct CUnkMineRoad {
    char m_unk0x00[0x8];
    CUnkMineRoadPart** m_unk0x08; // 0x08
    int m_unk0x0c;                // 0x0c
};

struct CUnkMineLevel {
    char m_unk0x00[0x14];
    CUnkMineRoad* m_unk0x14; // 0x14
};

struct CUnkMineContact {
    char m_unk0x00[0x64];
    CUnkMineLevel* m_unk0x64; // 0x64
};

struct CUnkMineTarget {
    char m_unk0x00[0x94];
    CUnkMineNode* Node() const { return m_unk0x94.m_unk0x00 ? m_unk0x94.m_unk0x04 : 0; }

    CUnkMineNodeRef m_unk0x94; // 0x94
};

struct CUnkMineSoundType {
    char m_unk0x00[0x10];
    int m_unk0x10; // 0x10
};

class CUnkFormSound {
public:
    void Unk0x004d3680(int p_unk);
};

struct CUnkMineSounds {
    char m_unk0x00[0x1c];
    CUnkFormSound** m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

class CGOMine {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c(CUnkMineEvent* p_event);
    virtual bool Unk0x40();

    void Unk0x00423d30(int p_state);
    void Unk0x00424280(CUnkMineContact* p_contact);
    void Unk0x004244d0(CUnkMineContact* p_contact);
    void Unk0x00424c90(CUnkMineEvent* p_event);
    void Unk0x00424720(CUnkMineEvent* p_event);
    void Unk0x004247c0(CUnkMineEvent* p_event);
    void Unk0x004248b0(void* p_object, float p_time);
    void Unk0x00424b30(CUnkMineEvent* p_event);
    void Unk0x00424c00(CUnkMineEvent* p_event);
    void Unk0x00424cc0(CUnkMineEvent* p_event);

    char m_unk0x04[0x94 - 0x04];
    CUnkMineNodeRef m_unk0x94; // 0x94
    char m_unk0x9c[0xc4 - 0x9c];
    char m_unk0xc4;                       // 0xc4
    CUnkMinePtr<CUnkMinePart>* m_unk0xc8; // 0xc8
    int m_unk0xcc;                        // 0xcc
    char m_unk0xd0[0xd4 - 0xd0];
    CUnkMineSoundType* m_unk0xd4; // 0xd4
    int m_unk0xd8;                // 0xd8: the state
    char m_unk0xdc[0xe4 - 0xdc];
    int m_unk0xe4; // 0xe4
    int m_unk0xe8; // 0xe8: how far the blast reaches
    float m_unk0xec; // 0xec
    int m_unk0xf0;   // 0xf0: how far along the road
    float m_unk0xf4; // 0xf4: how long it burns
    float m_unk0xf8; // 0xf8: how long it has burnt
    char m_unk0xfc[0x100 - 0xfc];
    bool m_unk0x100; // 0x100
    char m_unk0x101[0x11c - 0x101];
    CUnkMineVehicle** m_unk0x11c; // 0x11c
    int m_unk0x120;               // 0x120
    char m_unk0x124[0x128 - 0x124];
    CUnkMineTarget** m_unk0x128; // 0x128
    int m_unk0x12c;              // 0x12c
};

#pragma auto_inline(off)
// GLOBAL: KNIGHTRIDER 0x00633540
// ??_R0?AVCDaviRaceGameObjectVizInfo@@@8

// GLOBAL: KNIGHTRIDER 0x00633518
// ??_R0?AVCDaviGameObjectVizInfo@@@8

// FUNCTION: KNIGHTRIDER 0x00424c90
void CGOMine::Unk0x00424c90(CUnkMineEvent* p_event)
{
    m_unk0xc4 = 0;
    Unk0x00424280(p_event->m_unk0x0c);
    Unk0x004244d0(p_event->m_unk0x0c);
}

// Does not match yet: the compiler picks other registers (an effective match).
// FUNCTION: KNIGHTRIDER 0x00424720
void CGOMine::Unk0x00424720(CUnkMineEvent* p_event)
{
    CUnkMineRoad* road = p_event->m_unk0x0c->m_unk0x64->m_unk0x14;
    int count = m_unk0x120;
    if (count) {
        int low = m_unk0xf0 - m_unk0xe4;
        if (low < 0) {
            low = 0;
        }
        int high = m_unk0xe4 + m_unk0xf0;
        if (high > road->m_unk0x0c) {
            high = road->m_unk0x0c - 1;
        }
        for (int i = 0; i < count; i++) {
            CDaviRaceGameObjectVizInfo* info = dynamic_cast<CDaviRaceGameObjectVizInfo*>(m_unk0x11c[i]->m_unk0x40);
            if (info && info->m_unk0x08 >= low && info->m_unk0x08 <= high) {
                Unk0x00423d30(1);
                return;
            }
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x004247c0
void CGOMine::Unk0x004247c0(CUnkMineEvent* p_event)
{
    int count = m_unk0x12c;
    if (count) {
        for (int i = 0; i < count; i++) {
            CUnkMineVector target = m_unk0x128[i]->Node()->m_unk0x84;
            CUnkMineVector here = m_unk0x94.Get()->m_unk0x84;
            float z = target.z - here.z;
            float y = target.y - here.y;
            float x = target.x - here.x;
            if (x * x + y * y + z * z < m_unk0xec) {
                Unk0x00423d30(2);
                return;
            }
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x00424b30
void CGOMine::Unk0x00424b30(CUnkMineEvent* p_event)
{
    CUnkMineRoad* road = p_event->m_unk0x0c->m_unk0x64->m_unk0x14;
    for (int i = -m_unk0xe8; i <= m_unk0xe8; i++) {
        int index = m_unk0xf0 + i;
        if (index >= 0 && index < road->m_unk0x0c) {
            CUnkMineRoadPart* part = road->m_unk0x08[index];
            int count = part->m_unk0x38;
            for (int j = 0; j < count; j++) {
                Unk0x004248b0(part->m_unk0x34[j].Get(), p_event->Delta());
            }
        }
    }
    if (m_unk0xd4 && m_unk0xd4->m_unk0x10 != -1) {
        reinterpret_cast<CUnkMineSounds*>(g_unk0x0065b5f4)->m_sounds[m_unk0xd4->m_unk0x10]->Unk0x004d3680(0);
    }
    Unk0x00423d30(3);
}

// FUNCTION: KNIGHTRIDER 0x00424c00
void CGOMine::Unk0x00424c00(CUnkMineEvent* p_event)
{
    int i;
    for (i = 0; i < m_unk0xcc; i++) {
        m_unk0xc8[i].Object()->Unk0x004b7510(p_event);
    }
    m_unk0xf8 += p_event->m_unk0x04;
    if (m_unk0xf8 > m_unk0xf4) {
        Unk0x00423d30(4);
        for (i = 0; i < m_unk0xcc; i++) {
            m_unk0xc8[i].Object()->Unk0x004e7340(0);
        }
    }
}

#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00424cc0
void CGOMine::Unk0x00424cc0(CUnkMineEvent* p_event)
{
    if (m_unk0xc4 == 1) {
        Unk0x3c(p_event);
    }
    switch (m_unk0xd8) {
    case 0:
        Unk0x00424720(p_event);
        break;
    case 1:
        Unk0x004247c0(p_event);
        break;
    case 2:
        Unk0x00424b30(p_event);
        break;
    case 3:
        Unk0x00424c00(p_event);
        break;
    }
    // declared for another class so far; both inherit it
    reinterpret_cast<CAppGameObjectDedicated*>(this)->Unk0x004b7b40(Unk0x40());
    if (Unk0x40()) {
        CUnkMineNode* node = m_unk0x94.Get();
        node->Unk0x60(p_event->Time() - static_cast<int>(p_event->Time()), 1);
    }
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00423d30
void CGOMine::Unk0x00423d30(int p_state)
{
    m_unk0xd8 = p_state;
    m_unk0x100 = p_state && p_state != 4 && p_state != 3;
}

// STUB: KNIGHTRIDER 0x00424280
void CGOMine::Unk0x00424280(CUnkMineContact* p_contact)
{
}

// STUB: KNIGHTRIDER 0x004244d0
void CGOMine::Unk0x004244d0(CUnkMineContact* p_contact)
{
}

// STUB: KNIGHTRIDER 0x004248b0
void CGOMine::Unk0x004248b0(void* p_object, float p_time)
{
}

// FUNCTION: KNIGHTRIDER 0x004b7510
void CUnkMinePart::Unk0x004b7510(CUnkMineEvent* p_event)
{
    CUnkMinePartView* part = reinterpret_cast<CUnkMinePartView*>(this);
    int* values = *reinterpret_cast<int**>(reinterpret_cast<char*>(p_event) + 0x0c);
    if (part->m_unk0xac && !part->m_unk0xc1 && part->m_unk0xa8 != values[0x4c / 4]) {
        part->m_held->m_refs++;
        part->m_unk0xa8 = (*reinterpret_cast<int**>(reinterpret_cast<char*>(p_event) + 0x0c))[0x4c / 4];
        part->V04(p_event);
        part->m_unk0xa4 = false;
    }
}

// FUNCTION: KNIGHTRIDER 0x004e7340
void CUnkMinePart::Unk0x004e7340(bool p_on)
{
    CUnkMinePartState* part = reinterpret_cast<CUnkMinePartState*>(this);
    if (part->m_on != p_on) {
        if (!p_on) {
            reinterpret_cast<CUnkOrders*>(this)->Unk0x004e5a50();
        }
        else if (part->m_left >= 0 && --part->m_left == 0) {
            reinterpret_cast<CUnkTreeNode*>(this)->Unk0x004b7a60();
            p_on = false;
            reinterpret_cast<CUnkOrders*>(this)->Unk0x004e5a50();
        }
    }
    part->m_on = p_on;
    bool shown = p_on;
    if (part->m_pinned && part->m_pinned->m_keep) {
        shown = true;
    }
    reinterpret_cast<CAppGameObjectDedicated*>(this)->Unk0x004b7b40(shown);
    CUnkShownNode* node = part->m_node;
    if (node) {
        if (!p_on) {
            node->m_flags |= 1;
        }
        else {
            node->m_flags &= ~1;
        }
    }
}
#pragma auto_inline(on)
