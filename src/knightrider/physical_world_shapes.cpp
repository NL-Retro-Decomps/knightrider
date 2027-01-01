// Making a named solid for the physics and keeping it in the row that is sorted by name. CPhysicalWorldManager is the
// game's name (from its RTTI), the other names are ours.

#include "davi_string.h"

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

class CDaviMenuAnimationRef;

// The steps of davi_array.h for pointers; the linker kept one copy of each for all rows of pointers.
CDaviMenuAnimationRef** CopyPointers(CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end,
                                     CDaviMenuAnimationRef** p_to); // 0x0060a2f0, davi_menu_animation.cpp
int* Unk0x004d26b0(const int* p_value, int p_count, int* p_to);     // tiny_methods2.cpp: fills
void Unk0x004d26e0(const int* p_value, int p_count, int* p_to);     // tiny_methods2.cpp: assigns

struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};

// The same three floats, by the name that 0x004d0a70 has in game_level_physics_loading.cpp.
struct CUnkPointXyz {
    float x;
    float y;
    float z;
};

// The same again, by the name of string_holders.cpp.
struct CUnkVector3 {
    float m_x;
    float m_y;
    float m_z;
};

// The solid, by the name of its constructor in leaf_constructors_sounds.cpp. physvehicle_solids.cpp has the whole class.
class CUnk0x004cb020 {
public:
    CUnk0x004cb020();

    DaviString m_name; // 0x00
    char m_unk0x04[0x18 - 0x04];
};

// The solid, by the name of string_holders.cpp.
class CUnkShapeHolder {
public:
    void Unk0x004cb0a0(int p_world, DaviString p_name, int p_type, CUnkVector3 p_size, CUnkVector3 p_first);
    void Unk0x004cb120(int p_world, DaviString p_name, int p_count, const CUnkVector3* p_corners);
};

class CUnkSurfaceOwner;

// The sorted row of davi_sorted_array.h, written out here because neither function matches with that class (tried):
// its Insert has the copying loops in place, where the original calls the three functions above, and it changes the
// count at the end, where the original does so in each branch.
class CUnkShapeRow {
public:
    typedef int (*Compare)(CUnk0x004cb020* p_item, const DaviString& p_key);

    int Search(const DaviString& p_key, bool& p_found) const
    {
        if (m_count == 0) {
            p_found = false;
            return 0;
        }
        int first = 0;
        int up = m_descending ? 1 : -1;
        p_found = false;
        int last = m_count - 1;
        int middle;
        int order;
        do {
            middle = (first + last) / 2;
            order = m_compare(m_items[middle], p_key);
            if (order == 0) {
                p_found = true;
            }
            else {
                order = order < 0 ? -1 : 1;
                if (order == up) {
                    first = middle + 1;
                }
                else {
                    last = middle - 1;
                }
            }
        } while (!p_found && first <= last);
        if (!p_found && order == up) {
            return middle + 1;
        }
        return middle;
    }

    int NextCapacity(int p_count) const
    {
        int capacity = m_count + (m_count > p_count ? m_count : p_count);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }

    static CUnk0x004cb020** Copy(CUnk0x004cb020** p_from, CUnk0x004cb020** p_end, CUnk0x004cb020** p_to)
    {
        return reinterpret_cast<CUnk0x004cb020**>(CopyPointers(reinterpret_cast<CDaviMenuAnimationRef**>(p_from),
                                                               reinterpret_cast<CDaviMenuAnimationRef**>(p_end),
                                                               reinterpret_cast<CDaviMenuAnimationRef**>(p_to)));
    }
    static CUnk0x004cb020** Fill(CUnk0x004cb020* const& p_item, int p_count, CUnk0x004cb020** p_to)
    {
        return reinterpret_cast<CUnk0x004cb020**>(
            Unk0x004d26b0(reinterpret_cast<const int*>(&p_item), p_count, reinterpret_cast<int*>(p_to)));
    }
    static void Assign(CUnk0x004cb020* const& p_item, int p_count, CUnk0x004cb020** p_to)
    {
        Unk0x004d26e0(reinterpret_cast<const int*>(&p_item), p_count, reinterpret_cast<int*>(p_to));
    }

