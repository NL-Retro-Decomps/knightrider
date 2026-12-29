// Adding the next time to a list of times, and a number that grows with a fraction. The names are ours.

class CUnkPlacedList {
public:
    void Unk0x00508fb0(int p_place, float p_item); // add_at_end.cpp
};

struct CUnkTimeStamp {
    float m_time;
};

class CUnkTimeRecorder {
public:
    void Unk0x00509570(int p_step, const CUnkTimeStamp* p_now);

    char m_unk0x00[0x38];
    int* m_reached; // 0x38
    char m_unk0x3c[0x5c - 0x3c];
    float m_start; // 0x5c
    char m_unk0x60[0x84 - 0x60];
    int m_step; // 0x84
};

// FUNCTION: KNIGHTRIDER 0x00509570
void CUnkTimeRecorder::Unk0x00509570(int p_step, const CUnkTimeStamp* p_now)
{
    if (m_step == p_step - 1 && m_reached[p_step - 1] == 1) {
        m_reached[p_step] = 1;
        reinterpret_cast<CUnkPlacedList*>(this)->Unk0x00508fb0(p_step - 1, p_now->m_time - m_start);
    }
    m_step = p_step;
}

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp

// From a third of the count up to twice the count, as the value rises.
// FUNCTION: KNIGHTRIDER 0x0051ac70
int Unk0x0051ac70(float p_value, int p_count)
{
    int third = p_count / 3;
    float part = Unk0x004cbad0((p_value - 2.777777910232544f) * 0.012413792312145233f, 0.0f, 1.0f);
    return static_cast<int>(part * (p_count * 2 - third) + third);
}
