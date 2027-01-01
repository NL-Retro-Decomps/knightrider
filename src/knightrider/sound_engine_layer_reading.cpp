// Reading one layer of the sound of an engine: the section "Layer%d" of the ini file and the curves of each gear. All names
// are ours. CUnkFilterItem is the layer, by the name that it has in constructors_with_steps.cpp. The same class is
// CUnkVoiceSet in voice_list_copy.cpp, CUnkListedSound in voice_controls.cpp and CUnkSoundStarter in sound_bank_users.cpp.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

// What went wrong the last time; static_members_4d5bb0.cpp defines it.
struct CUnkStatics0x004d5bb0 {
    static DaviString s_unk0x0065b5f0;
};

class CUnkSixteenRows {
public:
    ~CUnkSixteenRows(); // sixteen_rows_destructor.cpp
};

// What the layer does in one gear; 0xd8 bytes. sound_layer_reading.cpp describes the members, and
// voice_curve_sampling.cpp and constructors_with_steps.cpp have this class too. Its constructor, copy and destructor have
// a name of their own in the files that define them.
class CUnkVoiceCurves {
public:
    bool Unk0x004d4d30(CDaviIniFile* p_file, int p_layer, int p_gear, bool p_effects); // sound_layer_reading.cpp

    ~CUnkVoiceCurves() { reinterpret_cast<CUnkSixteenRows*>(this)->~CUnkSixteenRows(); }

    char m_unk0x00[0xd8];
};

class CUnkSixteenRowsStart {
public:
    CUnkSixteenRowsStart(); // sixteen_rows_constructor.cpp

    DaviArray<IniEntry*> m_rows0;  // 0x00
    DaviArray<IniEntry*> m_rows1;  // 0x0c
    DaviArray<IniEntry*> m_rows2;  // 0x18
    DaviArray<IniEntry*> m_rows3;  // 0x24
    DaviArray<IniEntry*> m_rows4;  // 0x30
    DaviArray<IniEntry*> m_rows5;  // 0x3c
    DaviArray<IniEntry*> m_rows6;  // 0x48
    DaviArray<IniEntry*> m_rows7;  // 0x54
    DaviArray<IniEntry*> m_rows8;  // 0x60
    DaviArray<IniEntry*> m_rows9;  // 0x6c
    DaviArray<IniEntry*> m_rows10; // 0x78
    DaviArray<IniEntry*> m_rows11; // 0x84
    DaviArray<IniEntry*> m_rows12; // 0x90
    DaviArray<IniEntry*> m_rows13; // 0x9c
    DaviArray<IniEntry*> m_rows14; // 0xa8
    DaviArray<IniEntry*> m_rows15; // 0xb4
    int m_unk0xc0[6];              // 0xc0
};

class CUnkVoiceItem {
public:
    CUnkVoiceItem(const CUnkVoiceItem& p_other); // voice_list_copy.cpp

    char m_unk0x00[0xd8];
};

class CUnkMovedItem;
CUnkMovedItem* Unk0x004d67d0(CUnkMovedItem* p_first, CUnkMovedItem* p_last, CUnkMovedItem* p_target); // voice_list_copy.cpp

// As DaviArray, with everything put in place. CUnkVoiceCurves, CUnkVoiceItem and CUnkMovedItem are one class under three
// names, those of the files that define its functions, as are CUnkSixteenRows and CUnkSixteenRowsStart for its destructor
// and constructor. The casts of items only go from one of these names to another.
class CUnkCurveRow : public DaviArray<CUnkVoiceCurves> {
public:
    int NextCapacity() const
    {
        int capacity = m_count + (m_count > 1 ? m_count : 1);
        if (capacity > 0x97b425) {
            capacity = 0x97b425;
        }
        return capacity;
    }

    // Found by trying: without __forceinline the compiler makes a call of this.
    __forceinline void Reserve(int p_capacity)
    {
        CUnkVoiceCurves* items = static_cast<CUnkVoiceCurves*>(operator new(p_capacity * sizeof(CUnkVoiceCurves)));
        Unk0x004d67d0(reinterpret_cast<CUnkMovedItem*>(m_items), reinterpret_cast<CUnkMovedItem*>(m_items + m_count),
                      reinterpret_cast<CUnkMovedItem*>(items));
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }

