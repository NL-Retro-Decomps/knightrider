// Places a body at a point and turns it towards another one. All names are ours.

#include <math.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkTurnVector {
    float m_x;
    float m_y;
    float m_z;

    CUnkTurnVector() {}
    CUnkTurnVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTurnVector operator-(const CUnkTurnVector& p_other) const
    {
        return CUnkTurnVector(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkTurnVector Cross(const CUnkTurnVector& p_other) const
    {
        return CUnkTurnVector(m_y * p_other.m_z - m_z * p_other.m_y, m_z * p_other.m_x - m_x * p_other.m_z,
                              m_x * p_other.m_y - m_y * p_other.m_x);
    }
    float Length() const { return (float) sqrt(m_x * m_x + m_y * m_y + m_z * m_z); }
    void Normalize()
    {
        float length = Length();
        if (length > 0.000001f) {
            float scale = g_unk0x0060e420 / length;
            m_x *= scale;
            m_y *= scale;
            m_z *= scale;
        }
        else {
            m_x = 0.0f;
            m_y = 0.0f;
            m_z = 0.0f;
        }
    }
};

struct CUnkTurnMatrix {
    void SetColumn(int p_column, const CUnkTurnVector& p_value)
    {
        m_rows[0][p_column] = p_value.m_x;
        m_rows[1][p_column] = p_value.m_y;
        m_rows[2][p_column] = p_value.m_z;
    }

    float m_rows[3][3];
};

struct CUnkTurnedBody {
    char m_unk0x00[0x2c];
    CUnkTurnMatrix m_turn;  // 0x2c
    CUnkTurnVector m_place; // 0x50
};

class CUnkMarkLine {
public:
    void Unk0x004bc5e0(); // entry_row_and_marks.cpp
};

class CUnkTurningObject {
public:
    void Unk0x00520630(CUnkTurnedBody* p_body, const CUnkTurnVector& p_from, const CUnkTurnVector& p_to);

    char m_unk0x00[0xc4];
    CUnkMarkLine* m_line; // 0xc4
};

// FUNCTION: KNIGHTRIDER 0x00520630
void CUnkTurningObject::Unk0x00520630(CUnkTurnedBody* p_body, const CUnkTurnVector& p_from, const CUnkTurnVector& p_to)
{
    CUnkTurnVector forward = p_to - p_from;
    forward.Normalize();
    CUnkTurnVector side = forward.Cross(CUnkTurnVector(0.0f, 0.0f, 1.0f));
    CUnkTurnVector up = side.Cross(forward);
    CUnkTurnMatrix turn;
    turn.SetColumn(0, side);
    turn.SetColumn(1, forward);
    turn.SetColumn(2, up);
    p_body->m_place = p_from;
    p_body->m_turn = turn;
    m_line->Unk0x004bc5e0();
}
