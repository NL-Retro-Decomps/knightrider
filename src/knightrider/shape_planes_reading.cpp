// Reading the measures of a flat shape. C2DShape is the game's name (from its RTTI) and the setting names are its texts; the
// other names are ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

// As in options_and_property_constructors.cpp, which has the same constructor of the engine.
struct CUnkDirection {
    float x;
    float y;
    float z;
};

// The engine's plane.
class CUnkEngine0x0058eef0 {
public:
    CUnkEngine0x0058eef0(const CUnkDirection& p_direction, float p_value);

    char m_unk0x00[0x10];
};

struct CUnkRecord16;

class CUnkRecords16 {
public:
    void Unk0x004901a0(const CUnkRecord16& p_record); // row_adds_of_records.cpp: adds one

    char m_unk0x00[0x0c];
};

class CUnkIniLine {
public:
    DaviString Unk0x004dd820() const; // leaf_methods_three.cpp: the key
};

struct CUnkShapeBound {
    void Set(const CUnkDirection& p_centre, float p_radius)
    {
        m_centre = p_centre;
        m_radius = p_radius;
    }

    CUnkDirection m_centre; // 0x00
    float m_radius;         // 0x0c
};

class C2DShape {
public:
    bool Unk0x00482c10(CDaviIniFile* p_file);

    char m_unk0x00[0x08];
    float m_box[4];         // 0x08
    CUnkRecords16 m_planes; // 0x18
    char m_unk0x24[0x30 - 0x24];
    int m_todo;             // 0x30: a bit for each of the measures to take
    CUnkShapeBound m_bound; // 0x34
};

static inline int Compare(const DaviString& p_text, const char* p_other)
{
    return strcmpi(p_text.Text(), p_other);
}

// A line with a number as its key is a plane: its distance and its normal (STRONGLY SUPPORTED:
// 0x00482400 in shape_edge_adding.cpp uses the same row so). As in the original, a plane that cannot be read counts too. Gives
// whether the section has all measures; those that it lacks are marked for 0x00482b10, which takes them. That the planes are
// compared before m_todo is cleared was found by trying.
// FUNCTION: KNIGHTRIDER 0x00482c10
bool C2DShape::Unk0x00482c10(CDaviIniFile* p_file)
{
    IniSection* section = p_file->FindSection("Planes");
    if (!section) {
        m_todo = -1;
        return false;
    }
    int planes = 0;
    int count = -1;
    bool hasBox = false;
    bool hasBound = false;
    for (int i = 0; i < section->m_entries.Count(); i++) {
        IniEntry* entry = section->m_entries[i];
        DaviString key = reinterpret_cast<CUnkIniLine*>(entry)->Unk0x004dd820();
        DaviString value = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850();
        if (isdigit(key.At(0))) {
            float distance;
            CUnkDirection normal;
            sscanf(value.Text(), "%f, %f, %f, %f", &distance, &normal.x, &normal.y, &normal.z);
            m_planes.Unk0x004901a0(reinterpret_cast<const CUnkRecord16&>(CUnkEngine0x0058eef0(normal, distance)));
            planes++;
        }
        else if (Compare(key, "Count") == 0) {
            count = value.ToInt();
        }
        else if (Compare(key, "BBox") == 0) {
            hasBox = sscanf(value.Text(), "%f, %f, %f, %f", &m_box[0], &m_box[1], &m_box[2], &m_box[3]) == 4;
        }
        else if (Compare(key, "WB") == 0) {
            CUnkDirection centre;
            float radius;
            if (sscanf(value.Text(), "%f, %f, %f, %f", &centre.x, &centre.y, &centre.z, &radius) == 4) {
                m_bound.Set(centre, radius);
                hasBound = true;
            }
        }
    }
    bool hasPlanes = planes == count;
    m_todo = 0;
    if (!hasPlanes) {
        m_todo |= 1;
    }
    if (!hasBox) {
        m_todo |= 4;
    }
    if (!hasBound) {
        m_todo |= 2;
    }
    return m_todo == 0;
}
