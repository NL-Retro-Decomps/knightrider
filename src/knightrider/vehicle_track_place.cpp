// Finding where on the track a vehicle is and tying its parts to that stretch and its neighbours. CGeneralVehicle is
// the game's name (from its RTTI); members and the other names are ours.

struct CUnkTrackPlace {
    int m_unk0x00;
    int m_index; // 0x04
};

struct CUnkPlace {
    char m_unk0x00[0x0c];
    CUnkPlace* m_next; // 0x0c
    char m_unk0x10[0x18 - 0x10];
    CUnkPlace* m_previous; // 0x18
};

class CUnkPlaces {
public:
    CUnkPlace* Unk0x004b1690(const float* p_at, int p_kind) const;            // leaf_methods_twelve.cpp
    CUnkPlace* Unk0x004b1710(const float* p_at, const CUnkTrackPlace* p_last, int p_kind); // near_track_point.cpp
};

class CUnkVehicleLink {
public:
    void Unk0x00516870(void* p_target); // vehicle_link_destructor.cpp

    void* m_object;       // 0x00
    CUnkPlace* m_target; // 0x04
};

struct CUnkTrackLevel {
    char m_unk0x00[0x58];
    CUnkPlaces* m_track; // 0x58
};

class CGeneralVehicle {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0a();
    virtual void V0b();
    virtual void V0c();
    virtual void V0d();
    virtual void V0e();
    virtual void V0f();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void Unk0x54(); // vtable+0x54

    void Unk0x0050b090(CUnkTrackLevel* p_level);

    char m_unk0x004[0x1f8 - 4];
    float m_position[3]; // 0x1f8
    char m_unk0x204[0x250 - 0x204];
    CUnkVehicleLink m_link;       // 0x250
    CUnkVehicleLink* m_back;      // 0x258
    int m_backCount;              // 0x25c
    char m_unk0x260[4];
    CUnkVehicleLink* m_ahead; // 0x264
    int m_aheadCount;         // 0x268
};

// FUNCTION: KNIGHTRIDER 0x0050b090
void CGeneralVehicle::Unk0x0050b090(CUnkTrackLevel* p_level)
{
    CUnkTrackPlace* last = reinterpret_cast<CUnkTrackPlace*>(m_link.m_target);
    const float* position = m_position;
    CUnkPlace* place;
    if (!last) {
        CUnkPlaces* places = p_level->m_track;
        place = places->Unk0x004b1690(position, -1);
    }
    else {
        CUnkPlaces* places = p_level->m_track;
        place = places->Unk0x004b1710(position, last, -1);
    }
    Unk0x54();
    m_link.Unk0x00516870(place);

    int i;
    CUnkPlace* node = place;
    for (i = 0; i < m_aheadCount && node && (node = node->m_next) != 0; i++) {
        m_ahead[i].Unk0x00516870(node);
    }
    for (; i < m_aheadCount; i++) {
        m_ahead[i].Unk0x00516870(0);
    }

    node = place;
    for (i = 0; i < m_backCount && node && (node = node->m_previous) != 0; i++) {
        m_back[i].Unk0x00516870(node);
    }
    for (; i < m_backCount; i++) {
        m_back[i].Unk0x00516870(0);
    }
}
