// Writing a place and a 3 by 3 matrix to a stream, and reading them back. The text of the check and the path of its
// file come from the program, the names of the classes, their functions and their members are ours.

// The runtime's _assert, under the name of ours that matrix_columns.cpp explains.
void Unk0x00557ae7(const char* p_text, const char* p_file, unsigned int p_line);

struct CUnkStream;

void Unk0x00439c80(CUnkStream* p_stream, int p_value); // tiny_calls.cpp
float Unk0x00439cc0(CUnkStream* p_stream);             // tiny_calls.cpp

// The writer of tiny_calls.cpp is used for numbers of both kinds.
typedef void (*CUnkWriteFloat)(CUnkStream* p_stream, float p_value);

#define CHECK_ENTRY(line)                                                                                              \
    if (!(p_row <= 2 && p_column <= 2)) {                                                                              \
        Unk0x00557ae7("uiRow <= 2 && uiCol <= 2",                                                                      \
                      "..\\..\\..\\..\\..\\Release\\Libraries\\NiSdk\\Win32\\NiMatrix3.inl", line);                    \
    }

struct CUnkStreamMatrix {
    float GetEntry(unsigned int p_row, unsigned int p_column) const
    {
        CHECK_ENTRY(0xb1)
        return m_entry[p_row][p_column];
    }

    void SetEntry(unsigned int p_row, unsigned int p_column, float p_value)
    {
        CHECK_ENTRY(0xb8)
        m_entry[p_row][p_column] = p_value;
    }

    float m_entry[3][3]; // 0x00
};

struct CUnkPosePlace {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

class CUnkPose {
public:
    CUnkPose(CUnkStream* p_stream);
    void Unk0x00439e30(CUnkStream* p_stream) const;

    CUnkPosePlace m_place;     // 0x00
    CUnkStreamMatrix m_matrix; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00439e30
void CUnkPose::Unk0x00439e30(CUnkStream* p_stream) const
{
    reinterpret_cast<CUnkWriteFloat>(Unk0x00439c80)(p_stream, m_place.m_x);
    reinterpret_cast<CUnkWriteFloat>(Unk0x00439c80)(p_stream, m_place.m_y);
    reinterpret_cast<CUnkWriteFloat>(Unk0x00439c80)(p_stream, m_place.m_z);
    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 3; column++) {
            reinterpret_cast<CUnkWriteFloat>(Unk0x00439c80)(p_stream, m_matrix.GetEntry(row, column));
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x00439eb0
CUnkPose::CUnkPose(CUnkStream* p_stream)
{
    m_place.m_x = Unk0x00439cc0(p_stream);
    m_place.m_y = Unk0x00439cc0(p_stream);
    m_place.m_z = Unk0x00439cc0(p_stream);
    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 3; column++) {
            m_matrix.SetEntry(row, column, Unk0x00439cc0(p_stream));
        }
    }
}
