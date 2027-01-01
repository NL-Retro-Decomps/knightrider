// How a spawner follows the object it is tied to. CGOSpawner is the game's name (from its RTTI); members and the
// other names are ours.

class CUnkDedicatedPool {
public:
    void Unk0x00426370(void* p_unk); // dedicated_slot_take.cpp
};

struct CUnkSpawnPoint {
    float x;
    float y;
    float z;

    CUnkSpawnPoint() {}
    CUnkSpawnPoint(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}
    CUnkSpawnPoint operator+(const CUnkSpawnPoint& p_other) const
    {
        return CUnkSpawnPoint(x + p_other.x, y + p_other.y, z + p_other.z);
    }
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk);

    char m_unk0x00[0x50];
    CUnkSpawnPoint m_position; // 0x50
};

class CUnkSceneObject {
public:
    CUnkSceneNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_hasNode;        // 0x94
    CUnkSceneNode* m_node; // 0x98
};

struct CUnkObjectRef {
    char m_unk0x00[0x08];

    CUnkSceneObject* m_object; // 0x08
};

class CGOSpawner : public CUnkSceneObject {
public:
    void Unk0x00426280(const float* p_time);
    CUnkSceneObject* Followed() const { return m_followed ? m_followed->m_object : 0; }

    char m_unk0x9c[0xc4 - 0x9c];
    CUnkSpawnPoint m_offset; // 0xc4
    char m_unk0xd0[0xd4 - 0xd0];
    CUnkObjectRef* m_followed; // 0xd4
};

// FUNCTION: KNIGHTRIDER 0x00426280
void CGOSpawner::Unk0x00426280(const float* p_time)
{
    if (m_followed && m_followed->m_object) {
        CUnkSpawnPoint at = m_followed->m_object->Node()->m_position;
        Node()->m_position = at + m_offset;
        Node()->Unk0x0056af70(0.0f, true);
    }
    if (!(static_cast<int>(*p_time) % 5)) {
        reinterpret_cast<CUnkDedicatedPool*>(this)->Unk0x00426370(const_cast<float*>(p_time));
    }
}
