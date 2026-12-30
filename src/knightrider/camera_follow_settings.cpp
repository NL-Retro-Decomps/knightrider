// A camera that follows the vehicle reads its settings from a section of an ini file. The setting names are
// the program's texts; the names of the class, of the functions and of the members are ours.

#include "ini_file.h"

#include <math.h>

// The setting names, defined in static_members_401760.cpp.
struct CUnkStatics0x00401760 {
    static DaviString s_unk0x00659370;
    static DaviString s_unk0x0065935c;
    static DaviString s_unk0x00659430;
    static DaviString s_unk0x00659290;
    static DaviString s_unk0x00659410;
    static DaviString s_unk0x006593dc;
    static DaviString s_unk0x0065915c;
    static DaviString s_unk0x006590c0;
    static DaviString s_unk0x00659130;
};

struct CUnkCameraVector {
    float m_x;
    float m_y;
    float m_z;
};

static inline void ReadVector(IniSection* p_section, const DaviString& p_name, CUnkCameraVector& p_vector)
{
    CUnkCameraVector read = p_vector;
    read.m_x = p_section->GetFloatOrAdd((p_name + "X").Text(), read.m_x);
    read.m_y = p_section->GetFloatOrAdd((p_name + "Y").Text(), read.m_y);
    read.m_z = p_section->GetFloatOrAdd((p_name + "Z").Text(), read.m_z);
    p_vector = read;
}

class CUnk0x00403250 {
public:
    void Unk0x00403250(IniSection* p_section);

    char m_unk0x00[0x10];
    CUnkCameraVector m_target;   // 0x10
    CUnkCameraVector m_position; // 0x1c
    char m_unk0x28[0x2c];
    float m_unk0x54; // 0x54
    float m_unk0x58; // 0x58
    float m_unk0x5c; // 0x5c
    float m_unk0x60; // 0x60
    bool m_unk0x64;  // 0x64
    float m_unk0x68; // 0x68
    float m_unk0x6c; // 0x6c
};

// FUNCTION: KNIGHTRIDER 0x00403250
void CUnk0x00403250::Unk0x00403250(IniSection* p_section)
{
    ReadVector(p_section, CUnkStatics0x00401760::s_unk0x0065935c, m_position);
    ReadVector(p_section, CUnkStatics0x00401760::s_unk0x00659430, m_target);
    m_unk0x64 = p_section->GetBoolOrAdd(CUnkStatics0x00401760::s_unk0x0065915c.Text(), m_unk0x64);
    m_unk0x68 = fabs((p_section->GetFloatOrAdd(CUnkStatics0x00401760::s_unk0x006590c0.Text(), m_unk0x68)));
    m_unk0x6c = fabs(p_section->GetFloatOrAdd(CUnkStatics0x00401760::s_unk0x00659130.Text(), m_unk0x6c));
    m_unk0x58 = fabs(p_section->GetFloatOrAdd(CUnkStatics0x00401760::s_unk0x00659290.Text(), m_unk0x58));
    m_unk0x5c = fabs((p_section->GetFloatOrAdd(CUnkStatics0x00401760::s_unk0x00659410.Text(), m_unk0x5c)));
    m_unk0x54 = fabs(p_section->GetFloatOrAdd(CUnkStatics0x00401760::s_unk0x006593dc.Text(), m_unk0x54));
    m_unk0x60 = m_unk0x58;
}
