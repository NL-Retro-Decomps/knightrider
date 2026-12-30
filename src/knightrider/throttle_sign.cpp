// Which way to steer a value that is asked for, going by the direction moved in. All names are ours.

int Unk0x004c5070(float p_first, float p_second, float p_tolerance, float* p_difference); // leaf_methods_eleven.cpp

struct CUnkDrivenBody {
    char m_unk0x00[0x120];
    float m_heading; // 0x120
};

class CUnkDrivenValue {
public:
    float Unk0x004ca300(float p_value);

    char m_unk0x00[0x08];
    float m_speed; // 0x08
    char m_unk0x0c[0x1c - 0x0c];
    CUnkDrivenBody* m_body; // 0x1c
    char m_unk0x20[0xb0 - 0x20];
    int m_at; // 0xb0
    char m_unk0xb4[0xcc - 0xb4];
    float* m_values; // 0xcc
};

// FUNCTION: KNIGHTRIDER 0x004ca300
float CUnkDrivenValue::Unk0x004ca300(float p_value)
{
    if (m_speed < 0.0001f) {
        float difference = 0;
        float heading = m_body->m_heading;
        int side = Unk0x004c5070(0, heading, 3.0f, &difference);
        if (side == 0) {
            return 0;
        }
        if (side > 0) {
            if (m_values[m_at] > 0) {
                return -p_value;
            }
        }
        else {
            if (m_values[m_at] < 0) {
                return -p_value;
            }
        }
    }
    return p_value;
}
