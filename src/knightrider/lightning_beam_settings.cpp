// Reading the shape of a waving beam from the settings. All names are ours.

#include "davi_string.h"
#include "ini_file.h"

#include <math.h>
#include <string.h>

struct CUnkTextVector {
    float x;
    float y;
    float z;
};

DaviString Unk0x0048de70(const CUnkTextVector& p_vector); // motion_recorder_and_casts.cpp
int Unk0x004dec40(const char* p_text, char p_separator);  // tiny_methods2.cpp
float __cdecl Unk0x004dea20(const char* p_text, char p_separator, int p_unk); // small_families.cpp

// The one of sibling_shapes.cpp.
class CUnkSeparatedText {
public:
    CUnkSeparatedText(const DaviString& p_text);

    DaviString m_text; // 0x00
    char m_separator;  // 0x04
};

class CUnkBeamShape {
public:
    void Unk0x004ec1d0(IniSection* p_section);

    float m_first;           // 0x00
    float m_second;          // 0x04
    float m_width;           // 0x08
    float m_frequency;       // 0x0c
    int m_points;            // 0x10
    bool m_adjust;           // 0x14
    bool m_single;           // 0x15
    bool m_smooth;           // 0x16
    int m_skins;             // 0x18
    int m_space;             // 0x1c
    CUnkTextVector m_vector; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004ec1d0
void CUnkBeamShape::Unk0x004ec1d0(IniSection* p_section)
{
    m_adjust = p_section->GetBool("AdjustJointLength", m_adjust);
    m_first = p_section->GetFloat("Amplitude1", m_first);
    m_second = p_section->GetFloat("Amplitude2", m_second);
    {
        DaviString space = p_section->ReadString("AmplitudeVectorSpace", "BS");
        if (_strcmpi(space.Text(), "BS") == 0) {
            m_space = 0;
        }
        else if (_strcmpi(space.Text(), "WS") == 0) {
            m_space = 2;
        }
        else if (_strcmpi(space.Text(), "OS") == 0) {
            m_space = 1;
        }
        else if (_strcmpi(space.Text(), "CS") == 0) {
            m_space = 3;
        }
        else {
            m_space = 3;
        }
    }
    {
        DaviString text = p_section->ReadString("AmplitudeVector", Unk0x0048de70(m_vector));
        CUnkSeparatedText parts(text);
        if (Unk0x004dec40(parts.m_text.Text(), parts.m_separator) == 3) {
            m_vector.x = Unk0x004dea20(parts.m_text.Text(), parts.m_separator, 0);
            m_vector.y = Unk0x004dea20(parts.m_text.Text(), parts.m_separator, 1);
            m_vector.z = Unk0x004dea20(parts.m_text.Text(), parts.m_separator, 2);
        }
        float length = static_cast<float>(
            sqrt(m_vector.x * m_vector.x + m_vector.y * m_vector.y + m_vector.z * m_vector.z));
        if (length > 0.000001f) {
            float scale = 1.0f / length;
            m_vector.x *= scale;
            m_vector.y *= scale;
            m_vector.z *= scale;
        }
        else {
            m_vector.x = 0;
            m_vector.y = 0;
            m_vector.z = 0;
        }
    }
    m_frequency = p_section->GetFloat("Frequency", m_frequency);
    m_points = p_section->GetInt("NrPoints", m_points);
    m_skins = p_section->GetInt("NrSkins", m_skins);
    m_single = p_section->GetBool("SingleStrip", m_single);
    m_smooth = p_section->GetBool("SmoothMovement", m_smooth);
    m_width = p_section->GetFloat("Width", m_width);
}
