// Small functions of classes that hold a string, and one that sorts such holders. Which classes these are is not
// known; the names are ours.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

extern const float g_unk0x0060e36c; // float_constants.cpp: 1.1

struct CUnkPanelPoint {
    CUnkPanelPoint(float p_x, float p_y) : m_x(p_x), m_y(p_y) {}

    float m_x;
    float m_y;
};

struct CUnkPanelColor {
    CUnkPanelColor(float p_r, float p_g, float p_b, float p_a) : m_r(p_r), m_g(p_g), m_b(p_b), m_a(p_a) {}

    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

class CUnkPanelFont {
public:
    virtual ~CUnkPanelFont();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkCallee0x00488630 {
public:
    bool Unk0x00488630(const DaviString* p_unk); // camera_property_static.cpp
    void Unk0x00488230();
    void Unk0x004875f0(const DaviString* p_text, const CDaviRCPtr<CUnkPanelFont>& p_font, const CUnkPanelPoint& p_place,
        int p_align, float p_size, CUnkPanelColor p_color, int p_unk0x28, const CUnkPanelPoint& p_offset,
        const CUnkPanelColor& p_second, int p_unk0x44);

    char m_unk0x00[0x08];
    void* m_node; // 0x08
    char m_unk0x0c[0x10 - 0x0c];
    CUnkPanelPoint m_place; // 0x10
    float m_size;           // 0x18
    DaviString m_text;      // 0x1c
    CDaviRCPtr<CUnkPanelFont> m_font; // 0x20
    int m_align;                      // 0x24
    int m_unk0x28;
    CUnkPanelPoint m_offset; // 0x2c
    CUnkPanelColor m_second; // 0x34
    int m_unk0x44;
    int m_unk0x48;
    CUnkPanelColor m_color; // 0x4c
};

class CUnkTitledPanel {
public:
    void Unk0x00420e30(const DaviString& p_title, int p_unk);
    void Unk0x00420c40(int p_unk);

    char m_unk0x00[0x14];
    bool m_shown;       // 0x14
    DaviString m_title; // 0x18
    char m_output[4];   // 0x1c: a CUnkCallee0x00488630
};

struct CUnkVector3 {
    float m_x;
    float m_y;
    float m_z;
};

class CUnkOwnedShape;
class IVP_SurfaceManager_Polygon;

// A named solid; physvehicle_solids.cpp says how the parts of this class were found.
class CUnkShapeHolder {
public:
    void Unk0x004cb0a0(
        int p_unk0x04,
        DaviString p_name,
        int p_type,
        CUnkVector3 p_size,
        CUnkVector3 p_first);
    void Unk0x004cb120(int p_unk0x04, DaviString p_name, int p_count, const CUnkVector3* p_corners);

    // physvehicle_solids.cpp
    IVP_SurfaceManager_Polygon* Unk0x004cb200(const CUnkVector3* p_size);
    IVP_SurfaceManager_Polygon* Unk0x004cb4a0(const CUnkVector3* p_second, const CUnkVector3* p_first);
    IVP_SurfaceManager_Polygon* Unk0x004cb3a0(int p_count, const CUnkVector3* p_corners);

    DaviString m_name; // 0x00
    int m_unk0x04;
    CUnkOwnedShape* m_shape;               // 0x08
    IVP_SurfaceManager_Polygon* m_manager; // 0x0c
    void* m_surface;                       // 0x10
    bool m_collecting;                     // 0x14
};

class CUnkIdList {
public:
    bool Unk0x00505410(int p_id) const; // tiny_methods2.cpp
};

class CUnkFlagged {
public:
    CUnkFlagged(const DaviString& p_name, bool p_prepared);
    bool Unk0x00505440(int p_kind, bool p_flag);

    DaviString m_name; // 0x00
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
};

struct CUnkSortedEntry {
    int m_unk0x00;
    int m_unk0x04;
    DaviString m_name; // 0x08
    CUnkVector3 m_position; // 0x0c
    int m_unk0x18;
};

class CUnkSortedEntries {
public:
    void Unk0x00513130();

    int m_unk0x00;
    CUnkSortedEntry* m_items; // 0x04
    int m_count;              // 0x08
};

class CUnkLookSource {
public:
    char m_unk0x00[0x18];
    void* m_node; // 0x18
};

class CUnkMeshSet {
public:
    bool Unk0x00511bf0(); // name_table_lookups.cpp
};

class CUnkColourChoice {
public:
    void Unk0x00511c70(int p_count);
    bool m_chosen; // 0x00
    int m_index;   // 0x04
    char m_unk0x08[0x18 - 0x08];
    CUnkLookSource* m_source; // 0x18
};

DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default);

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00488230
void CUnkCallee0x00488630::Unk0x00488230()
{
}

// Gives a text on the screen all that it is drawn with.
// FUNCTION: KNIGHTRIDER 0x004875f0
void CUnkCallee0x00488630::Unk0x004875f0(const DaviString* p_text, const CDaviRCPtr<CUnkPanelFont>& p_font,
    const CUnkPanelPoint& p_place, int p_align, float p_size, CUnkPanelColor p_color, int p_unk0x28,
    const CUnkPanelPoint& p_offset, const CUnkPanelColor& p_second, int p_unk0x44)
{
    m_size = p_size;
    m_font = p_font;
    m_align = p_align;
    m_size = p_size;
    m_unk0x28 = p_unk0x28;
    m_offset = p_offset;
    m_place = p_place;
    m_second = p_second;
    m_unk0x44 = p_unk0x44;
    m_color = p_color;
    if (!m_node) {
        Unk0x00488230();
    }
    Unk0x00488630(p_text);
}

// FUNCTION: KNIGHTRIDER 0x00420c40
void CUnkTitledPanel::Unk0x00420c40(int p_unk)
{
    reinterpret_cast<CUnkCallee0x00488630*>(m_output)->Unk0x004875f0(&m_title,
        *reinterpret_cast<const CDaviRCPtr<CUnkPanelFont>*>(p_unk), CUnkPanelPoint(0.0f, 0.0f), 2, g_unk0x0060e36c,
        CUnkPanelColor(1.0f, 1.0f, 1.0f, 1.0f), 0, CUnkPanelPoint(0.0f, 0.0f),
        CUnkPanelColor(0.0f, 1.0f, 1.0f, 0.0f), 0);
    m_shown = true;
}

// The row of kinds grows here: through DaviArray's own Add the compiler does not put the growing in place.
class CUnkKindRow : public DaviArray<int> {
public:
    void Push(const int& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            Reserve(capacity);
        }
        new (m_items + m_count) int(p_item);
        m_count++;
    }
};

