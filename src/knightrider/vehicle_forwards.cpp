// Small functions around vehicles: two casts to CVehicle, a switch passed on to parts and a warp handed to the
// game state. CVehicle and CDaviGameObject are the game's names (from its RTTI); the other names are ours.

#include "davi_setting.h"

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CVehicle : public CDaviGameObject {
public:
    char m_unk0x04[0x29c - 0x04];
    int m_unk0x29c; // 0x29c
};

struct CUnkContactSource {
    char m_unk0x00[0x30];
    CDaviGameObject* m_object; // 0x30
};

class CUnkVehicleMarker {
public:
    void Unk0x0052e5d0(CUnkContactSource* p_source, int p_unused);

    char m_unk0x00[0xe8];
    int m_value; // 0xe8
};

// FUNCTION: KNIGHTRIDER 0x0052e5d0
void CUnkVehicleMarker::Unk0x0052e5d0(CUnkContactSource* p_source, int p_unused)
{
    CDaviGameObject* object = p_source->m_object;
    CVehicle* vehicle = dynamic_cast<CVehicle*>(object);
    if (vehicle) {
        vehicle->m_unk0x29c = m_value;
    }
}

struct CUnkEntryList {
    char m_unk0x00[0x14];
    int m_last; // 0x14
};

struct CUnkWorldOfEntries {
    char m_unk0x00[0xc4];
    CUnkEntryList* m_list; // 0xc4
};

int Unk0x0051e140(void* p_object, int p_value); // leaf_methods_elements.cpp

inline CUnkContactSource* FindEntry(int p_value, void* p_object)
{
    return reinterpret_cast<CUnkContactSource*>(Unk0x0051e140(p_object, p_value));
}

// FUNCTION: KNIGHTRIDER 0x0051e170
CVehicle* Unk0x0051e170(void* p_object, CUnkWorldOfEntries* p_world)
{
    CUnkContactSource* source = FindEntry(p_world->m_list->m_last, p_object);
    return dynamic_cast<CVehicle*>(source->m_object);
}

class CUnkSolidSwitch {
public:
    void Unk0x004cd180(bool p_on); // leaf_methods_three.cpp
};

class CUnkSwitchedPart {
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Switch(bool p_on);
};

class CUnkPartOwner {
public:
    void Unk0x004cdb00(bool p_on);

    char m_unk0x00[0xc8];
    CUnkSwitchedPart* m_parts[21]; // 0xc8
    bool m_alone;                  // 0x11c
    char m_unk0x11d[0x1b4 - 0x11d];
    int m_partCount; // 0x1b4
};

// FUNCTION: KNIGHTRIDER 0x004cdb00
void CUnkPartOwner::Unk0x004cdb00(bool p_on)
{
    reinterpret_cast<CUnkSolidSwitch*>(this)->Unk0x004cd180(p_on);
    if (!m_alone) {
        for (int i = 0; i < m_partCount; i++) {
            if (m_parts[i]) {
                m_parts[i]->Switch(p_on);
            }
        }
    }
}

class CDaviGameState;

class CUnkStateOwner {
public:
    CDaviGameState* Unk0x00419eb0(); // game_state_forwards.cpp
};

class CMemoryCardTarget {
public:
    void Unk0x004be9a0(int p_unk0, int p_unk1); // small_methods2.cpp
};

struct CUnkWarp {
    CUnkWarp(float p_x, float p_y, void* p_owner) : m_x(p_x), m_y(p_y), m_owner(p_owner) {}

    float m_x;
    float m_y;
    void* m_owner;
};

class CUnkWarper {
public:
    void Unk0x0041a210(const DaviString& p_name);

    char m_unk0x00[0x3d4];
    float m_x;     // 0x3d4
    float m_y;     // 0x3d8
    int m_pending; // 0x3dc
};

// Does not match yet: the values are copied in another way.
// FUNCTION: KNIGHTRIDER 0x0041a210
void CUnkWarper::Unk0x0041a210(const DaviString& p_name)
{
    if (m_pending) {
        CUnkWarp warp(m_x, m_y, this);
        reinterpret_cast<CMemoryCardTarget*>(reinterpret_cast<CUnkStateOwner*>(this)->Unk0x00419eb0())
            ->Unk0x004be9a0(reinterpret_cast<int>(&warp), reinterpret_cast<int>(&p_name));
    }
    reinterpret_cast<CDaviSettingInfo*>(this)->Unk0x004b9a60(p_name);
}
