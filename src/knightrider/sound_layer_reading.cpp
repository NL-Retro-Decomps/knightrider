// Reading curves of sounds from an ini file: for each layer and gear a section "Layer%d_Gear%d" with curves and a few
// numbers. STRONGLY SUPPORTED that they are of the engine of a vehicle: the keys speak of gears and rpm, and the step of
// CAudibleVehicle (0x004fc730) calls 0x004d6240, which samples these curves. All names are ours; those of the curves and
// the numbers follow the keys in the file. Which classes of the game these are is not known: they have no table.

#include "davi_array.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"
#include "separated_text.h"

// What went wrong the last time; static_members_4d5bb0.cpp defines it.
struct CUnkStatics0x004d5bb0 {
    static DaviString s_unk0x0065b5f0;
};

int Unk0x004dec40(const char* p_text, char p_separator);                    // tiny_methods2.cpp: the number of parts
int __cdecl Unk0x004dead0(const char* p_text, char p_separator, int p_unk); // small_families.cpp: one number of a text

inline int CountParts(const CUnkSeparatedText& p_text)
{
    return Unk0x004dec40(p_text.m_text.Text(), p_text.m_separator);
}

inline int Part(const CUnkSeparatedText& p_text, int p_index)
{
    return Unk0x004dead0(p_text.m_text.Text(), p_text.m_separator, p_index);
}

// A point of a curve: first the X of the file, then the Y. The same as CUnkTimedValue of leaf_methods_three.cpp, here
// by the name that its constructor (0x004d4810) has.
struct CUnkPairOfNone {
    CUnkPairOfNone(); // sibling_shapes.cpp: -1 and -1

    int m_first;  // 0x00
    int m_second; // 0x04
};

// leaf_methods_three.cpp has the function that reads a value from it (0x004d4be0).
class CUnkValueCurve {
public:
    bool Unk0x004d4820(IniSection* p_section, const char* p_name);

    // DaviArray::Add of davi_array.h, written out here because 0x004d4820 does not match with that class (tried): there
    // the growing is a call, and in the original it is in place.
    void Add(const CUnkPairOfNone& p_point)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x0fffffff) {
                capacity = 0x0fffffff;
            }
            CUnkPairOfNone* points = static_cast<CUnkPairOfNone*>(operator new(capacity * sizeof(CUnkPairOfNone)));
            CUnkPairOfNone* to = points;
            CUnkPairOfNone* end = m_points + m_count;
            for (CUnkPairOfNone* from = m_points; from != end; from++, to++) {
                new (to) CUnkPairOfNone(*from);
            }
            operator delete(m_points);
            m_points = points;
            m_capacity = capacity;
        }
        new (m_points + m_count) CUnkPairOfNone(p_point);
        m_count++;
    }

    CUnkPairOfNone* m_points; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

// Reads the points of a curve. The section has their number, and a text with the numbers of each axis.
// FUNCTION: KNIGHTRIDER 0x004d4820
bool CUnkValueCurve::Unk0x004d4820(IniSection* p_section, const char* p_name)
{
    DaviString key;
    CUnkPairOfNone point;
    CUnkSeparatedText first;
    CUnkSeparatedText second;

    key = DaviString::Format("Nr%sCtrlPoints", p_name);
    IniEntry* entry = p_section->FindEntry(key.Text());
    if (!entry) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
            "Could not find setting %s in section %s", key.Text(), p_section->m_name.Text());
        return false;
    }
    int count = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt();

    key = DaviString::Format("X%sCtrlPoints", p_name);
    entry = p_section->FindEntry(key.Text());
    if (!entry) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
            "Could not find setting %s in section %s", key.Text(), p_section->m_name.Text());
        return false;
    }
    first.m_text = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850();
    if (CountParts(first) != count) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
            "Number of XCtrl points (%d) differ from needed ctrl points (%d)", CountParts(first), count);
        return false;
    }

    key = DaviString::Format("Y%sCtrlPoints", p_name);
    entry = p_section->FindEntry(key.Text());
    if (!entry) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
            "Could not find setting %s in section %s", key.Text(), p_section->m_name.Text());
        return false;
    }
    second.m_text = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850();
    if (CountParts(second) != count) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
            "Number of YCtrl points (%d) differ from needed ctrl points (%d)", CountParts(second), count);
        return false;
    }

    for (int i = 0; i < count; i++) {
        point.m_first = Part(first, i);
        point.m_second = Part(second, i);
        Add(point);
    }
    return true;
}

// What one layer does in one gear; 0xd8 bytes, as 0x004d5480 steps through a row of them. voice_curve_sampling.cpp
// samples the curves; there the members are rows.
class CUnkVoiceCurves {
public:
    bool Unk0x004d4d30(CDaviIniFile* p_file, int p_layer, int p_gear, bool p_effects);

