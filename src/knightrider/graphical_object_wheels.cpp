// Finding the wheels among the nodes of a graphical vehicle. All names are ours.

#include "davi_array.h"
#include "davi_string.h"
#include "graphical_object_nodes.h"
#include "ini_file.h"

DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default);
DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of a node
DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp: the text a node carries

extern const char g_unk0x00610d8c[]; // the empty text, of sound_and_pad_settings.cpp

// One step more than the call itself: the argument is then taken as the original does.
inline DaviString TextOf(CUnkGraphicalNode* p_node)
{
    return Unk0x0048df10(p_node);
}

struct CUnkSuspensionPart;
struct CUnkSuspensionState;
class CDaviSettingList;

class CUnkSuspension {
public:
    void Unk0x00507310(CUnkSuspensionPart* p_part, CDaviSettingList* p_file, const DaviString& p_name,
                       const CUnkSuspensionState* p_state, int p_unused); // suspension_reading.cpp
};

// A wheel, as its constructor (small_fills.cpp) makes it.
struct CUnkTrailStart {
    CUnkTrailStart(bool p_on);

    CDaviRCPtr<CUnkGraphicalNode> m_part; // 0x00
    char m_unk0x04[0x60 - 0x04];
};

struct CUnkPlacedRecord {
    CUnkPlacedRecord(const CUnkPlacedRecord& p_other); // leaf_methods_three.cpp

    char m_unk0x00[0x60];
};

struct CUnkPlacedEntry;

// The growth is a call to the copy in placed_record_reserve.cpp.
template <>
class DaviArray<CUnkPlacedEntry> {
public:
    void Reserve(int p_capacity);
};

struct CUnkWheelRow {
    void Add(const CUnkTrailStart& p_wheel)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1555555) {
                capacity = 0x1555555;
            }
            reinterpret_cast<DaviArray<CUnkPlacedEntry>*>(this)->Reserve(capacity);
        }
        new (m_items + m_count) CUnkPlacedRecord(reinterpret_cast<const CUnkPlacedRecord&>(p_wheel));
        m_count++;
    }

    CUnkPlacedRecord* m_items; // 0x00
    int m_count;               // 0x04
    int m_capacity;            // 0x08
};

struct CUnkWheeledType {
    char m_unk0x00[0x14];
    bool m_unk0x14;
};

class CUnkWheeledObject {
public:
    void Unk0x005041f0(CUnkGraphicalNode* p_node, bool p_attached);

    char m_unk0x00[0x08];
    bool m_unk0x08;
    char m_unk0x09[0x6c - 0x09];
    CUnkWheeledType* m_type; // 0x6c
    char m_unk0x70[0x100 - 0x70];
    CUnkWheelRow m_wheels; // 0x100
    char m_unk0x10c[0x174 - 0x10c];
    CUnkGraphicalNode* m_node; // 0x174
    char m_unk0x178[0x188 - 0x178];
    int m_unk0x188;
};

// FUNCTION: KNIGHTRIDER 0x005041f0
void CUnkWheeledObject::Unk0x005041f0(CUnkGraphicalNode* p_node, bool p_attached)
{
    DaviString type = Unk0x0048e3d0(p_node, "General", "Type", g_unk0x00610d8c);
    if (strcmpi(type.Text(), "graphicalwheel") == 0) {
        DaviString name = Unk0x0048dda0(p_node);
        CDaviIniFakeFile file(name, TextOf(p_node));
        CUnkTrailStart wheel(m_unk0x08 || m_type->m_unk0x14);
        reinterpret_cast<CUnkSuspension*>(&wheel)->Unk0x00507310(
            reinterpret_cast<CUnkSuspensionPart*>(p_node), reinterpret_cast<CDaviSettingList*>(&file), name,
            reinterpret_cast<const CUnkSuspensionState*>(&m_unk0x188),
            reinterpret_cast<int>(p_attached ? m_node : 0));
        m_wheels.Add(wheel);
    }
    else {
        for (unsigned int i = 0; i < p_node->m_size; i++) {
            CUnkGraphicalNode* group = AsGraphicalGroup(p_node->m_children[i]);
            if (group) {
                Unk0x005041f0(group, p_attached);
            }
        }
    }
}
