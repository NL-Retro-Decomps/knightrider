// Options given by name, the settings of the analog controls, a scene object that is switched by name and two
// curves filled from a table. The names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_sorted_array.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

int Unk0x00484500(); // the application

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // render_options.cpp: the settings file
};

class CUnkAnalogControl {
public:
    bool Unk0x00507760();

    int m_type;            // 0x00
    float m_parameters[6]; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x00507760
bool CUnkAnalogControl::Unk0x00507760()
{
    CDaviIniFile* file = reinterpret_cast<CDaviIniFile*>(
        reinterpret_cast<CUnk0x00483ec0*>(Unk0x00484500())->Unk0x00483ec0());
    m_type = file->GetInt("General", "AnalogControlType", 1);
    DaviString section = DaviString::Format("ANALOG_CONTROL%d", m_type);
    for (int i = 0; i < 6; i++) {
        m_parameters[i] =
            file->GetFloat(section.Text(), DaviString::Format("Parameter%d", i).Text(), m_parameters[i]);
    }
    return true;
}

struct CUnkFlaggedName {
    DaviString m_name; // 0x00
    char m_flag;       // 0x04
};

class CUnk0x005323b0 {
public:
    void Unk0x005323c0(bool p_unk); // visitors.cpp
};

struct CUnkWinnerOwner {
    char m_unk0x00[0x198];
    CUnk0x005323b0 m_flags; // 0x198
};

class CUnkNamedOptions {
public:
    void Unk0x0053a450(const DaviString& p_name);
    void Unk0x0053a4f0(const DaviString& p_name);

    CUnkWinnerOwner* m_owner;                               // 0x00
    DaviSortedArray<CUnkFlaggedName, DaviString> m_entries; // 0x04
    bool m_winner;                                          // 0x1c
    bool m_power;                                           // 0x1d
    bool m_roam;                                            // 0x1e
};

// FUNCTION: KNIGHTRIDER 0x0053a450
void CUnkNamedOptions::Unk0x0053a450(const DaviString& p_name)
{
    m_entries[m_entries.IndexOf(p_name)].m_flag = true;
    if (!_strcmpi(p_name.Text(), "winner")) {
        m_winner = true;
    }
    if (!_strcmpi(p_name.Text(), "roam")) {
        m_power = true;
    }
    if (!_strcmpi(p_name.Text(), "power")) {
        m_roam = true;
    }
    m_owner->m_flags.Unk0x005323c0(m_power);
}

// FUNCTION: KNIGHTRIDER 0x0053a4f0
void CUnkNamedOptions::Unk0x0053a4f0(const DaviString& p_name)
{
    m_entries[m_entries.IndexOf(p_name)].m_flag = false;
    if (!_strcmpi(p_name.Text(), "winner")) {
        m_winner = false;
    }
    if (!_strcmpi(p_name.Text(), "roam")) {
        m_power = false;
    }
    if (!_strcmpi(p_name.Text(), "power")) {
        m_roam = false;
    }
    m_owner->m_flags.Unk0x005323c0(m_power);
}

class CDaviGameObject {
public:
    void Unk0x004b7570(void* p_from, const DaviString& p_text); // scene_children.cpp
};

class CUnk0x0052d740 {
public:
    void Unk0x0052d740();
};

struct CUnkScriptTrack {
    void Unk0x0052d750();
};

class CUnkSwitchedObject : public CDaviGameObject {
public:
    void Unk0x0052d790(void* p_from, const DaviString& p_text);

    char m_unk0x00[0xd0];
    bool m_locked; // 0xd0
};

// FUNCTION: KNIGHTRIDER 0x0052d790
void CUnkSwitchedObject::Unk0x0052d790(void* p_from, const DaviString& p_text)
{
    if (!m_locked) {
        if (!_strcmpi(p_text.Text(), "on") || !_strcmpi(p_text.Text(), "toggle")) {
            reinterpret_cast<CUnk0x0052d740*>(this)->Unk0x0052d740();
        }
    }
    else {
        if (!_strcmpi(p_text.Text(), "off") || !_strcmpi(p_text.Text(), "toggle")) {
            reinterpret_cast<CUnkScriptTrack*>(this)->Unk0x0052d750();
        }
    }
    Unk0x004b7570(p_from, p_text);
}

static const float c_timeScale = 2.0f;

class CUnkSixSet {
public:
    void Unk0x004dece0(int p_a, int p_b, int p_c, int p_d, int p_e, int p_f);
};

class CUnkCurve {
public:
    void Unk0x004df0c0(float p_time, float p_value);
    void Unk0x004dee20();

    char m_unk0x00[0x3c];
};

struct CUnkCurveKey {
    float m_time;
    float m_value;
};

struct CUnkCurveTable {
    char m_unk0x00[0x4f4];
    CUnkCurveKey m_first[10];  // 0x4f4
    CUnkCurveKey m_second[10]; // 0x544
};

class CUnkCurvePair {
public:
    void Unk0x004cdb50(const CUnkCurveTable* p_table);

    char m_unk0x00[0x200];
    CUnkCurve m_first;  // 0x200
    CUnkCurve m_second; // 0x23c
};


// Does not match yet: the original uses the shared constant 2.0 for the scale.
// FUNCTION: KNIGHTRIDER 0x004cdb50
void CUnkCurvePair::Unk0x004cdb50(const CUnkCurveTable* p_table)
{
    for (int i = 0; i < 10; i++) {
        m_first.Unk0x004df0c0(p_table->m_first[i].m_time * c_timeScale, p_table->m_first[i].m_value);
        m_second.Unk0x004df0c0(p_table->m_second[i].m_time * c_timeScale, p_table->m_second[i].m_value);
    }
    m_first.Unk0x004dee20();
    m_second.Unk0x004dee20();
    reinterpret_cast<CUnkSixSet*>(&m_first)->Unk0x004dece0(
        0, *reinterpret_cast<const int*>(&c_timeScale), 0, 0x3f800000, 1, 1);
    reinterpret_cast<CUnkSixSet*>(&m_second)->Unk0x004dece0(
        0, *reinterpret_cast<const int*>(&c_timeScale), 0, 0x3f800000, 1, 1);
}
