// One step of the chunks of a race: which of them show, and which lights fall on them. All names are ours.

#include "davi_rc_ptr.h"

struct IniEntry;

template <class T>
class DaviArray;

// The linker kept one copy of the emptying of a row of pointers, and it has the name of this class.
template <>
class DaviArray<IniEntry*> {
public:
    void Clear(bool p_free); // ini_file.cpp
};

class CUnkLinkedNode {
public:
    void Unk0x004a9a70(int p_unk); // small_passers.cpp: lets go of a light

    char m_unk0x00[0x28];
    bool m_lit; // 0x28
};

struct CUnkStepGroup {
    char m_unk0x00[0x08];
    CUnkLinkedNode** m_parts; // 0x08
    int m_count;              // 0x0c
};

struct CUnkStepModel {
    char m_unk0x00[0x28];
    bool m_unk0x28;
};

class CUnk0x004ad330 {
public:
    void Unk0x004ad330(); // scene_children.cpp: applies what was set

    void Show(bool p_shown)
    {
        if (m_shown != p_shown) {
            m_shown = p_shown;
            m_changed = true;
        }
    }

    char m_unk0x00[0x18];
    bool m_shown;   // 0x18
    bool m_changed; // 0x19
    char m_unk0x1a[0x4c - 0x1a];
    CUnkStepModel* m_model; // 0x4c
};

struct CUnkLitPlace;

class CUnkConeLight {
public:
    void Unk0x004b35a0(CUnkLitPlace* p_place); // chunk_lighting.cpp: lights a chunk

    char m_unk0x00[0x08];
    int m_light; // 0x08
    char m_unk0x0c[0x28 - 0x0c];
    CUnkStepGroup** m_groups; // 0x28
    int m_groupCount;         // 0x2c
};

struct CUnkStepPart {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
};

struct CUnkStepRow {
    CUnkStepPart* m_part; // 0x00
    char m_unk0x04[0x0c];
};

struct CUnkStepSettings {
    bool m_unk0x00;
    char m_unk0x01[4];
    bool m_unk0x05;
    bool m_unk0x06;
};

struct CUnkFollowedVehicle;
struct CUnkFollowState;

class CUnkRoadFollower {
public:
    void Unk0x004afcf0(const CUnkFollowedVehicle* p_vehicle, CUnkFollowState* p_state); // race_position_start.cpp
    void Unk0x004ae700(const CUnkFollowedVehicle* p_vehicle, CUnkFollowState* p_state);
};

// Not written yet; here so that the call below has its name.
#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004ae700
void CUnkRoadFollower::Unk0x004ae700(const CUnkFollowedVehicle* p_vehicle, CUnkFollowState* p_state)
{
}
#pragma auto_inline(on)

class CUnkInstances {
public:
    void Unk0x004ab340(); // small_lists.cpp
};

class CUnkDetails {
public:
    void Unk0x004ab3c0(); // small_fills.cpp
};

// An object that is passed along here and let go of at the end.
class CUnkPlayedVoice {
public:
    virtual ~CUnkPlayedVoice();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkVoiceSender {
public:
    void Unk0x004aeb30(CDaviRCPtr<CUnkPlayedVoice> p_voice, int p_unk0, int p_unk1);

    char m_unk0x00[0x08];
    CUnk0x004ad330** m_items; // 0x08
    int m_count;              // 0x0c
    char m_unk0x10[0x14 - 0x10];
    CUnkStepRow* m_rows; // 0x14
    int m_rowCount;      // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CUnkStepSettings* m_settings; // 0x2c
    char m_unk0x30[0x34 - 0x30];
    CUnkStepPart* m_root; // 0x34
    char m_unk0x38[0x48 - 0x38];
    CUnkConeLight** m_lights; // 0x48
    int m_lightCount;         // 0x4c
    char m_unk0x50[0xb7 - 0x50];
    bool m_unk0xb7;
};

// FUNCTION: KNIGHTRIDER 0x004aeb30
void CUnkVoiceSender::Unk0x004aeb30(CDaviRCPtr<CUnkPlayedVoice> p_voice, int p_unk0, int p_unk1)
{
    int i;
    for (i = 0; i < m_count; i++) {
        m_items[i]->Show(true);
        m_items[i]->m_model->m_unk0x28 = true;
    }
    for (i = 0; i < m_rowCount; i++) {
        m_rows[i].m_part->m_flags |= 1;
    }
    if (!m_unk0xb7) {
        reinterpret_cast<CUnkRoadFollower*>(this)->Unk0x004afcf0(
            reinterpret_cast<const CUnkFollowedVehicle*>(p_voice.Get()), reinterpret_cast<CUnkFollowState*>(p_unk0));
    }
    else {
        reinterpret_cast<CUnkRoadFollower*>(this)->Unk0x004ae700(
            reinterpret_cast<const CUnkFollowedVehicle*>(p_voice.Get()), reinterpret_cast<CUnkFollowState*>(p_unk0));
    }
    for (i = 0; i < m_count; i++) {
        m_items[i]->Unk0x004ad330();
    }
    if (m_settings->m_unk0x00) {
        if (m_settings->m_unk0x06) {
            m_root->m_flags |= 1;
        }
        else {
            reinterpret_cast<CUnkInstances*>(this)->Unk0x004ab340();
            if (!m_settings->m_unk0x05) {
                reinterpret_cast<CUnkDetails*>(this)->Unk0x004ab3c0();
            }
        }
    }
    int lights = m_lightCount;
    for (i = 0; i < lights; i++) {
        CUnkConeLight* light = m_lights[i];
        int groups = light->m_groupCount;
        for (int j = 0; j < groups; j++) {
            CUnkStepGroup* group = light->m_groups[j];
            int parts = group->m_count;
            for (int k = 0; k < parts; k++) {
                CUnkLinkedNode* part = group->m_parts[k];
                if (part->m_lit) {
                    part->Unk0x004a9a70(light->m_light);
                }
            }
        }
        reinterpret_cast<DaviArray<IniEntry*>*>(&light->m_groups)->Clear(false);
        int count = m_count;
        for (int n = 0; n < count; n++) {
            CUnk0x004ad330* item = m_items[n];
            if (!item->m_shown) {
                light->Unk0x004b35a0(reinterpret_cast<CUnkLitPlace*>(item));
            }
        }
    }
}
