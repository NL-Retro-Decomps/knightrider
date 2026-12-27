// The class name CEffectAnimationController is the game's (from its RTTI). The other names are ours.
// The size is what the program passes to operator new.

#ifndef EFFECT_ANIMATION_CONTROLLER_H
#define EFFECT_ANIMATION_CONTROLLER_H

class CEffectAnimationControllerType;

struct EffectAnimationPart {
    char m_unk0x00[0x54];
    int m_unk0x54;
};

class CEffectAnimationController {
public:
    CEffectAnimationController(void* p_unk, CEffectAnimationControllerType* p_type);

    bool Unk0x004ea7c0(void* p_unk_a, void* p_unk_b);

private:
    char m_unk0x00[0x34];
    EffectAnimationPart* m_unk0x34;
    char m_unk0x38[0xe4];

    void Unk0x004ea810(int p_value);
};

#endif
