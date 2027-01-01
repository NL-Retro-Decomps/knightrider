// Methods of CDaviGameObjectEntity that pass work on to the physics at 0xc4 when it is set. CDaviGameObjectEntity and
// CDaviGameObjectPhysics are the game's names (from its RTTI); the other names are ours.

class CDaviGameObjectPhysics {
public:
    void Unk0x004bc0c0(); // game_object_physics_constraint.cpp
};

class CDaviGameObjectEntity {
public:
    void Unk0x004b9ff0();

private:
    char m_unk0x00[0xc4];
    CDaviGameObjectPhysics* m_unk0xc4;
};

// FUNCTION: KNIGHTRIDER 0x004b9ff0
void CDaviGameObjectEntity::Unk0x004b9ff0()
{
    if (m_unk0xc4) {
        m_unk0xc4->Unk0x004bc0c0();
    }
}