    CUnkValueCurve m_volumeUp;        // 0x00
    CUnkValueCurve m_volumeDown;      // 0x0c
    CUnkValueCurve m_pitchUp;         // 0x18
    CUnkValueCurve m_pitchDown;       // 0x24
    // From here on only when the last argument of 0x004d4d30 asks for it. Its only direct caller, 0x004d5480, never
    // does: it clears the byte at 0x0c of the layer and passes that.
    CUnkValueCurve m_cutOffFreqUp;    // 0x30
    CUnkValueCurve m_cutOffFreqDown;  // 0x3c
    CUnkValueCurve m_resonanceUp;     // 0x48
    CUnkValueCurve m_resonanceDown;   // 0x54
    CUnkValueCurve m_distortionUp;    // 0x60
    CUnkValueCurve m_distortionDown;  // 0x6c
    CUnkValueCurve m_mixLowPassUp;    // 0x78
    CUnkValueCurve m_mixLowPassDown;  // 0x84
    CUnkValueCurve m_mixBandPassUp;   // 0x90
    CUnkValueCurve m_mixBandPassDown; // 0x9c
    CUnkValueCurve m_mixOriginalUp;   // 0xa8
    CUnkValueCurve m_mixOriginalDown; // 0xb4
    int m_popsBorder;                 // 0xc0
    int m_popsBorderRand;             // 0xc4: 256 for 0 in the file, 0 for 100
    int m_popsBorderAmount;           // 0xc8: 100 less the number in the file
    int m_popsDescendRand;            // 0xcc: as 0xc4
    int m_popsDescendAmount;          // 0xd0: as 0xc8
    int m_cutOffFreqRandomness;       // 0xd4
};

// Gives false, with a text that says what is missing, as soon as something is not there.
// FUNCTION: KNIGHTRIDER 0x004d4d30
bool CUnkVoiceCurves::Unk0x004d4d30(CDaviIniFile* p_file, int p_layer, int p_gear, bool p_effects)
{
    DaviString name = DaviString::Format("Layer%d_Gear%d", p_layer, p_gear);
    IniSection* section = p_file->FindSection(name.Text());
    if (!section) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
            "Could not find section %s in file %s", name.Text(), p_file->Name().Text());
        return false;
    }
    if (!m_volumeUp.Unk0x004d4820(section, "VolumeUp")) {
        return false;
    }
    if (!m_volumeDown.Unk0x004d4820(section, "VolumeDown")) {
        return false;
    }
    if (!m_pitchUp.Unk0x004d4820(section, "PitchUp")) {
        return false;
    }
    if (!m_pitchDown.Unk0x004d4820(section, "PitchDown")) {
        return false;
    }
    if (p_effects) {
        if (!m_cutOffFreqUp.Unk0x004d4820(section, "CutOffFreqUp")) {
            return false;
        }
        if (!m_cutOffFreqDown.Unk0x004d4820(section, "CutOffFreqDown")) {
            return false;
        }
        if (!m_resonanceUp.Unk0x004d4820(section, "ResonanceUp")) {
            return false;
        }
        if (!m_resonanceDown.Unk0x004d4820(section, "ResonanceDown")) {
            return false;
        }
        if (!m_distortionUp.Unk0x004d4820(section, "DistortionUp")) {
            return false;
        }
        if (!m_distortionDown.Unk0x004d4820(section, "DistortionDown")) {
            return false;
        }
        if (!m_mixLowPassUp.Unk0x004d4820(section, "MixLowPassUp")) {
            return false;
        }
        if (!m_mixLowPassDown.Unk0x004d4820(section, "MixLowPassDown")) {
            return false;
        }
        if (!m_mixBandPassUp.Unk0x004d4820(section, "MixBandPassUp")) {
            return false;
        }
        if (!m_mixBandPassDown.Unk0x004d4820(section, "MixBandPassDown")) {
            return false;
        }
        if (!m_mixOriginalUp.Unk0x004d4820(section, "MixOriginalUp")) {
            return false;
        }
        if (!m_mixOriginalDown.Unk0x004d4820(section, "MixOriginalDown")) {
            return false;
        }

        IniEntry* entry = section->FindEntry("RpmPopsBorder");
        if (!entry) {
            CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
                "Could not find setting %s in section %s", "RpmPopsBorder", section->m_name.Text());
            return false;
        }
        m_popsBorder = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt();

        entry = section->FindEntry("RpmPopsBorderRand");
        if (!entry) {
            CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
                "Could not find setting %s in section %s", "RpmPopsBorderRand", section->m_name.Text());
            return false;
        }
        m_popsBorderRand = (100 - reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt()) * 256 / 100;

        entry = section->FindEntry("RpmPopsBorderAmount");
        if (!entry) {
            CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
                "Could not find setting %s in section %s", "RpmPopsBorderAmount", section->m_name.Text());
            return false;
        }
        m_popsBorderAmount = 100 - reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt();

        entry = section->FindEntry("RpmPopsDescendRand");
        if (!entry) {
            CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
                "Could not find setting %s in section %s", "RpmPopsDescendRand", section->m_name.Text());
            return false;
        }
        m_popsDescendRand = (100 - reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt()) * 256 / 100;

        entry = section->FindEntry("RpmPopsDescendAmount");
        if (!entry) {
            CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
                "Could not find setting %s in section %s", "RpmPopsDescendAmount", section->m_name.Text());
            return false;
        }
        m_popsDescendAmount = 100 - reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt();

        entry = section->FindEntry("CutOffFreqRandomness");
        if (!entry) {
            CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
                "Could not find setting %s in section %s", "CutOffFreqRandomness", section->m_name.Text());
            return false;
        }
        m_cutOffFreqRandomness = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt();
    }
    return true;
}
