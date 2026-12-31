// The place from which the sound is heard is handed to the sound library. The names are ours.

struct CUnkHeardVector {
    float x;
    float y;
    float z;
};

extern void(__stdcall* g_unk0x006adec0)(void*); // deleting_destructors.cpp

typedef void(__stdcall* CUnkSoundPair)(
    void* p_listener, float p_x, float p_y, float p_z, float p_u, float p_v, float p_w);
typedef void(__stdcall* CUnkSoundThree)(void* p_listener, float p_x, float p_y, float p_z);

class CUnkListener {
public:
    void Unk0x004d6e90(
        const CUnkHeardVector& p_front,
        const CUnkHeardVector& p_up,
        const CUnkHeardVector& p_position,
        const CUnkHeardVector& p_velocity);

    char m_unk0x00[0x230];
    void* m_listener;           // 0x230
    CUnkHeardVector m_up;       // 0x234
    CUnkHeardVector m_front;    // 0x240
    CUnkHeardVector m_velocity; // 0x24c
    CUnkHeardVector m_position; // 0x258
};

// FUNCTION: KNIGHTRIDER 0x004d6e90
void CUnkListener::Unk0x004d6e90(
    const CUnkHeardVector& p_front,
    const CUnkHeardVector& p_up,
    const CUnkHeardVector& p_position,
    const CUnkHeardVector& p_velocity)
{
    m_front = p_front;
    m_up = p_up;
    m_velocity = p_velocity;
    m_position = p_position;
    reinterpret_cast<CUnkSoundPair>(g_unk0x006adec0)(
        m_listener, p_front.x, p_front.y, p_front.z, p_up.x, p_up.y, p_up.z);
    reinterpret_cast<CUnkSoundThree>(g_unk0x006adec0)(m_listener, p_position.x, p_position.y, p_position.z);
    reinterpret_cast<CUnkSoundThree>(g_unk0x006adec0)(
        m_listener, m_velocity.x * 0.001f, m_velocity.y * 0.001f, m_velocity.z * 0.001f);
}
