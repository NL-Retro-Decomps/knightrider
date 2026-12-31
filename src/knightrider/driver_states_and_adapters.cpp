// What a driver decides about its state, the adapter of a vehicle's coronas and a few factories of a vehicle's
// parts. CHumanVehicleDriver, CVehicleCoronaAdapter, CGeneralVehicle and CGOPhysicalVehicle are the game's names
// (from its RTTI); the
// other names and all members are ours.

#include <math.h>

#include "davi_rc.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CUnkControls {
public:
    void Unk0x0050b850();
};

class CUnk0x0050b8f0 {
public:
    void Unk0x0050b8f0(int p_unk);
};

class CUnk0x0050b950 {
public:
    void Unk0x0050b950(int p_unk);
};

class CUnk0x0050b9d0 {
public:
    void Unk0x0050b9d0(int p_unk);
};

struct CUnkDrivenSpeed {
    char m_unk0x00[0x240];
    float m_speed; // 0x240
};

class CUnkBrake {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual bool Unk0x30();
};

struct CUnkDriverControls {
    int m_unk0x00[2];
    CUnkDrivenSpeed* m_body; // 0x08
    CUnkBrake* m_brake;      // 0x0c
};

class CHumanVehicleDriver {
public:
    void Unk0x005083e0(int p_unk);

    char m_unk0x00[0xdc];
    CUnkDriverControls* m_controls; // 0xdc

private:
    void Unk0x0050e070(int p_unk, float p_value);
};

// FUNCTION: KNIGHTRIDER 0x0050e070
void CHumanVehicleDriver::Unk0x0050e070(int p_unk, float p_value)
{
    if (!m_controls) {
        return;
    }
    reinterpret_cast<CUnkControls*>(m_controls)->Unk0x0050b850();
    reinterpret_cast<CUnk0x0050b8f0*>(m_controls)->Unk0x0050b8f0(*reinterpret_cast<int*>(&p_value));
    if (static_cast<float>(fabs(m_controls->m_body->m_speed)) > 0.1f) {
        reinterpret_cast<CUnk0x0050b9d0*>(m_controls)->Unk0x0050b9d0(1);
        return;
    }
    if (m_controls->m_brake && m_controls->m_brake->Unk0x30()) {
        return;
    }
    reinterpret_cast<CUnk0x0050b950*>(m_controls)->Unk0x0050b950(0x3f800000);
}

struct CUnkRideKind {
    char m_unk0x00[0xa8];
    int m_kind; // 0xa8
};

class CUnkRideUser {
public:
    int Unk0x0050d590(int p_unused) const;
};

class CUnk0x0050d500 {
public:
    bool Unk0x0050d500(void* p_unused);
};

class CUnk0x0050df10 {
public:
    bool Unk0x0050d550(int p_unused); // leaf_methods_vehicles.cpp
};

class CUnkRider {
public:
    int Unk0x0050d520(void* p_unk);
    int Unk0x0050deb0(void* p_unk);

