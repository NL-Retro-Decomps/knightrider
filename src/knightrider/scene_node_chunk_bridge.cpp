// Making a bridge between chunks from a node of the scene. CDaviChunkBridge is the game's name (from its RTTI), and the
// texts of the settings are the program's; the other names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default);
DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of a node
DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp: the text a node carries

extern const char g_unk0x00610d8c[]; // the empty text, of sound_and_pad_settings.cpp

class CUnkWalkedNode;

// What scene_node_walks.cpp collects: it knows the bridge by this name.
class CUnkRowObject;

// One step more than the call itself: the argument is then taken as the original does.
inline DaviString TextOf(CUnkWalkedNode* p_node)
{
    return Unk0x0048df10(p_node);
}

struct CUnkChunkRange {
    CUnkChunkRange(int p_from, int p_to) : m_from(p_from), m_to(p_to) {}

    int m_from; // 0x00: "From"
    int m_to;   // 0x04: "To"
};

// The row with its growing in place.
class CUnkChunkRanges {
public:
    CUnkChunkRanges() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkChunkRanges()
    {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    __forceinline void Reserve(int p_capacity)
    {
        CUnkChunkRange* items = (CUnkChunkRange*) operator new(p_capacity * sizeof(CUnkChunkRange));
        CUnkChunkRange* to = items;
        CUnkChunkRange* end = m_items + m_count;
        for (CUnkChunkRange* from = m_items; from != end; from++) {
            new (to) CUnkChunkRange(*from);
            to++;
        }
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }
    __forceinline void Add(const CUnkChunkRange& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0xfffffff) {
                capacity = 0xfffffff;
            }
            Reserve(capacity);
        }
        new (m_items + m_count) CUnkChunkRange(p_item);
        m_count++;
    }

    CUnkChunkRange* m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

// The base is CDaviRC in the program (RTTI). With the one of davi_rc.h the compiler calls a base constructor that the
// original does not call here, so its count is written out.
// Its table has the deleting destructor of CChunkColorList, 0x004aa530, which member_constructors2.cpp annotates.
// VTABLE: KNIGHTRIDER 0x006129c4
class CDaviChunkBridge : public CDaviObjectVirtual {
public:
    CDaviChunkBridge() : m_refs(0) {}

    int m_refs;               // 0x04
    CUnkChunkRanges m_ranges; // 0x08
};

CUnkRowObject* Unk0x004aa2e0(CUnkWalkedNode* p_node);

// For a node of the type "ChunkBridge" it makes the bridge, with a range from each of the sections "Range0" to "Range99"
// that the text of the node has. Any other node gives nothing. The original expects "From" and "To" in every such section.
// FUNCTION: KNIGHTRIDER 0x004aa2e0
CUnkRowObject* Unk0x004aa2e0(CUnkWalkedNode* p_node)
{
    DaviString type = Unk0x0048e3d0(p_node, "General", "Type", g_unk0x00610d8c);
    if (strcmp(type.Text(), "ChunkBridge") == 0) {
        CDaviIniFakeFile file(Unk0x0048dda0(p_node), TextOf(p_node));
        CDaviChunkBridge* bridge = new CDaviChunkBridge;
        for (int i = 0; i < 100; i++) {
            DaviString name = DaviString::Format("Range%d", i);
            IniSection* section = file.FindSection(name.Text());
            if (section) {
                CDaviSettingInfo* from = reinterpret_cast<CDaviSettingInfo*>(section->FindEntry("From"));
                CDaviSettingInfo* to = reinterpret_cast<CDaviSettingInfo*>(section->FindEntry("To"));
                CUnkChunkRange range(from->Unk0x004dd850().ToInt(), to->Unk0x004dd850().ToInt());
                bridge->m_ranges.Add(range);
            }
        }
        return reinterpret_cast<CUnkRowObject*>(bridge);
    }
    return 0;
}
