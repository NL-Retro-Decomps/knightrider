// Reading from a section of settings when a dedicated object fades and what it weighs. The setting names are the
// program's texts; all other names are ours.

#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

class CUnkIniLine {
public:
    DaviString Unk0x004dd820() const; // leaf_methods_three.cpp: the key
};

// The values that a modifier (record_constructors_small.cpp) has for an object. 0x0052a3f0 (small_fills.cpp) copies those
// whose bit is set to the object, which has them at 0xd4 (dedicated_object_parts.h).
// SIZE 0x18
class CUnkLampState {
public:
    int Unk0x0052a080(IniSection* p_section, int* p_given);

    bool m_removePhysics; // 0x00
    bool m_ignoreNoFade;  // 0x01
    float m_maxTime;      // 0x04
    float m_maxSinceHit;  // 0x08
    float m_delay;        // 0x0c
    float m_fadeTime;     // 0x10
    float m_mass;         // 0x14
};

struct CUnkFadeSection : public IniSection {
    int Count() const { return m_entries.Count(); }
    const CUnkIniLine* Line(int p_index) const { return reinterpret_cast<const CUnkIniLine*>(m_entries[p_index]); }
};

static inline int Compare(const DaviString& p_text, const char* p_name)
{
    return _strcmpi(p_text.Text(), p_name);
}

// Reads the values that the section has, sets a bit in p_given for each, and gives their number. "WildCard" and keys that it
// does not know do not count.
// FUNCTION: KNIGHTRIDER 0x0052a080
int CUnkLampState::Unk0x0052a080(IniSection* p_section, int* p_given)
{
    CUnkFadeSection* section = static_cast<CUnkFadeSection*>(p_section);
    int found = 0;
    for (int i = 0; i < section->Count(); i++) {
        const CUnkIniLine* line = section->Line(i);
        if (!Compare(line->Unk0x004dd820(), "WildCard")) {
            continue;
        }
        if (!Compare(line->Unk0x004dd820(), "RemovePhysicsObject")) {
            m_removePhysics = section->GetBool("RemovePhysicsObject", m_removePhysics);
            *p_given |= 1;
            found++;
        }
        else if (!Compare(line->Unk0x004dd820(), "IgnoreNoFade")) {
            m_ignoreNoFade = section->GetBool("IgnoreNoFade", m_ignoreNoFade);
            *p_given |= 2;
            found++;
        }
        else if (!Compare(line->Unk0x004dd820(), "MaxSimulationTime")) {
            m_maxTime = section->GetFloat("MaxSimulationTime", m_maxTime);
            *p_given |= 4;
            found++;
        }
        else if (!Compare(line->Unk0x004dd820(), "MaxTimeSinceFirstCollision")) {
            m_maxSinceHit = section->GetFloat("MaxTimeSinceFirstCollision", m_maxSinceHit);
            *p_given |= 8;
            found++;
        }
        else if (!Compare(line->Unk0x004dd820(), "DelayBeforeFade")) {
            m_delay = section->GetFloat("DelayBeforeFade", m_delay);
            *p_given |= 0x10;
            found++;
        }
        else if (!Compare(line->Unk0x004dd820(), "FadeTime")) {
            m_fadeTime = section->GetFloat("FadeTime", m_fadeTime);
            *p_given |= 0x20;
            found++;
        }
        else if (!Compare(line->Unk0x004dd820(), "Mass")) {
            m_mass = section->GetFloat("Mass", m_mass);
            *p_given |= 0x40;
            found++;
        }
    }
    return found;
}
