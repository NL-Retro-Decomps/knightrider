// Says for every item of a row whether KITT is near enough to see it. CKittVehicle and the Davi names are the game's
// (from its RTTI), the others are ours. That the distance grows with the level of the mission is LIKELY.

#include <math.h>

#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class DaviString;

struct CUnkVector {
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}
    CUnkVector operator-(const CUnkVector& p) const { return CUnkVector(m_x - p.m_x, m_y - p.m_y, m_z - p.m_z); }
    float Length() const { return (float) sqrt(m_x * m_x + m_y * m_y + m_z * m_z); }
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkSeenNode {
    char m_unk0x00[0x84];
    CUnkVector m_place;
};

class CKittVehicle {
public:
    CUnkSeenNode* Node() const { return m_loaded ? m_node : 0; }
    char m_unk0x00[0x94];
    bool m_loaded;
    CUnkSeenNode* m_node;
};

class CUnkGameRoot;

class CUnkKittFinder {
public:
    CKittVehicle* Unk0x0041d890(CUnkGameRoot* p_root);
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0();
};

class CUnkMissionData : public CDaviRC {
public:
    char m_unk0x08[0x18];
    CUnk0x00530cd0* m_level;
};

class CUnkMissionRef : public CDaviRCPtr<CUnkMissionData> {
};

class CUnk0x0043fc80 {
public:
    CUnkMissionRef Unk0x0043fc80(int p_id);
};

class CDaviSettingInfo {
public:
    int Mission() const { return m_mission; }
    void Unk0x004b9a60(const DaviString& p_help);
    int m_unk0x00[2];
    CKittVehicle* m_object;
    int m_unk0x0c[3];
    int m_mission;
    int m_unk0x1c[2];
    bool m_shown;
};

struct CUnkSightSettings {
    char m_unk0x00[0x28];
    float m_perLevel;
};

struct CUnkSightOwner {
    char m_unk0x00[0x60];
    CUnkSightSettings* m_settings;
};

struct CUnkCampaign {
    CUnk0x0043fc80* Missions() const { return m_missions; }
    char m_unk0x00[0x24];
    CUnk0x0043fc80* m_missions;
};

struct CUnkSightGame {
    char m_unk0x00[0x3ac];
    char* m_campaign;
};

struct CUnkSightRoot {
    int m_unk0x00[2];
    CUnkSightGame* m_game;
    CUnkSightOwner* m_owner;
};

class CUnkSightRow {
public:
    void Unk0x0041d750(CUnkSightRoot* p_root);
    int m_unk0x00[2];
    CDaviSettingInfo** m_items;
    int m_count;
};

// A sight below nothing reaches everything.
// FUNCTION: KNIGHTRIDER 0x0041d750
void CUnkSightRow::Unk0x0041d750(CUnkSightRoot* p_root)
{
    CUnkCampaign* campaign = reinterpret_cast<CUnkCampaign*>(p_root->m_game->m_campaign + 8);
    for (int i = 0; i < m_count; i++) {
        CUnkSeenNode* kitt = reinterpret_cast<CUnkKittFinder*>(this)
                                 ->Unk0x0041d890(reinterpret_cast<CUnkGameRoot*>(p_root))->Node();
        CDaviSettingInfo* item = m_items[i];
        float distance = (item->m_object->Node()->m_place - kitt->m_place).Length();
        CUnkMissionData* mission = campaign->Missions()->Unk0x0043fc80(item->Mission()).Get();
        float sight = mission->m_level->Unk0x00530cd0() * p_root->m_owner->m_settings->m_perLevel;
        item->m_shown = sight < 0.0f || distance < sight;
        item->Unk0x004b9a60(reinterpret_cast<const DaviString&>(*p_root));
    }
}
