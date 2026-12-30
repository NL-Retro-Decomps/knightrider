// Which two frames of an animation a time lies between. The names are ours.

extern const float g_unk0x0060e420; // 1.0

struct CUnkFrameBlend {
    void Set(int p_from, int p_to, float p_blend)
    {
        m_from = p_from;
        m_to = p_to;
        m_blend = p_blend;
    }

    unsigned short m_from; // 0x00
    unsigned short m_to;   // 0x02
    float m_blend;         // 0x04
};

class CUnkFrames {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual int Count(); // vtable+0x08

    CUnkFrameBlend Unk0x004b8290(float p_time, bool p_forward);

    char m_unk0x04[0x0c - 0x04];
    float m_duration; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004b8290
CUnkFrameBlend CUnkFrames::Unk0x004b8290(float p_time, bool p_forward)
{
    CUnkFrameBlend blend;
    int count = Count();
    if (count == 1) {
        blend.Set(0, 0xffff, 0.0f);
    }
    else {
        int last = count - 1;
        int frame = static_cast<int>(p_time / m_duration * last);
        int next = frame + 1;
        if (next > last) {
            next = last;
        }
        float step = m_duration / last;
        int from;
        int to;
        float amount;
        if (p_forward) {
            from = frame;
            to = next;
            amount = p_time - frame * step;
        }
        else {
            from = next;
            to = frame;
            amount = (frame + g_unk0x0060e420) * step - p_time;
        }
        blend.Set(from, to, amount / step);
    }
    return blend;
}
