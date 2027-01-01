// What a vehicle does with a contact: it registers the damage and lets it be seen and heard. CVehicleCollisionHandler and
// CVehicleDamageRegistration are the game's names (from its RTTI), the others are ours.

struct CUnkThree {
    float m_x;
    float m_y;
    float m_z;
};

// One contact that the registration keeps.
struct CUnkHit {
    CUnkThree m_place; // 0x00
    char m_unk0x0c[0x18 - 0x0c];
    float m_registered; // 0x18: the strength that was registered, 0 when none was
    float m_strength;   // 0x1c: a second strength, which 0x0050c560 makes from another mass (LIKELY) of the other object
};

class CUnk0x0050c4d0 {
public:
    void* Unk0x0050c4d0(void* p_unk); // method_forwards2.cpp: the hit with this number, counted from the last
};

static inline const int& Least(const int& p_first, const int& p_second)
{
    return p_first < p_second ? p_first : p_second;
}

class CVehicleDamageRegistration {
public:
    int Count() const { return Least(m_count, 10); }
    float Strength() const { return m_strength; }
    bool Unk0x0050c560(int p_contact, float p_time);
    const CUnkHit* Hit(int p_index)
    {
        return static_cast<CUnkHit*>(
            reinterpret_cast<CUnk0x0050c4d0*>(this)->Unk0x0050c4d0(reinterpret_cast<void*>(p_index)));
    }

    char m_unk0x00[8];
    int m_count; // 0x08: of the hits; no more than ten are kept
    char m_unk0x0c[0x1c4 - 0x0c];
    CUnkThree m_place; // 0x1c4
    char m_unk0x1d0[0x1dc - 0x1d0];
    float m_strength; // 0x1dc: of the last hit
    char m_unk0x1e0[0x224 - 0x1e0];
};

class CUnkImpactKeeper {
public:
    void Unk0x00504a80(float p_time, const CUnkThree& p_place, bool p_play); // leaf_methods_three.cpp
};

class CUnk0x0050e060 {
public:
    void Unk0x0050e060(int p_unk); // small_methods.cpp
};

class CUnk0x0050a780 {
public:
    char Unk0x0050a780(); // trivial_methods.cpp
};

class CUnk0x0050b4a0 {
public:
    float Unk0x0050b4a0(); // trivial_methods.cpp: the damage
};

class CUnkCallee0x0050b470 {
public:
    void Unk0x0050b470(float p_damage); // small_methods.cpp: sets the damage, to 1 at most
};

struct CUnkTick {
    float m_time; // 0x00
};

struct CUnkTickHolder {
    char m_unk0x00[0x54];
    CUnkTick* m_tick; // 0x54
};

class CUnkHitVehicle : public CUnk0x0050a780 {
public:
    char m_unk0x00[0x34];
    CUnkTickHolder* m_world; // 0x34
    char m_unk0x38[0xd0 - 0x38];
    CUnkImpactKeeper* m_shape; // 0xd0
    char m_unk0xd4[0x270 - 0xd4];
    CUnk0x0050e060* m_driver; // 0x270
};

class CVehicleCollisionHandler {
public:
    virtual ~CVehicleCollisionHandler();
    virtual void Unk0x04();
    virtual void Unk0x08(int p_contact); // vtable+0x08

    CUnkHitVehicle* m_vehicle; // 0x04
    char m_unk0x08[0x38 - 0x08];
    CVehicleDamageRegistration m_registration; // 0x38
    float m_unk0x25c;                          // what a hit counts for
    float m_damage;                            // 0x260
    bool m_broken;                             // 0x264
};

// FUNCTION: KNIGHTRIDER 0x0050b4b0
void CVehicleCollisionHandler::Unk0x08(int p_contact)
{
    float time = m_vehicle->m_world->m_tick->m_time;
    int count = m_registration.Count();
    bool registered = false;
    if (m_registration.Unk0x0050c560(p_contact, time)) {
        if (m_vehicle->Unk0x0050a780()) {
            float strength = m_registration.m_strength;
            reinterpret_cast<CUnkCallee0x0050b470*>(this)->Unk0x0050b470(
                reinterpret_cast<CUnk0x0050b4a0*>(this)->Unk0x0050b4a0() + strength * m_unk0x25c);
            m_vehicle->m_shape->Unk0x00504a80(m_registration.Strength(), m_registration.m_place, true);
            registered = true;
        }
        if (m_vehicle->m_driver) {
            m_vehicle->m_driver->Unk0x0050e060(p_contact);
        }
    }
    if (!registered && m_registration.Count() > count) {
        const CUnkHit* hit = m_registration.Hit(0);
        m_vehicle->m_shape->Unk0x00504a80(hit->m_strength, hit->m_place, false);
    }
}
