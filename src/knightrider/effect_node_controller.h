#ifndef EFFECT_NODE_CONTROLLER_H
#define EFFECT_NODE_CONTROLLER_H

// What moves a node or one of its properties in time, as CEffectAnimationController uses it. All names are ours.

class CUnkNodeController {
public:
    virtual ~CUnkNodeController();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c(float p_time); // LIKELY a time: 0x004e9fc0 passes minus the largest float

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    void SetCycle(int p_cycle) { m_flags = (m_flags & ~6) | (p_cycle << 1); }

    int m_refs;             // 0x04
    unsigned short m_flags; // 0x08: bits 1 and 2 are the cycle type
    float m_frequency;      // 0x0c
    char m_unk0x10[0x34 - 0x10];
    CUnkNodeController* m_next; // 0x34: of the same node or property
};

#endif
