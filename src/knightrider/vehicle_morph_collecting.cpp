// Collects the regions of a vehicle that morph, which the settings of its nodes declare. CDaviIniFakeFile is the
// game's name (from its RTTI) and the words of the settings are the game's too; NiNode is the engine's, and the other
// names are ours.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"
#include "vehicle_morph_part.h"

extern int g_unk0x0065cdb0; // the type NiNode, of name_links.cpp

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp: the object of a counted pointer
};

class CLeaf0x00503070 {
public:
    int Unk0x00503070(int p_unk); // leaf_getters_50.cpp: a child
};

class CUnk0x004dd880 {
public:
    float Unk0x004dd880(int p_unk); // small_families.cpp: one of the numbers of a setting
};

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node
DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp: its text

// One step more than the call itself: the argument is then taken as the original does.
inline DaviString TextOf(NiNode* p_node)
{
    return Unk0x0048df10(p_node);
}

struct CUnkTriple0x005137a0 {
    CUnkTriple0x005137a0(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

// A region; the names of the members are those of leaf_constructors_targets.cpp.
struct CUnkRecord0x005137a0 {
    CUnkRecord0x005137a0(const CUnkTriple0x005137a0& p_place, const DaviString& p_name, int p_kind, int p_value);

    int m_kind; // 0x00: the bits of a float, the square of how far it reaches (light_spot_strength.cpp)
    int m_unk0x04;
    DaviString m_name;            // 0x08
    CUnkTriple0x005137a0 m_place; // 0x0c
    int m_value;                  // 0x18: the number of the region
};

struct CUnkFullRecord {
    CUnkFullRecord(const CUnkFullRecord& p_other); // leaf_methods_three.cpp: the copy of a region
};

// The same record under the name that the growth of the row has in row_growth_and_walks.cpp. string_holders.cpp has it as
// CUnkSortedEntry, and light_spot_strength.cpp as CUnkLightSpot.
struct CUnkNamedEntry {
    char m_unk0x00[0x1c];
};

// Written out as a whole, so that the growth stays a call.
template <>
class DaviArray<CUnkNamedEntry> {
public:
    void Reserve(int p_capacity); // row_growth_and_walks.cpp

    void Append(const CUnkRecord0x005137a0& p_region)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (1 < m_count ? m_count : 1);
            if (capacity > 0x4924924) {
                capacity = 0x4924924;
            }
            Reserve(capacity);
        }
        new (reinterpret_cast<CUnkFullRecord*>(m_items + m_count))
            CUnkFullRecord(reinterpret_cast<const CUnkFullRecord&>(p_region));
        m_count++;
    }

private:
    CUnkNamedEntry* m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

// Adds the regions that a node declares. A node that declares none has its groups looked through in the same way.
// The order of the texts was found by searching.
// FUNCTION: KNIGHTRIDER 0x00512470
void CUnkRepeated::Unk0x00512470(CDaviRCPtr<NiNode> p_node)
{
    char general[] = "general";
    char declarer[] = "ismorphregiondeclarer";
    char regions[] = "morphregions";
    char count[] = "regioncount";
    char radius[] = "sqrradius";
    char translate[] = "translate";
    CDaviIniFakeFile file(Unk0x0048dda0(p_node.Get()), TextOf(p_node.Get()));
    if (reinterpret_cast<CDaviSettingList&>(file)
            .Unk0x004dc210(general)
            ->Unk0x004dca10(declarer, "0")
            ->Unk0x004dd850()
            .ToBool()) {
        int total = reinterpret_cast<CDaviSettingList&>(file)
                        .Unk0x004dc210(regions)
                        ->Unk0x004dca10(count, "0")
                        ->Unk0x004dd850()
                        .ToInt();
        for (int i = 0; i < total; i++) {
            DaviString name = DaviString::Format("morphregion_%d", i);
            float reach = reinterpret_cast<CDaviSettingList&>(file)
                              .Unk0x004dc210(name.Text())
                              ->Unk0x004dca10(radius, "0")
                              ->Unk0x004dd850()
                              .ToFloat();
            float x = reinterpret_cast<CUnk0x004dd880*>(
                          reinterpret_cast<CDaviSettingList&>(file).Unk0x004dc210(name.Text())->Unk0x004dca10(translate, "0")
            )->Unk0x004dd880(0);
            float y = reinterpret_cast<CUnk0x004dd880*>(
                          reinterpret_cast<CDaviSettingList&>(file).Unk0x004dc210(name.Text())->Unk0x004dca10(translate, "0")
            )->Unk0x004dd880(1);
            float z = reinterpret_cast<CUnk0x004dd880*>(
                          reinterpret_cast<CDaviSettingList&>(file).Unk0x004dc210(name.Text())->Unk0x004dca10(translate, "0")
            )->Unk0x004dd880(2);
            CUnkTriple0x005137a0 place(x, y, z);
            CUnkRecord0x005137a0 region(place, name, reinterpret_cast<int&>(reach), i);
            reinterpret_cast<DaviArray<CUnkNamedEntry>&>(m_spots).Append(region);
        }
    }
    else {
        for (unsigned int i = 0; i < p_node->m_size; i++) {
            NiNode* child = p_node->m_children[i];
            if (child && child->IsKindOf(&g_unk0x0065cdb0)) {
                Unk0x00512470(reinterpret_cast<NiNode*>(
                    reinterpret_cast<CLeaf0x00503070*>(reinterpret_cast<CUnk0x004a6b10&>(p_node).Unk0x004a6b10())
                        ->Unk0x00503070(i)
                ));
            }
        }
    }
}