    void Add(const CUnkSixteenRowsStart& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity());
        }
        new (m_items + m_count) CUnkVoiceItem(reinterpret_cast<const CUnkVoiceItem&>(p_item));
        m_count++;
    }
};

class CUnkSoundStarter {
public:
    bool Unk0x004d5390(
        const DaviString& p_pcm, const DaviString& p_vag, int p_effects, bool p_flat, void** p_owner); // sound_bank_users.cpp
};

// p_effects is a bool: 0x004d5862 pushes it with only its low byte filled, and it ends as a byte, in 0x004d3740.
// sound_bank_users.cpp has an int for it, which can only change together with the declarations of 0x004d2b60, to which
// 0x004d5390 passes it on.
typedef bool (CUnkSoundStarter::*CUnkSoundStart)(
    const DaviString& p_pcm, const DaviString& p_vag, bool p_effects, bool p_flat, void** p_owner);

class CUnkListedSound {
public:
    void Unk0x004d5430(bool p_on); // voice_controls.cpp
};

class CUnkFilterItem {
public:
    bool Unk0x004d5480(CDaviIniFile* p_file, int p_layer, int p_gears, bool p_again, bool p_flat, void** p_owner);

    CUnkCurveRow m_curves; // 0x00: one for each gear
    // 0x0c: with the curves of the effects (0x004d4d30), and the PCM sound. It is m_spatial in constructors_with_steps.cpp.
    bool m_effects;
    DaviString m_soundPcm; // 0x10
    DaviString m_soundVag; // 0x14
    int m_sound;           // 0x18
    bool m_ready;          // 0x1c: the key "Enabled"
};

// Gives false, with a text that says what is missing, as soon as something is not there. With p_again the curves are
// read anew and the layer keeps its sound, also when the file now names another one. 0x004d5430 then stops that sound if
// the layer is not enabled; if it is, it starts the sound again if it had been started and no longer plays.
// With p_flat the sound has no place in the world (0x004d5390).
// FUNCTION: KNIGHTRIDER 0x004d5480
bool CUnkFilterItem::Unk0x004d5480(
    CDaviIniFile* p_file, int p_layer, int p_gears, bool p_again, bool p_flat, void** p_owner)
{
    DaviString name = DaviString::Format("Layer%d", p_layer);
    IniSection* section = p_file->FindSection(name.Text());
    if (!section) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 =
            DaviString::Format("Could not find section %s in file %s", name.Text(), p_file->Name().Text());
        return false;
    }

    // As in the original, which tests p_flat here and does the same for both. So the effects are never used.
    if (p_flat) {
        m_effects = false;
    }
    else {
        m_effects = false;
    }

    IniEntry* entry = section->FindEntry("SoundNamePCM");
    if (!entry) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
            "Could not find setting %s in section %s", "SoundNamePCM", section->m_name.Text());
        return false;
    }
    m_soundPcm = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850();

    entry = section->FindEntry("SoundNameVAG");
    if (!entry) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
            "Could not find setting %s in section %s", "SoundNameVAG", section->m_name.Text());
        return false;
    }
    m_soundVag = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850();

    entry = section->FindEntry("Enabled");
    if (!entry) {
        CUnkStatics0x004d5bb0::s_unk0x0065b5f0 = DaviString::Format(
            "Could not find setting %s in section %s", "Enabled", section->m_name.Text());
        return false;
    }
    m_ready = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToBool();

    if (p_again) {
        m_curves.Clear(true);
    }
    for (int i = 0; i < p_gears; i++) {
        m_curves.Add(CUnkSixteenRowsStart());
        if (!m_curves[m_curves.Count() - 1].Unk0x004d4d30(p_file, p_layer, i, m_effects)) {
            return false;
        }
    }

    if (!p_again) {
        if (!(reinterpret_cast<CUnkSoundStarter*>(this)->*
              reinterpret_cast<CUnkSoundStart>(&CUnkSoundStarter::Unk0x004d5390))(
                m_soundPcm, m_soundVag, m_effects, p_flat, p_owner)) {
            return false;
        }
    }
    else {
        reinterpret_cast<CUnkListedSound*>(this)->Unk0x004d5430(m_ready);
    }
    return true;
}
