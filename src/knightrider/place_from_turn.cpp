// A rotation put into a matrix of the engine, the other way round from 0x004d1670 (rotation_results.cpp). The names
// are ours. A file of its own: the original calls the iterator that constructs the rows.

#pragma inline_depth(2)

struct CUnkTurn {
    float m_entry[3][3]; // 0x00
};

struct CUnkColumn {
    CUnkColumn(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
    float m_w; // 0x0c
};

struct CUnkRayRow {
    CUnkRayRow(); // small_base_destructors.cpp

    float m_unk0x00[4];
};

struct CUnkPlaceThreeRows {
    CUnkRayRow m_rows[3]; // 0x00
};

// Three rows with a constructor of their own and a fourth without one.
struct CUnkPlaceMatrix : public CUnkPlaceThreeRows {
    CUnkPlaceMatrix() { Unk0x00445340(); }

    void Unk0x00445340(); // the engine's
    void SetColumn(int p_column, const CUnkColumn& p_values)
    {
        Set(0, p_column, p_values.m_x);
        Set(1, p_column, p_values.m_y);
        Set(2, p_column, p_values.m_z);
    }
    void Set(int p_row, int p_column, float p_value) { m_rows[p_row].m_unk0x00[p_column] = p_value; }

    float m_position[4]; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004cbba0
CUnkPlaceMatrix Unk0x004cbba0(const CUnkTurn& p_turn)
{
    CUnkPlaceMatrix place;
    place.SetColumn(0, CUnkColumn(p_turn.m_entry[0][0], p_turn.m_entry[1][0], p_turn.m_entry[2][0]));
    place.SetColumn(1, CUnkColumn(p_turn.m_entry[0][1], p_turn.m_entry[1][1], p_turn.m_entry[2][1]));
    place.SetColumn(2, CUnkColumn(p_turn.m_entry[0][2], p_turn.m_entry[1][2], p_turn.m_entry[2][2]));
    return place;
}

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00445340
// CUnkPlaceMatrix::Unk0x00445340
void CUnkPlaceMatrix::Unk0x00445340()
{
}
#pragma auto_inline(on)
