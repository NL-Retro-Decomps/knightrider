// Reading one value of the physics data of a vehicle from its settings. CPhysicsDataElement and CPhysicsDataSet are the
// game's names (from its RTTI and its texts), the other names are ours.

#include "davi_setting.h"
#include "davi_string.h"

#include <stdio.h>

template <class T>
class DaviArray;

class CDaviIniFile;

// The linker kept this copy for all rows of pointers.
template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item); // 0x00517fb0, row_appends.cpp

    CDaviIniFile** m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

// One value: the group and the key under which the settings have it. batched_deleting_destructors.cpp has the
// deleting destructor.
class CPhysicsDataElement {
public:
    CPhysicsDataElement() : m_unk0x04(0), m_value(0.0f) {}
    virtual ~CPhysicsDataElement() {}

    DaviString Group() const { return m_group; }
    DaviString Key() const { return m_key; }
    int Unk0x10() const { return m_unk0x10; }
    float Value() const { return m_value; }
    void SetGroup(const DaviString& p_group) { m_group = p_group; }
    void SetKey(const DaviString& p_key) { m_key = p_key; }
    void SetUnk0x10(int p_value) { m_unk0x10 = p_value; }
    void SetValue(float p_value) { m_value = p_value; }

    int m_unk0x04;
    DaviString m_group; // 0x08
    DaviString m_key;   // 0x0c
    int m_unk0x10;
    float m_value; // 0x14
};

// A row of values. 0x004c29c0 makes one of 0x1c bytes and fills it with the function below; the lookup in
// named_pair_lookup.cpp goes through the same row (STRONGLY SUPPORTED by the two names at 0x08 and 0x0c of an item).
class CUnkValueTable {
public:
    // Adds a copy, in which 0x04 stays 0: the original does not copy that member either. 0x004c36e0 prints it in the
    // log, between the two names. Found by trying: written out in 0x004c3480 itself, the copy gets another place on the
    // stack.
    void Add(const CPhysicsDataElement& p_element)
    {
        CPhysicsDataElement* copy = new CPhysicsDataElement;
        copy->SetGroup(p_element.Group());
        copy->SetKey(p_element.Key());
        copy->SetUnk0x10(p_element.Unk0x10());
        copy->SetValue(p_element.Value());
        m_elements.Add(reinterpret_cast<CDaviIniFile* const&>(copy));
        m_added++;
    }

    bool m_unk0x00;
    DaviArray<CDaviIniFile*> m_elements; // 0x04
    DaviString m_name;                   // 0x10
    int m_added;                         // 0x14
    DaviString m_unk0x18;
};

extern const bool g_unk0x0065ad65;

// The one of level_node_and_log_methods.cpp.
class CUnkLogFile {
public:
    void Unk0x004c51a0(const DaviString& p_line);

    void SetPath(const DaviString& p_path)
    {
        if (g_unk0x0065ad65 && p_path != m_path) {
            if (m_file) {
                fclose(m_file);
                m_file = 0;
            }
            m_path = p_path;
            m_file = 0;
            m_enabled = true;
            m_unk0x08 = 0;
        }
    }

    DaviString m_path; // 0x00
    FILE* m_file;      // 0x04
    int m_unk0x08;
    bool m_enabled; // 0x0c
};

// LIKELY the game's CPhysicsDataSet: physics_value_lookup.cpp has the reason.
class CUnkPhysicsSet {
public:
    bool Unk0x004c3480(CUnkValueTable* p_table, CDaviSettingList* p_settings, const DaviString& p_group,
                       const DaviString& p_key);

    char m_unk0x00[0x114];
    DaviString m_name; // 0x114
    CUnkLogFile m_log; // 0x118
};

// Reads a value, notes it in the log and adds it to the table. The default is "0".
// FUNCTION: KNIGHTRIDER 0x004c3480
bool CUnkPhysicsSet::Unk0x004c3480(CUnkValueTable* p_table, CDaviSettingList* p_settings, const DaviString& p_group,
                                   const DaviString& p_key)
{
    CPhysicsDataElement element;
    CDaviSettingCategory* category = p_settings->Unk0x004dc210(p_group.Text());
    CDaviSettingInfo* info = category->Unk0x004dca10(p_key.Text(), "0");
    element.m_unk0x04 = 0; // again, after the constructor: the original stores it twice (0x004c348f, 0x004c34e0)
    element.SetGroup(p_group);
    element.SetKey(p_key);
    element.SetUnk0x10(0);
    element.SetValue(info->Unk0x004dd850().ToFloat());
    DaviString line = DaviString::Format("Loading [%s], %s, %f", element.Group().Text(), element.Key().Text(),
                                         element.Value());
    m_log.SetPath(DaviString::Format("PhysicsDebug\\%s_out.txt", m_name.Text()));
    m_log.Unk0x004c51a0(line);
    p_table->Add(element);
    return true;
}
