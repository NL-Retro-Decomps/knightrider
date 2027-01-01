// Reading which environment maps the vehicles get on a track. CDaviGameObjectGraphicalVehicleType, CDaviNiTextureCache,
// CRaceGameLevel and CEnvMapModifier are the game's names (from its RTTI); the other names are ours.

#include "davi_setting.h"
#include "env_map_modifier.h"
#include "ini_file.h"

#include <ctype.h>
#include <string.h>

class CUnk0x00502af0 {
public:
    CUnk0x00502af0(); // leaf_methods_three.cpp

    char m_unk0x00[0x0a];
    bool m_envMaps; // 0x0a: "UseTrackSpecificEnvMaps" (settings_loaders.cpp)
    char m_unk0x0b[0x1c - 0x0b];
};

extern CUnk0x00502af0* g_unk0x0065bcc8; // the options of the vehicles

inline CUnk0x00502af0* Options()
{
    if (!g_unk0x0065bcc8) {
        g_unk0x0065bcc8 = new CUnk0x00502af0;
    }
    return g_unk0x0065bcc8;
}

class CUnkIniLine {
public:
    DaviString Unk0x004dd820() const; // leaf_methods_three.cpp: the name
};

int Unk0x004dec40(const char* p_text, char p_separator);                       // tiny_methods2.cpp
DaviString Unk0x004dec70(const char* p_text, char p_separator, int p_index);   // text_field.cpp
float __cdecl Unk0x004dea20(const char* p_text, char p_separator, int p_unk); // small_families.cpp
bool __cdecl Unk0x004deb80(const char* p_text, char p_separator, int p_unk);  // small_families.cpp

// The one of sibling_shapes.cpp: the parts of a text, with a comma between them.
class CUnkSeparatedText {
public:
    CUnkSeparatedText(const DaviString& p_text);

    int Count() const { return Unk0x004dec40(m_text.Text(), m_separator); }
    DaviString Text(int p_index) const { return Unk0x004dec70(m_text.Text(), m_separator, p_index); }
    float Number(int p_index) const { return Unk0x004dea20(m_text.Text(), m_separator, p_index); }
    bool Bool(int p_index) const { return Unk0x004deb80(m_text.Text(), m_separator, p_index); }

    DaviString m_text; // 0x00
    char m_separator;  // 0x04
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

// The CDaviNiTextureCache of the level, under the name that lighting_settings.cpp gives it.
class CUnkBitmaps {
public:
    void* Unk0x0048cbf0(const DaviString& p_path); // lighting_settings.cpp: the picture of a file
};

// race_level_constructor.cpp has the other members.
class CRaceGameLevel {
public:
    char m_unk0x00[0xb0];
    CUnkBitmaps* m_textures; // 0xb0
};

// As CUnkRaceContext of vehicle_making.h; 0x0040eb30 passes one.
struct CUnkRaceContext {
    char m_unk0x00[0x08];
    CUnk0x004844c0* m_application; // 0x08
    CRaceGameLevel* m_level;       // 0x0c
};

CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first,
    CDaviRCPtr<CDaviRC>* p_last,
    CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

// As DaviArray, with the adding put in place.
struct CUnkModifierRow {
    void Add(const CDaviRCPtr<CEnvMapModifier>& p_modifier)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * sizeof(*m_items));
            Unk0x004c9460(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<CEnvMapModifier>(p_modifier);
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

// leaf_methods_six.cpp has the constructor and the destructor.
class CDaviGameObjectGraphicalVehicleType {
public:
    void Unk0x005035b0(CDaviIniFile* p_file, CUnkRaceContext* p_context);

    char m_unk0x00[0x40];
    CUnkModifierRow m_modifiers; // 0x40
};

// Reads the section "EnvMapModifiers" of the settings. Only a line whose name begins with a digit counts, with two to six parts:
// the names of the pictures to change, the file of the new picture in the folder "bitmaps", the strength, 0x24 of the new
// picture, and the two flags of a CEnvMapModifier. A line that leaves the strength out gets the last one that any
// earlier line gave, and 1.0 when none did. Even when the options of the vehicles do not ask for environment maps the pictures
// are loaded and their 0x24 is written.
// FUNCTION: KNIGHTRIDER 0x005035b0
void CDaviGameObjectGraphicalVehicleType::Unk0x005035b0(CDaviIniFile* p_file, CUnkRaceContext* p_context)
{
    bool envMaps = Options()->m_envMaps;
    float strength = 1.0f;
    IniSection* section = reinterpret_cast<IniSection*>(
        reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("EnvMapModifiers"));
    for (int i = 0; i < section->m_entries.Count(); i++) {
        IniEntry* entry = section->m_entries[i];
        bool follows = false;
        bool unk0x1d = false;
        DaviString value = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850();
        DaviString name = reinterpret_cast<CUnkIniLine*>(entry)->Unk0x004dd820();
        if (name.Length() == 0) {
            continue;
        }
        if (strcmpi(name.Text(), "Count") == 0) {
            value.ToInt(); // the original does nothing with the number
            continue;
        }
        if (isdigit(static_cast<unsigned char>(name.At(0)))) {
            CUnkSeparatedText parts(value);
            // The continue was found by trying: with the rest inside an if the strings end in another order.
            if (parts.Count() < 2 || parts.Count() > 6) {
                continue;
            }
            CUnkBitmaps* textures = p_context->m_level->m_textures;
            DaviString path = p_context->m_application->Unk0x004844c0(parts.Text(1), "bitmaps");
            CUnkEnvironmentPicture* picture = static_cast<CUnkEnvironmentPicture*>(textures->Unk0x0048cbf0(path));
            // Every case goes on with the next one.
            switch (parts.Count()) {
            case 6:
                unk0x1d = parts.Bool(5);
            case 5:
                follows = parts.Bool(4);
            case 4:
                picture->m_unk0x24 = parts.Bool(3);
            case 3:
                strength = parts.Number(2);
            case 2:
                break;
            default:
                continue;
            }
            if (envMaps) {
                CEnvMapModifier* modifier =
                    new CEnvMapModifier(parts.Text(0), picture, strength, follows, unk0x1d);
                m_modifiers.Add(modifier);
            }
        }
    }
}