    char m_unk0x00[0x34];
    CUnkRideKind* m_state; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x0050d520
int CUnkRider::Unk0x0050d520(void* p_unk)
{
    if (m_state->m_kind == 2 && !reinterpret_cast<CUnk0x0050d500*>(this)->Unk0x0050d500(p_unk)) {
        return 1;
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x0050deb0
int CUnkRider::Unk0x0050deb0(void* p_unk)
{
    if (static_cast<char>(reinterpret_cast<CUnkRideUser*>(this)->Unk0x0050d590(reinterpret_cast<int>(p_unk)))) {
        return 0;
    }
    if (static_cast<char>(Unk0x0050d520(p_unk))) {
        return 3;
    }
    if (reinterpret_cast<CUnk0x0050d500*>(this)->Unk0x0050d500(p_unk)) {
        return 2;
    }
    return reinterpret_cast<CUnk0x0050df10*>(this)->Unk0x0050d550(reinterpret_cast<int>(p_unk)) ? 4 : 1;
}

extern int g_unk0x0065bc58;
extern int g_unk0x0065bc5c;

class CVehicleCoronaAdapter : public CDaviRC {
public:
    CVehicleCoronaAdapter(const DaviString& p_name);
    virtual ~CVehicleCoronaAdapter();

    void Unk0x0050c230();
    void Unk0x0050c260();

    DaviString m_name; // 0x08
    bool m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    struct CUnkCoronaCar* m_car; // 0x1c
};

class CUnk0x005ff1e0 {
public:
    void Unk0x005ff1e0(int p_unk);
};

struct CUnkCoronaLights {
    char m_unk0x00[0x16c];
    bool m_lit; // 0x16c
};

struct CUnkCoronaBody {
    char m_unk0x00[0xc4];
    CUnk0x005ff1e0* m_lights; // 0xc4
};

struct CUnkCoronaCar {
    int m_unk0x00[2];
    CUnkCoronaBody* m_body; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x0050c210
CVehicleCoronaAdapter* Unk0x0050c210(const DaviString& p_name)
{
    return new CVehicleCoronaAdapter(p_name);
}

// FUNCTION: KNIGHTRIDER 0x0050c230
void CVehicleCoronaAdapter::Unk0x0050c230()
{
    m_car->m_body->m_lights->Unk0x005ff1e0(2);
    reinterpret_cast<CUnkCoronaLights*>(m_car->m_body->m_lights)->m_lit = true;
}

// FUNCTION: KNIGHTRIDER 0x0050c260
void CVehicleCoronaAdapter::Unk0x0050c260()
{
    reinterpret_cast<CUnkCoronaLights*>(m_car->m_body->m_lights)->m_lit = false;
    m_car->m_body->m_lights->Unk0x005ff1e0(0);
}

struct CUnkCountedType {
    const char* m_name;
    const CUnkCountedType* m_base; // 0x04
};

// A node of the engine that is asked for its type.
class CUnkCountedNode {
public:
    virtual void V00();
    virtual const CUnkCountedType* GetType() const;

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkCountedType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
};

struct CUnkCountedGroup {
    char m_unk0x00[0xe4];
    CUnkCountedNode** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_count; // 0xec
};

inline CUnkCountedNode* AsCounted(const void* p_type, CUnkCountedNode* p_node)
{
    return p_node ? (p_node->IsKindOf(p_type) ? p_node : 0) : 0;
}

struct CUnkLinkOwner;
int Unk0x005118d0(CUnkLinkOwner* p_owner); // tiny_methods3.cpp

struct CUnkTextureNode {
    void Unk0x00578d40(); // texture_change_check.cpp
};

class CUnkRtti;
extern CUnkRtti g_unk0x0065ce40; // scene_collect.cpp: the type of a light
extern int g_unk0x0065cdb0;      // name_links.cpp: the type of a group

void Unk0x005117f0(int p_unk, int* p_first, int* p_second);

// Counts the nodes of one type below a group and what is linked to them.
// Does not match yet: the original tests the first cast once more.
// FUNCTION: KNIGHTRIDER 0x005117f0
void Unk0x005117f0(int p_unk, int* p_first, int* p_second)
{
    CUnkCountedGroup* group = reinterpret_cast<CUnkCountedGroup*>(p_unk);
    for (unsigned int i = 0; i < group->m_count; i++) {
        CUnkCountedNode* child = group->m_children[i];
        if (child) {
            CUnkCountedNode* found = AsCounted(&g_unk0x0065ce40, child);
            if (found) {
                ++*p_first;
                *p_second += Unk0x005118d0(reinterpret_cast<CUnkLinkOwner*>(found));
                reinterpret_cast<CUnkTextureNode*>(found)->Unk0x00578d40();
            }
            CUnkCountedNode* below = AsCounted(&g_unk0x0065cdb0, child);
            if (below) {
                Unk0x005117f0(reinterpret_cast<int>(below), p_first, p_second);
            }
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x005117c0
void Unk0x005117c0(int p_unk)
{
    int first = 0;
    int second = 0;
    Unk0x005117f0(p_unk, &first, &second);
}

class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPlainHandle {
    void operator=(CUnkPlainCounted* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkPlainCounted* m_object;
};

class CUnkRefreshed {
public:
    void Unk0x00502e10(CUnkPlainCounted* p_object);
    void Unk0x00502e50();

    char m_unk0x00[0x0c];
    CUnkPlainHandle m_object; // 0x0c
};

// STUB: KNIGHTRIDER 0x00502e50
void CUnkRefreshed::Unk0x00502e50()
{
}

// FUNCTION: KNIGHTRIDER 0x00502e10
void CUnkRefreshed::Unk0x00502e10(CUnkPlainCounted* p_object)
{
    m_object = p_object;
    Unk0x00502e50();
}

struct CUnkVehicleDescription {
    char m_unk0x00[0x0c];
    DaviString m_name; // 0x0c
    char m_unk0x10[4];
    int m_model; // 0x14
    char m_unk0x18[0x54 - 0x18];
    int m_volume; // 0x54
    char m_unk0x58[8];
    int m_place; // 0x60
};

class CUnkVehiclePart0x004fb970 {
public:
    CUnkVehiclePart0x004fb970(void* p_vehicle);
    virtual void Unk0x00(int p_model, int* p_place);

    char m_unk0x04[0x1c0];
};

class CUnkTitled {
public:
    void Unk0x004c0830(DaviString p_title, int p_value); // tiny_calls2.cpp
};

class CGOPhysicalVehicle {
public:
    CGOPhysicalVehicle();

    char m_unk0x00[0x5c];
};

class CGeneralVehicle {
public:
    CGOPhysicalVehicle* Unk0x0050fc20(CUnkVehicleDescription* p_description, int p_unk);
    CUnkVehiclePart0x004fb970* Unk0x0050fc60(CUnkVehicleDescription* p_description, int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050fc20
CGOPhysicalVehicle* CGeneralVehicle::Unk0x0050fc20(CUnkVehicleDescription* p_description, int p_unk)
{
    CGOPhysicalVehicle* part = new CGOPhysicalVehicle;
    reinterpret_cast<CUnkTitled*>(part)->Unk0x004c0830(p_description->m_name, p_description->m_volume);
    return part;
}

// FUNCTION: KNIGHTRIDER 0x0050fc60
CUnkVehiclePart0x004fb970* CGeneralVehicle::Unk0x0050fc60(CUnkVehicleDescription* p_description, int p_unk)
{
    CUnkVehiclePart0x004fb970* part = new CUnkVehiclePart0x004fb970(this);
    if (p_description->m_model) {
        part->Unk0x00(p_description->m_model, &p_description->m_place);
    }
    return part;
}
