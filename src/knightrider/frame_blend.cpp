// Which two frames of an animation a time lies between, and the step of what plays it. The names are ours.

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

    // The one frame that is shown at a time.
    CUnkFrameBlend At(float p_time)
    {
        CUnkFrameBlend blend;
        blend.m_to = 0xffff;
        blend.m_blend = 0.0f;
        int count = Count();
        if (count == 1) {
            blend.m_from = 0;
        }
        else {
            float all = count;
            int frame = static_cast<int>(p_time / m_duration * all);
            if (frame >= count) {
                frame = count - 1;
            }
            blend.m_from = frame;
        }
        return blend;
    }

    char m_unk0x04[0x0c - 0x04];
    float m_duration; // 0x0c
    bool m_smooth;    // 0x10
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

class CUnkRepeatedTime {
public:
    float Unk0x004b81c0(float p_time, bool* p_backward) const; // view_and_curve_steps.cpp
};

// Plays an animation.
class CUnkPowered {
public:
    void Unk0x004b83d0(float p_time);

    char m_unk0x00[0x08];
    CUnkFrames* m_frames;   // 0x08
    CUnkFrameBlend m_blend; // 0x0c
    float m_time;           // 0x14
    bool m_forward;         // 0x18
    bool m_on;              // 0x19
};

// FUNCTION: KNIGHTRIDER 0x004b83d0
void CUnkPowered::Unk0x004b83d0(float p_time)
{
    if (m_on && m_frames->Count() > 0 && m_frames->m_duration > 0.0f) {
        if (m_forward) {
            m_time = reinterpret_cast<CUnkRepeatedTime*>(m_frames)->Unk0x004b81c0(p_time + m_time, &m_forward);
        }
        else {
            m_time = reinterpret_cast<CUnkRepeatedTime*>(m_frames)->Unk0x004b81c0(m_time - p_time, &m_forward);
        }
        if (m_frames->m_smooth) {
            m_blend = m_frames->Unk0x004b8290(m_time, m_forward);
        }
        else {
            m_blend = m_frames->At(m_time);
        }
    }
}
