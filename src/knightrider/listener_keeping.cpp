// Keeps the place of a listener; the first one is handed on at once (listener_placing.cpp). The names are ours.

struct CUnkHeardVector {
    float x;
    float y;
    float z;
};

class CUnkListener {
public:
    void Unk0x004d6e90(
        const CUnkHeardVector& p_front,
        const CUnkHeardVector& p_up,
        const CUnkHeardVector& p_position,
        const CUnkHeardVector& p_velocity);
};

struct CUnkSoundBank;
CUnkSoundBank* Unk0x004d6cc0(); // voice_factory.cpp

struct CUnkListenerPlace {
    CUnkHeardVector m_front;
    CUnkHeardVector m_up;
    CUnkHeardVector m_velocity;
    CUnkHeardVector m_position;

    void SetFront(const CUnkHeardVector& p_value) { m_front = p_value; }
    void SetUp(const CUnkHeardVector& p_value) { m_up = p_value; }
    void SetVelocity(const CUnkHeardVector& p_value) { m_velocity = p_value; }
    void SetPosition(const CUnkHeardVector& p_value) { m_position = p_value; }
};

class CUnkListenerPlaces {
public:
    void Unk0x004d2a30(
        const CUnkHeardVector& p_front,
        const CUnkHeardVector& p_up,
        const CUnkHeardVector& p_position,
        const CUnkHeardVector& p_velocity,
        int p_index);

    char m_unk0x00[0x28];
    CUnkListenerPlace* m_places; // 0x28
};

// FUNCTION: KNIGHTRIDER 0x004d2a30
void CUnkListenerPlaces::Unk0x004d2a30(
    const CUnkHeardVector& p_front,
    const CUnkHeardVector& p_up,
    const CUnkHeardVector& p_position,
    const CUnkHeardVector& p_velocity,
    int p_index)
{
    m_places[p_index].SetFront(p_front);
    m_places[p_index].SetUp(p_up);
    m_places[p_index].SetVelocity(p_velocity);
    m_places[p_index].SetPosition(p_position);
    if (p_index == 0) {
        reinterpret_cast<CUnkListener*>(Unk0x004d6cc0())->Unk0x004d6e90(p_front, p_up, p_position, p_velocity);
    }
}
