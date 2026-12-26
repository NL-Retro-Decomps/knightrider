// Between CGOTimeControllerAnimation and CGOControllerType. The names are ours.

struct TimeControllerItem {
    char m_unk0x00[0x0c];
    float m_unk0x0c;
};

class TimeController {
public:
    void SetAll(float p_value);

private:
    char m_unk0x00[0xc4];
    TimeControllerItem** m_items; // 0xc4
    int m_count;                  // 0xc8
};

// FUNCTION: KNIGHTRIDER 0x0052dac0
void TimeController::SetAll(float p_value)
{
    for (int i = 0; i < m_count; i++) {
        m_items[i]->m_unk0x0c = p_value;
    }
}
