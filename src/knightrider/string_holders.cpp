// Small functions of classes that hold a string, and one that sorts such holders. Which classes these are is not
// known; the names are ours.

#include "davi_array.h"
#include "davi_string.h"

class CUnkTitledPanel {
public:
    void Unk0x00420e30(const DaviString& p_title, int p_unk);
    void Unk0x00420c40(int p_unk);

    char m_unk0x00[0x18];
    DaviString m_title; // 0x18
};

struct CUnkVector3 {
    float m_x;
    float m_y;
    float m_z;
};

class CUnkShapeHolder {
public:
    void Unk0x004cb0a0(
        int p_unk0x04,
        DaviString p_name,
        int p_type,
        CUnkVector3 p_position,
        CUnkVector3 p_size);
    void Unk0x004cb120(int p_unk0x04, DaviString p_name, int p_first, int p_second);

    int Unk0x004cb200(const CUnkVector3* p_position);
    int Unk0x004cb4a0(const CUnkVector3* p_position, const CUnkVector3* p_size);
    int Unk0x004cb3a0(int p_first, int p_second);

    DaviString m_name; // 0x00
    int m_unk0x04;
    int m_unk0x08;
    int m_shape; // 0x0c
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
// STUB: KNIGHTRIDER 0x00420c40
void CUnkTitledPanel::Unk0x00420c40(int p_unk)
{
}

// STUB: KNIGHTRIDER 0x004cb200
int CUnkShapeHolder::Unk0x004cb200(const CUnkVector3* p_position)
{
    return 0;
}

// STUB: KNIGHTRIDER 0x004cb3a0
int CUnkShapeHolder::Unk0x004cb3a0(int p_first, int p_second)
{
    return 0;
}

// STUB: KNIGHTRIDER 0x004cb4a0
int CUnkShapeHolder::Unk0x004cb4a0(const CUnkVector3* p_position, const CUnkVector3* p_size)
{
    return 0;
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

// Does not match yet: two branches that call the same function are merged further here.
// FUNCTION: KNIGHTRIDER 0x004cb0a0
void CUnkShapeHolder::Unk0x004cb0a0(
    int p_unk0x04,
    DaviString p_name,
    int p_type,
    CUnkVector3 p_position,
    CUnkVector3 p_size)
{
    m_name = p_name;
    m_unk0x04 = p_unk0x04;
    switch (p_type) {
    case 0:
    case 3:
        m_shape = Unk0x004cb200(&p_position);
        break;
    case 1:
        m_shape = Unk0x004cb4a0(&p_position, &p_size);
        break;
    case 4:
        break;
    case 2:
    default:
        m_shape = Unk0x004cb200(&p_position);
        break;
    }
}

// FUNCTION: KNIGHTRIDER 0x004cb120
void CUnkShapeHolder::Unk0x004cb120(int p_unk0x04, DaviString p_name, int p_first, int p_second)
{
    m_name = p_name;
    m_unk0x04 = p_unk0x04;
    m_shape = Unk0x004cb3a0(p_first, p_second);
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
    void Unk0x0051fb80(void* p_unk, void* p_object);
};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name);
};

struct CUnkMakingWorld {
    char m_unk0x00[0x0c];
    CUnk0x004b5270* m_types; // 0x0c
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0051fb80
void CUnkCarMaker::Unk0x0051fb80(void* p_unk, void* p_object)
{
}
#pragma auto_inline(on)

// Does not match yet: the stack is used differently.
// FUNCTION: KNIGHTRIDER 0x0051fa80
void Unk0x0051fa80(void* p_unk, CUnkMakingWorld* p_world)
{
    CUnk0x004b5270* types = p_world->m_types;
    CUnkCarMaker* maker = reinterpret_cast<CUnkCarMaker*>(types->Unk0x004b5270("CheapTrafficVehicle"));
    maker->Unk0x0051fb80(p_unk, p_world);
}
