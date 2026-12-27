// The class name CEffectAnimationController is the game's (from its RTTI). The other names are ours.

struct EffectAnimationPart {
    char m_unk0x00[0x54];
    int m_unk0x54;
};

class CEffectAnimationController {
public:
    bool Unk0x004ea7c0(void* p_unk_a, void* p_unk_b);

private:
    char m_unk0x00[0x34];
    EffectAnimationPart* m_unk0x34;

    void Unk0x004ea810(int p_value);
};

// FUNCTION: KNIGHTRIDER 0x004ea7c0
bool CEffectAnimationController::Unk0x004ea7c0(void* p_unk_a, void* p_unk_b)
{
    Unk0x004ea810(m_unk0x34->m_unk0x54);
    return true;
}
