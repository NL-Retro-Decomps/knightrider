#ifndef NAMED_OBJECT_LOOKUP_H
#define NAMED_OBJECT_LOOKUP_H

// What a mine and a marker need to look up objects by their names (mine_target_lookup.cpp, popup_marker_targets.cpp).
// CDaviGameObject and CVehicle are the game's names (from its RTTI), the others are ours.
// Not together with ini_file.h in one file: both have their own DaviArray<IniSection*> and DaviArray<IniEntry*>.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <string.h>

void Unk0x0043ba00(DaviString* p_first, DaviString* p_last); // tiny_calls.cpp: ends the strings of a row

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

inline int CompareText(const DaviString& p_left, const char* p_right)
{
    return strcmpi(p_left.Text(), p_right);
}

// The node of the engine that an object is drawn with.
class CUnkMineNode {
public:
    virtual ~CUnkMineNode();

    const char* Name() { return reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(this)->Unk0x004820c0()); }
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

inline bool IsNamed(CUnkMineNode* p_node)
{
    return p_node && p_node->Name();
}

struct CUnkMineNodeRef {
    CUnkMineNode* Get() const { return m_unk0x00 ? m_unk0x04 : 0; }

    bool m_unk0x00;
    CUnkMineNode* m_unk0x04; // 0x04
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
    CUnkMineNode* Node() const { return m_node.Get(); }

    char m_unk0x04[0x94 - 0x04];
    CUnkMineNodeRef m_node; // 0x94
};

class CVehicle : public CDaviGameObject {
public:
    char m_unk0x9c[0x2a4 - 0x9c];
    DaviString m_name; // 0x2a4
};

struct CUnkMineProxy {
    char m_unk0x00[0x8];
    CDaviGameObject* m_object; // 0x08
};

struct CUnkMinePtr {
    CDaviGameObject* Object() const { return m_proxy->m_object; }
    CDaviGameObject* Get() const { return !m_proxy ? 0 : Object(); }

    CUnkMineProxy* m_proxy;
};

struct IniSection;
struct IniEntry;

// The objects that were found. The game has one copy of each of these functions for all rows of pointers, and our copies
// belong to other rows (ini_file.cpp); that is why the row is used as one of those.
template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const;
};
template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity);
};

struct CUnkFoundRow {
    void Reserve(int p_capacity) { reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(p_capacity); }
    int NextCapacity(int p_needed) const
    {
        int extra = p_needed - m_count;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }
    void Put(CDaviGameObject* p_object)
    {
        new (m_items + m_count) CDaviGameObject*(p_object);
        m_count++;
    }
    void Add(CDaviGameObject* p_object)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity(m_count + 1));
        }
        Put(p_object);
    }
    // The same with the step of the capacity as a call.
    void AddCalling(CDaviGameObject* p_object)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        Put(p_object);
    }

    CDaviGameObject** m_items; // 0x00
    int m_count;               // 0x04
    int m_capacity;            // 0x08
};

struct CUnkNameRow {
    DaviString& operator[](int p_index) { return m_items[p_index]; }
    void Empty()
    {
        Unk0x0043ba00(m_items, m_items + m_count);
        m_count = 0;
    }

    DaviString* m_items; // 0x00
    int m_count;         // 0x04
    int m_capacity;      // 0x08
};

#endif
