// Putting the skid marks of a car into the scene. CDaviGameObjectSkidMarkType is a name of the game; the members and
// the other names are ours.

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
    void Unk0x0056b5b0(); // leaf_methods_three.cpp
};

class CUnkSkidNode {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void Unk0x60(float p_time, bool p_children); // 0x60
};

class CUnkSkidParent {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98();
    virtual void Unk0x9c(CUnkSkidNode* p_child, bool p_first); // 0x9c
};

struct CUnkSkidScene {
    char m_unk0x00[0x08];
    CUnkSkidParent* m_root; // 0x08
};

struct CUnkSkidWorld {
    char m_unk0x00[0x60];
    CUnkSkidScene* m_scene; // 0x60
};

struct CUnkSkidState {
    char m_unk0x00[0x0c];
    CUnkSkidWorld* m_world; // 0x0c
};

class CUnk0x00501550 {
public:
    void Unk0x00501550(); // leaf_methods_forms.cpp
};

class CUnkKeyedStore {
public:
    void* Unk0x00500300(int p_key, int p_value); // vehicle_sound_switches.cpp
};

struct CUnkSkidPoint {
    float x, y, z;
};

class CDaviGameObjectSkidMarkType {
public:
    void Unk0x00500550(CUnkSkidState* p_state);

    char m_unk0x00[0x3c];
    CUnkSkidNode* m_node; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x00500550
void CDaviGameObjectSkidMarkType::Unk0x00500550(CUnkSkidState* p_state)
{
    p_state->m_world->m_scene->m_root->Unk0x9c(m_node, true);
    m_node->Unk0x60(-1.0f, true);
    reinterpret_cast<CUnkSceneNodeTimer*>(m_node)->Unk0x0056b1f0();
    reinterpret_cast<CUnkSceneNodeTimer*>(m_node)->Unk0x0056b5b0();
    CUnkSkidPoint point;
    point.x = 0;
    point.y = 0;
    point.z = 0;
    void* mark;
    while ((mark = reinterpret_cast<CUnkKeyedStore*>(this)->Unk0x00500300(
                reinterpret_cast<int>(&point), reinterpret_cast<int>(p_state)))
        != 0) {
        reinterpret_cast<CUnk0x00501550*>(mark)->Unk0x00501550();
    }
}