// FUNCTION: KNIGHTRIDER 0x00505440
bool CUnkFlagged::Unk0x00505440(int p_kind, bool p_flag)
{
    if (!p_flag && reinterpret_cast<CUnkIdList*>(this)->Unk0x00505410(p_kind)) {
        return false;
    }
    reinterpret_cast<CUnkKindRow*>(&m_unk0x04)->Push(p_kind);
    return true;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00420e30
void CUnkTitledPanel::Unk0x00420e30(const DaviString& p_title, int p_unk)
{
    m_title = p_title;
    Unk0x00420c40(p_unk);
}

// Makes the solid of a kind: 1 is a box between two corners (p_size is the second one), 4 gets its triangles later
// (0x004cb6b0), the others are a box of a size.
// Does not match yet: two branches that call the same function are merged further here.
// FUNCTION: KNIGHTRIDER 0x004cb0a0
void CUnkShapeHolder::Unk0x004cb0a0(
    int p_unk0x04,
    DaviString p_name,
    int p_type,
    CUnkVector3 p_size,
    CUnkVector3 p_first)
{
    m_name = p_name;
    m_unk0x04 = p_unk0x04;
    switch (p_type) {
    case 0:
    case 3:
        m_manager = Unk0x004cb200(&p_size);
        break;
    case 1:
        m_manager = Unk0x004cb4a0(&p_size, &p_first);
        break;
    case 4:
        break;
    case 2:
    default:
        m_manager = Unk0x004cb200(&p_size);
        break;
    }
}

// FUNCTION: KNIGHTRIDER 0x004cb120
void CUnkShapeHolder::Unk0x004cb120(int p_unk0x04, DaviString p_name, int p_count, const CUnkVector3* p_corners)
{
    m_name = p_name;
    m_unk0x04 = p_unk0x04;
    m_manager = Unk0x004cb3a0(p_count, p_corners);
}

// FUNCTION: KNIGHTRIDER 0x00505500
CUnkFlagged::CUnkFlagged(const DaviString& p_name, bool p_prepared)
    : m_name(p_name), m_unk0x04(0), m_unk0x08(0), m_unk0x0c(0)
{
    if (p_prepared) {
        Unk0x00505440(2, true);
        Unk0x00505440(3, true);
    }
}

// Sorts by the last member. The exchange has no spare element, so it copies one over the other.
// Does not match yet: the registers of the loop differ.
// FUNCTION: KNIGHTRIDER 0x00513130
void CUnkSortedEntries::Unk0x00513130()
{
    bool sorted;
    do {
        sorted = true;
        for (int i = 0; i < m_count - 1; i++) {
            if (m_items[i + 1].m_unk0x18 < m_items[i].m_unk0x18) {
                m_items[i + 1] = m_items[i];
                m_items[i] = m_items[i + 1];
                sorted = false;
            }
        }
    } while (!sorted);
}

// Takes the colour the settings name, and the first one where they name none.
// FUNCTION: KNIGHTRIDER 0x00511c70
void CUnkColourChoice::Unk0x00511c70(int p_count)
{
    if (!reinterpret_cast<CUnkMeshSet*>(this)->Unk0x00511bf0()) {
        m_chosen = false;
        m_index = -1;
        return;
    }
    DaviString text = Unk0x0048e3d0(m_source->m_node, "CarLook", "ColorIndex", "");
    if (text.Length() > 0) {
        int index = text.ToInt() - 1;
        if (index == -1) {
            m_chosen = false;
            m_index = -1;
        }
        else if (index >= 0 && index < p_count) {
            m_chosen = true;
            m_index = index;
        }
        else if (!p_count) {
            m_chosen = false;
            m_index = -1;
        }
        else {
            m_chosen = true;
            m_index = 0;
        }
    }
    else {
        m_chosen = false;
        m_index = -1;
    }
}

class CUnkListedCar;

class CUnkCarMaker {
public:
    void* Unk0x0051fb80(void* p_unk, void* p_object); // cheap_traffic_vehicle_making.cpp
};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name);
};

struct CUnkMakingWorld {
    char m_unk0x00[0x0c];
    CUnk0x004b5270* m_types; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0051fa80
void Unk0x0051fa80(void* p_unk, CUnkMakingWorld* p_world)
{
    CUnk0x004b5270* types = p_world->m_types;
    CUnkCarMaker* maker = reinterpret_cast<CUnkCarMaker*>(types->Unk0x004b5270("CheapTrafficVehicle"));
    maker->Unk0x0051fb80(p_unk, p_world);
}