    void Insert(CUnk0x004cb020** p_where, int p_count, CUnk0x004cb020* const& p_item)
    {
        CUnk0x004cb020** end = m_items + m_count;
        if (m_count + p_count > m_capacity) {
            int capacity = NextCapacity(p_count);
            CUnk0x004cb020** items =
                static_cast<CUnk0x004cb020**>(operator new(capacity * sizeof(CUnk0x004cb020*)));
            CUnk0x004cb020** to = items;
            for (CUnk0x004cb020** from = m_items; from != p_where; from++, to++) {
                new (to) CUnk0x004cb020*(*from);
            }
            to = Fill(p_item, p_count, to);
            Copy(p_where, end, to);
            // The end of the old items, which is nothing for pointers (DestroyItems of davi_array.h). Found by trying:
            // without this empty loop the registers of the copy above differ.
            for (CUnk0x004cb020** gone = m_items; gone != end; gone++) {
            }
            operator delete(m_items);
            m_items = items;
            m_count += p_count;
            m_capacity = capacity;
        }
        else {
            int tail = end - p_where;
            if (tail < p_count) {
                Copy(p_where, end, p_where + p_count);
                Fill(p_item, p_count - tail, end);
                Assign(p_item, tail, p_where);
                m_count += p_count;
            }
            else if (p_count > 0) {
                Copy(end - p_count, end, end);
                CUnk0x004cb020** from = end - p_count;
                CUnk0x004cb020** to = end;
                // Found by trying: compared the other way round, the operands of the cmp are swapped.
                while (p_where != from) {
                    *--to = *--from;
                }
                Assign(p_item, p_count, p_where);
                m_count += p_count;
            }
        }
    }

    int Add(CUnk0x004cb020* const& p_item, const DaviString& p_key)
    {
        bool found;
        int index = Search(p_key, found);
        if (m_unique && found) {
            return -1;
        }
        Insert(m_items + index, 1, p_item);
        return index;
    }

    CUnk0x004cb020** m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
    int m_descending;         // 0x0c
    Compare m_compare;        // 0x10
    bool m_unique;            // 0x14
};

// The manager of the physics. That these functions are its own is CONFIRMED: the constructor of the level (0x004b45f0)
// makes one of 0x9c bytes with 0x004d02d0, which stores the table of this class (0x0061376c), and keeps it at 0x40 of the
// level, where 0x004b5f10 takes the object for 0x004d0a70. The destructor is slot 4 of that table; the other functions in
// it are not declared here. physical_destructors.cpp has the destructor and the members.
class CPhysicalWorldManager {
public:
    virtual ~CPhysicalWorldManager();

    CUnkSurfaceOwner* Unk0x004d0a70(const DaviString& p_name, int p_kind, CUnkPointXyz p_size, CUnkPointXyz p_first);
    int Unk0x004d0cc0(const DaviString& p_name, int p_count, const CUnkTriple3* p_points);

    char m_unk0x04[0x48 - 0x04];
    CUnkShapeRow m_shapes; // 0x48
};

// Makes a solid of a kind (0x004cb0a0 has the kinds) and gives it. When the row holds each name once (m_unique) and has
// this one already, the new solid does not go into the row, but it is given all the same.
// FUNCTION: KNIGHTRIDER 0x004d0a70
CUnkSurfaceOwner* CPhysicalWorldManager::Unk0x004d0a70(const DaviString& p_name, int p_kind, CUnkPointXyz p_size,
                                                       CUnkPointXyz p_first)
{
    CUnk0x004cb020* shape = new CUnk0x004cb020;
    reinterpret_cast<CUnkShapeHolder*>(shape)->Unk0x004cb0a0(reinterpret_cast<int>(this), p_name, p_kind,
                                                             reinterpret_cast<const CUnkVector3&>(p_size),
                                                             reinterpret_cast<const CUnkVector3&>(p_first));
    m_shapes.Add(shape, shape->m_name);
    return reinterpret_cast<CUnkSurfaceOwner*>(shape);
}

// The same for the solid around a number of points.
// FUNCTION: KNIGHTRIDER 0x004d0cc0
int CPhysicalWorldManager::Unk0x004d0cc0(const DaviString& p_name, int p_count, const CUnkTriple3* p_points)
{
    CUnk0x004cb020* shape = new CUnk0x004cb020;
    reinterpret_cast<CUnkShapeHolder*>(shape)->Unk0x004cb120(reinterpret_cast<int>(this), p_name, p_count,
                                                             reinterpret_cast<const CUnkVector3*>(p_points));
    m_shapes.Add(shape, shape->m_name);
    return reinterpret_cast<int>(shape);
}
