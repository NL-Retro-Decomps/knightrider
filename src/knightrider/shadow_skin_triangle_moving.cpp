// Moves the triangles of one part of a shadow to another. CShadowSkinTriangles is the program's name (from its RTTI,
// vtable 0x00612988), and LIKELY the class of this function; see shadow_skin_triangle_picking.cpp. The other names are
// ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

// Destroying a number or a pointer does nothing.
template <class T>
inline void DestroyItems(T* p_from, T* p_end)
{
    for (; p_from != p_end; p_from++) {
        p_from->~T();
    }
}

class CDaviIniFile;
struct IniEntry;
struct IniSection;

// The row of davi_array.h, here without the bodies: the linker kept one copy for all rows of four bytes an item.
template <class T>
class DaviArray {
public:
    void Reserve(int p_capacity);
    int NextCapacity(int p_needed) const;
    void Clear(bool p_free);
    void Remove(int p_index, int p_count);
};

class CUnkValueRow {
public:
    void Unk0x00518a80(const CUnkValueRow& p_other); // handlers_and_factories.cpp: copies
};

// A growing row of numbers.
struct CUnkNumberRow {
    CUnkNumberRow(const CUnkNumberRow& p_other) : m_items(0), m_count(0), m_capacity(0) { Copy(p_other); }
    ~CUnkNumberRow() { operator delete(m_items); }

    void Copy(const CUnkNumberRow& p_other)
    {
        reinterpret_cast<CUnkValueRow*>(this)->Unk0x00518a80(reinterpret_cast<const CUnkValueRow&>(p_other));
    }
    void operator=(const CUnkNumberRow& p_other)
    {
        if (&p_other != this) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Clear(true);
            Copy(p_other);
        }
    }
    void Empty()
    {
        DestroyItems(reinterpret_cast<void**>(m_items), reinterpret_cast<void**>(m_items + m_count));
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }
    void Add(int p_number)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) int(p_number);
        m_count++;
    }
    void RemoveAt(int p_index)
    {
        reinterpret_cast<DaviArray<CDaviIniFile*>*>(this)->Remove(p_index, 1);
    }

    int* m_items;         // 0x00
    int m_count;          // 0x04
    int m_capacity;       // 0x08
};

class CUnkTrianglePoints : public CDaviRC {
};

class CShadowSkinTriangles : public CDaviRC {
public:
    void Unk0x004b29f0(CShadowSkinTriangles* p_from, CShadowSkinTriangles* p_first, CShadowSkinTriangles* p_second);

    CDaviRCPtr<CUnkTrianglePoints> Triangles() const { return m_triangles; }

    CUnkNumberRow m_firstCorners;               // 0x08: for each triangle, the index of its first corner
    CDaviRCPtr<CUnkTrianglePoints> m_triangles; // 0x14
};

// Takes the triangles over that are in neither of the other two.
// FUNCTION: KNIGHTRIDER 0x004b29f0
void CShadowSkinTriangles::Unk0x004b29f0(
    CShadowSkinTriangles* p_from, CShadowSkinTriangles* p_first, CShadowSkinTriangles* p_second)
{
    if (!p_from) {
        return;
    }
    for (int i = p_from->m_firstCorners.m_count - 1; i >= 0; i--) {
        bool found = false;
        if (p_first) {
            for (unsigned int j = 0; j < p_first->m_firstCorners.m_count; j++) {
                if (p_from->m_firstCorners.m_items[i] == p_first->m_firstCorners.m_items[j]) {
                    found = true;
                    break;
                }
            }
        }
        if (p_second) {
            for (unsigned int j = 0; j < p_second->m_firstCorners.m_count; j++) {
                if (p_from->m_firstCorners.m_items[i] == p_second->m_firstCorners.m_items[j]) {
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            m_firstCorners.Add(p_from->m_firstCorners.m_items[i]);
            p_from->m_firstCorners.RemoveAt(i);
        }
    }
    // The row that lost triangles is copied, emptied and filled again with the copy: the numbers stay the same. LIKELY this
    // gives back the memory that it has too much.
    CUnkNumberRow copy(p_from->m_firstCorners);
    p_from->m_firstCorners.Empty();
    p_from->m_firstCorners = copy;
    m_triangles = p_from->Triangles();
}
