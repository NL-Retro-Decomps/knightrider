// The sound of a collision of a vehicle. CDaviGameObject, CVehicle and CRaceGameObjectEntity are the game's names (from
// its RTTI).

#include "checked_list.h"
#include "audible_vehicle.h"

#include <math.h>

// GLOBAL: KNIGHTRIDER 0x00634830
// ??_R0?AVCRaceGameObjectEntity@@@8

// GLOBAL: KNIGHTRIDER 0x00640b44
int g_unk0x00640b44 = 4; // the most sounds of collisions at the same time

extern int g_unk0x0065bce0; // audible_vehicle_step.cpp: how many there are now

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CVehicle : public CDaviGameObject {};

class CRaceGameObjectEntity : public CDaviGameObject {
public:
    char m_unk0x04[0xcc - 0x04];
    int m_material; // 0xcc: LIKELY, it chooses the group of sounds
};

struct CUnkCollidedBody {
    char m_unk0x00[0x30];
    CDaviGameObject* m_object; // 0x30
};

class CLeaf0x004cbfa0 {
public:
    float Unk0x004cbfa0(); // leaf_getters_50.cpp
};

class CLeaf0x004cc090 {
public:
    int Unk0x004cc090(); // leaf_getters_50.cpp
};

class CLeaf0x004cc0a0 {
public:
    int Unk0x004cc0a0(); // leaf_getters_50.cpp
};

struct CUnkVector3 {
    float Length() const
    {
        double y = m_y;
        double z = m_z;
        return static_cast<float>(sqrt(m_x * m_x + y * y + z * z));
    }
    float Dot(const CUnkVector3& p_other) const { return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z; }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkPosition {
    float m_x;
    float m_y;
    float m_z;
};

class CUnkBody {
public:
    CUnkVector3 Unk0x004cc000() const; // sine_table_and_controls.cpp
};

class CUnkPositioned {
public:
    CUnkPosition Unk0x004cc050() const; // sibling_shapes.cpp
};

// What the collision is told with (collision_contact is not a name of the game).
struct CUnkCollision {
    float Time() { return reinterpret_cast<CLeaf0x004cbfa0*>(this)->Unk0x004cbfa0(); }
    CUnkCollidedBody* First()
    {
        return reinterpret_cast<CUnkCollidedBody*>(reinterpret_cast<CLeaf0x004cc090*>(this)->Unk0x004cc090());
    }
    CUnkCollidedBody* Second()
    {
        return reinterpret_cast<CUnkCollidedBody*>(reinterpret_cast<CLeaf0x004cc0a0*>(this)->Unk0x004cc0a0());
    }
};

class CUnkFormSound {
public:
    void Unk0x004d3680(bool p_unk); // leaf_methods_two.cpp: starts it
    void Unk0x004d36b0();          // window_button_handlers.cpp: stops it
};

class CUnkPlayedSound {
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
    virtual void Unk0x30(const CUnkSoundPosition* p_position);
};

struct CUnkPlayedSounds {
    char m_unk0x00[0x1c];
    CheckedList<CUnkPlayedSound*> m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp: the sounds

static inline CUnkPlayedSound* Sound(int p_index)
{
    return reinterpret_cast<CUnkPlayedSounds*>(g_unk0x0065b5f4)->m_sounds[p_index];
}

static inline bool Reserve(bool p_always)
{
    if (p_always || g_unk0x0065bce0 < g_unk0x00640b44) {
        g_unk0x0065bce0++;
        return true;
    }
    return false;
}

// Not more often than once in m_interval. The object that the vehicle hits chooses the group of sounds, and the speed
// the sound in it. When two vehicles hit each other, only the first of the two makes a sound.
// Does not match yet: the original counts the sound after the way out for too many sounds, here before it, and has other
// registers where the sound begins. The doubles in Length and the function Reserve were found by trying: with the test
// of Reserve written in place, the compiler puts the counting before the start of the sound instead of after it.
// FUNCTION: KNIGHTRIDER 0x004fc960
void CAudibleVehicle::Unk0x004fc960(void* p_contact)
{
    if (!m_heard || !m_hasDamage || !m_on || m_paused) {
        return;
    }
    CUnkCollision* collision = reinterpret_cast<CUnkCollision*>(p_contact);
    m_elapsed += collision->Time();
    if (m_elapsed < m_interval) {
        return;
    }
    m_elapsed -= static_cast<int>(m_elapsed / m_interval) * m_interval;

    CDaviGameObject* vehicle = reinterpret_cast<CDaviGameObject*>(m_vehicle.Get());
    CUnkCollidedBody* first = collision->First();
    if (!first) {
        return;
    }
    CUnkCollidedBody* second = collision->Second();
    if (!second) {
        return;
    }
    CDaviGameObject* firstObject = first->m_object;
    CDaviGameObject* secondObject = second->m_object;
    CDaviGameObject* other;
    if (vehicle == firstObject) {
        other = secondObject;
    }
    else if (vehicle == secondObject) {
        other = firstObject;
        if (dynamic_cast<CVehicle*>(other)) {
            return;
        }
    }
    else {
        return;
    }

    // Without any group this stays 0, and the original, too, reads from it below all the same.
    CUnkDamageSounds* group = 0;
    CRaceGameObjectEntity* entity = dynamic_cast<CRaceGameObjectEntity*>(other);
    if (!entity) {
        if (m_damage.m_count >= 1) {
            group = m_damage.m_items[0];
        }
    }
    else {
        int index = entity->m_material + 1;
        if (index >= 0 && index < m_damage.m_count) {
            group = m_damage.m_items[index];
        }
        else if (m_damage.m_count >= 1) {
            group = m_damage.m_items[0];
        }
    }

    CUnkVector3 speed = reinterpret_cast<CUnkBody*>(collision)->Unk0x004cc000();
    CUnkPosition normal = reinterpret_cast<CUnkPositioned*>(collision)->Unk0x004cc050();
    int before = m_collision.m_id;
    m_collision.m_id = -1;
    float strength = speed.Length();
    if (static_cast<float>(fabs(speed.Dot(reinterpret_cast<const CUnkVector3&>(normal)) / strength)) <= m_slide) {
        m_collision.m_id = group->m_slide;
    }
    else {
        for (int i = m_impactCount - 1; i >= 0; i--) {
            if (strength >= m_impacts[i]) {
                m_collision.m_id = group->m_sounds[i];
                break;
            }
        }
    }

    if (m_collision.m_id != -1) {
        if (before != -1) {
            reinterpret_cast<CUnkFormSound*>(Sound(before))->Unk0x004d36b0();
        }
        else if (!Reserve(m_always)) {
            m_collision.m_id = -1;
            return;
        }
        Sound(m_collision.m_id)->Unk0x30(&m_position);
        reinterpret_cast<CUnkFormSound*>(Sound(m_collision.m_id))->Unk0x004d3680(0);
    }
    else {
        m_collision.m_id = before;
    }
}
