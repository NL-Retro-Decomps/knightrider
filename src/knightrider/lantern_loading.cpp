// Loading of one lantern from the settings. CGOLantern and CGOLanternType are the game's names (from its RTTI);
// the other names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "ini_file.h"
#include "davi_setting.h"

// What the lantern's owner pointer counts; its release does not mark the count.
class CUnkLanternOwner {
public:
    virtual ~CUnkLanternOwner();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkLanternPoint {
    CUnkLanternPoint(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
};

struct CUnkBlock12;
CUnkBlock12* Unk0x00490790(const CUnkBlock12* p_first, const CUnkBlock12* p_last, CUnkBlock12* p_to);

// The points of a lantern: a growing row that the original puts in place.
struct CUnkLanternPoints {
    __forceinline void Add(const CUnkLanternPoint& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (1 < m_count ? m_count : 1);
            if (capacity > 0x0aaaaaaa) {
                capacity = 0x0aaaaaaa;
            }
            CUnkLanternPoint* items = (CUnkLanternPoint*) operator new(capacity * sizeof(CUnkLanternPoint));
            Unk0x00490790(
                reinterpret_cast<const CUnkBlock12*>(m_items),
                reinterpret_cast<const CUnkBlock12*>(m_items + m_count),
                reinterpret_cast<CUnkBlock12*>(items)
            );
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkLanternPoint(p_item);
        m_count++;
    }

    CUnkLanternPoint* m_items; // 0x00
    int m_count;               // 0x04
    int m_capacity;            // 0x08
};

class CGOLantern : public CDaviRC {
public:
    CGOLantern(CDaviRC* p_owner, float p_viewingDistance);

    CUnkLanternPoints m_points;            // 0x08
    char m_unk0x14[0x18];
};

class CDaviGameState : public CDaviRC {};
class CUnkRowObject : public CDaviRC {};

// The copy of a counted pointer, which the program folded into one function (0x004b4340).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};

template <>
void DaviArray<CDaviRCPtr<CUnkRowObject> >::Reserve(int p_capacity);

// The lanterns of a type, with the copy of the pointer under the name it has in the program.
class CUnkLanternRow : public DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    __forceinline void Append(const CDaviRCPtr<CUnkRowObject>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (1 < m_count ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            Reserve(capacity);
        }
        new (m_items + m_count)
            CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }
};

class CGOLanternType {
public:
    CDaviRC* Unk0x0052cd00(
        CDaviRCPtr<CUnkLanternOwner> p_owner,
        CDaviIniFile* p_settings,
        int p_unk0x0c,
        int p_unk0x10
    );

    char m_unk0x00[0x34];
    CUnkLanternRow m_lanterns; // 0x34
};

// Makes the lantern that the section "lantern" describes; without one the owner is given back.
// Does not match yet: only the place of the block that gives back the owner differs. The original has it after the
// return (0x0052cf8c), here it stands in front of the release of p_owner.
// FUNCTION: KNIGHTRIDER 0x0052cd00
CDaviRC* CGOLanternType::Unk0x0052cd00(
    CDaviRCPtr<CUnkLanternOwner> p_owner,
    CDaviIniFile* p_settings,
    int,
    int
)
{
    CDaviRC* result;
    IniSection* section = p_settings->FindSection("lantern");
    if (section && section->GetBool("hasCoronas", false)) {
        int count = section->GetInt("coronacount", 0);
        if (count > 0) {
            float distance = section->GetFloat("viewingdistance", 100.0f);
            CGOLantern* lantern = new CGOLantern(reinterpret_cast<CDaviRC*>(p_owner.Get()), distance);
            m_lanterns.Append(CDaviRCPtr<CUnkRowObject>(reinterpret_cast<CUnkRowObject*>(lantern)));
            for (int i = 0; i < count; i++) {
                DaviString name = DaviString::Format("translate_%d", i);
                CDaviSettingInfo* info =
                    reinterpret_cast<CDaviSettingCategory*>(section)->Unk0x004dca10(name.Text(), "0,0,0");
                float x = info->Unk0x004dd930(0).ToFloat();
                float y = info->Unk0x004dd930(1).ToFloat();
                float z = info->Unk0x004dd930(2).ToFloat();
                lantern->m_points.Add(CUnkLanternPoint(x, y, z));
            }
            result = lantern;
        }
        else {
            result = reinterpret_cast<CDaviRC*>(p_owner.Get());
        }
    }
    else {
        result = reinterpret_cast<CDaviRC*>(p_owner.Get());
    }
    return result;
}
