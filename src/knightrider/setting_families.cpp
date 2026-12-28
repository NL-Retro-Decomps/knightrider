// Small families of methods. The names are ours.

#include "byte_list.h"

class CUnk0x00492400 {
public:
    void Select(char p_index);

    char m_unk0x00[0xe8];
    CUnkByteList m_list; // 0xe8
};

class CUnk0x00492470 {
public:
    void Select(char p_index);

    char m_unk0x00[0x148];
    CUnkByteList m_list; // 0x148
};

class CUnk0x00496240 {
public:
    void Select(char p_index);

    char m_unk0x00[0x3cc];
    CUnkByteList m_list; // 0x3cc
};

// FUNCTION: KNIGHTRIDER 0x00492400
void CUnk0x00492400::Select(char p_index)
{
    m_list.Select(p_index);
}

// FUNCTION: KNIGHTRIDER 0x00492470
void CUnk0x00492470::Select(char p_index)
{
    m_list.Select(p_index);
}

// FUNCTION: KNIGHTRIDER 0x00496240
void CUnk0x00496240::Select(char p_index)
{
    m_list.Select(p_index);
}

// Objects that load themselves when a visitor has something for them. Each kind asks in its own way.
class CUnkSettings;

class CUnkSettingsVisitor {
public:
    virtual bool HasActionBindings(CUnkSettings* p_settings); // vtable+0x00
    virtual bool HasHighscores(CUnkSettings* p_settings);     // vtable+0x04
    virtual bool HasCampaigns(CUnkSettings* p_settings);      // vtable+0x08
    virtual bool HasSecrets(CUnkSettings* p_settings);        // vtable+0x0c
    virtual bool HasGeneralOptions(CUnkSettings* p_settings); // vtable+0x10
};

class CUnkSettings {
public:
    virtual bool Load(CUnkSettingsVisitor* p_visitor); // vtable+0x00

    bool Unk0x00530e00(CUnkSettingsVisitor* p_visitor);
    bool Unk0x005312d0(CUnkSettingsVisitor* p_visitor);
    bool Unk0x00531620(CUnkSettingsVisitor* p_visitor);
    bool Unk0x00531eb0(CUnkSettingsVisitor* p_visitor);
    bool Unk0x00532340(CUnkSettingsVisitor* p_visitor);
};

// FUNCTION: KNIGHTRIDER 0x00530e00
bool CUnkSettings::Unk0x00530e00(CUnkSettingsVisitor* p_visitor)
{
    if (p_visitor->HasCampaigns(this)) {
        return Load(p_visitor);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x005312d0
bool CUnkSettings::Unk0x005312d0(CUnkSettingsVisitor* p_visitor)
{
    if (p_visitor->HasActionBindings(this)) {
        return Load(p_visitor);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x00531620
bool CUnkSettings::Unk0x00531620(CUnkSettingsVisitor* p_visitor)
{
    if (p_visitor->HasGeneralOptions(this)) {
        return Load(p_visitor);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x00531eb0
bool CUnkSettings::Unk0x00531eb0(CUnkSettingsVisitor* p_visitor)
{
    if (p_visitor->HasHighscores(this)) {
        return Load(p_visitor);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x00532340
bool CUnkSettings::Unk0x00532340(CUnkSettingsVisitor* p_visitor)
{
    if (p_visitor->HasSecrets(this)) {
        return Load(p_visitor);
    }
    return false;
}
