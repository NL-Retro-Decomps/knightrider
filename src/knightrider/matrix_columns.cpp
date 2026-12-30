// Reading and writing one column of a 3 by 3 matrix. The text of the check and the path of its file come from the
// program, the names of the class, its functions and its member are ours.

// The runtime's _assert (STRONGLY SUPPORTED: it is called with a text, a file and a line). It has a name of ours here
// because reccmp hides the line numbers of _assert in our build only.
void Unk0x00557ae7(const char* p_text, const char* p_file, unsigned int p_line);

struct CUnkColumn {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

class CUnkColumnMatrix {
public:
    void Unk0x00402f30(unsigned int p_column, CUnkColumn& p_out) const;
    void Unk0x00402f70(unsigned int p_column, float p_x, float p_y, float p_z);
    void Unk0x0041eb40(unsigned int p_column, const CUnkColumn& p_in);

    float m_entry[3][3]; // 0x00
};

#define CHECK_COLUMN(line)                                                                                             \
    if (p_column > 2) {                                                                                                \
        Unk0x00557ae7("uiCol <= 2", "..\\..\\..\\..\\..\\Release\\Libraries\\NiSdk\\Win32\\NiMatrix3.inl", line);                    \
    }

// FUNCTION: KNIGHTRIDER 0x00402f30
void CUnkColumnMatrix::Unk0x00402f30(unsigned int p_column, CUnkColumn& p_out) const
{
    CHECK_COLUMN(0x7c)
    p_out.m_x = m_entry[0][p_column];
    p_out.m_y = m_entry[1][p_column];
    p_out.m_z = m_entry[2][p_column];
}

// FUNCTION: KNIGHTRIDER 0x00402f70
void CUnkColumnMatrix::Unk0x00402f70(unsigned int p_column, float p_x, float p_y, float p_z)
{
    CHECK_COLUMN(0x96)
    m_entry[0][p_column] = p_x;
    m_entry[1][p_column] = p_y;
    m_entry[2][p_column] = p_z;
}

// FUNCTION: KNIGHTRIDER 0x0041eb40
void CUnkColumnMatrix::Unk0x0041eb40(unsigned int p_column, const CUnkColumn& p_in)
{
    CHECK_COLUMN(0x84)
    m_entry[0][p_column] = p_in.m_x;
    m_entry[1][p_column] = p_in.m_y;
    m_entry[2][p_column] = p_in.m_z;
}
