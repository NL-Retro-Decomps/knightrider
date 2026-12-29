// Taking the counts of a table of lists, adding a sound source, and a command that sets two switches. The names
// are ours.

#include <string.h>

#include "davi_array.h"
#include "davi_list.h"
#include "davi_rc.h"
#include "davi_string.h"

// The original calls Release for this pointer and does not put it in place.
class CUnkMissionRef {
public:
    ~CUnkMissionRef()
    {
        void (CDaviRC::*release)() = &CDaviRC::Release;
        if (m_object) {
            (m_object->*release)();
        }
    }

    CDaviRC* m_object;
};

class CUnk0x0043fc80 {
public:
    CUnkMissionRef Unk0x0043fc80(int p_id); // form_button_texts.cpp
};

struct CUnkListTable {
    char m_unk0x00[0x24];
    CUnk0x00530cd0* m_lists[16]; // 0x24
};

struct CUnkCountedList {
    int m_unk0x00;
    int m_count; // 0x04
};

struct CUnkTableSource {
    char m_unk0x00[0x58];
    CUnk0x0043fc80* m_tables; // 0x58
};

class CUnkListCounts {
public:
    void Unk0x00531300(const CUnkTableSource* p_source);

    char m_unk0x00[0x08];
    CUnkCountedList m_counts[16]; // 0x08
};

// How many entries each of the sixteen lists of a table has.
// Does not match yet: the original reads the key before it keeps the object.
// FUNCTION: KNIGHTRIDER 0x00531300
void CUnkListCounts::Unk0x00531300(const CUnkTableSource* p_source)
{
    const CUnkListTable* table = reinterpret_cast<const CUnkListTable*>(
        p_source->m_tables->Unk0x0043fc80(1).m_object);
    m_counts[0].m_count = table->m_lists[0]->Unk0x00530cd0();
    m_counts[1].m_count = table->m_lists[1]->Unk0x00530cd0();
    m_counts[2].m_count = table->m_lists[2]->Unk0x00530cd0();
    m_counts[3].m_count = table->m_lists[3]->Unk0x00530cd0();
    m_counts[4].m_count = table->m_lists[4]->Unk0x00530cd0();
    m_counts[5].m_count = table->m_lists[5]->Unk0x00530cd0();
    m_counts[6].m_count = table->m_lists[6]->Unk0x00530cd0();
    m_counts[7].m_count = table->m_lists[7]->Unk0x00530cd0();
    m_counts[8].m_count = table->m_lists[8]->Unk0x00530cd0();
    m_counts[9].m_count = table->m_lists[9]->Unk0x00530cd0();
    m_counts[10].m_count = table->m_lists[10]->Unk0x00530cd0();
    m_counts[11].m_count = table->m_lists[11]->Unk0x00530cd0();
    m_counts[12].m_count = table->m_lists[12]->Unk0x00530cd0();
    m_counts[13].m_count = table->m_lists[13]->Unk0x00530cd0();
    m_counts[14].m_count = table->m_lists[14]->Unk0x00530cd0();
    m_counts[15].m_count = table->m_lists[15]->Unk0x00530cd0();
}

struct CUnkTextRecord;

class CUnkRecordKeeper {
public:
    void Unk0x004d3510(const CUnkTextRecord& p_record, int p_unused); // leaf_methods_three.cpp
};

class CSndSource2d {
public:
    CSndSource2d(bool p_unk0, bool p_unk1); // sound_sources_and_lookups.cpp

    char m_unk0x00[0x54];
};

// As DaviArray, with everything put in place.
template <class T>
struct CUnkGrownRow {
    __forceinline void Add(const T& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > (int) (0x7fffffff / sizeof(T))) {
                capacity = 0x7fffffff / sizeof(T);
            }
            T* items = (T*) operator new(capacity * sizeof(T));
            T* target = items;
            T* end = m_items + m_count;
            for (T* source = m_items; source != end; source++, target++) {
                new (target) T(*source);
            }
            operator delete(m_items);
            m_capacity = capacity;
            m_items = items;
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

struct CUnkSourceHandle {
    CUnkSourceHandle(int p_index) : m_index(p_index) {}

    int m_index;
};

class CUnkSources {
public:
    CUnkSourceHandle Unk0x004d2c10(const CUnkTextRecord& p_record, bool p_first, bool p_second);

    char m_unk0x00[0x1c];
    CUnkGrownRow<CSndSource2d*> m_sources; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004d2c10
CUnkSourceHandle CUnkSources::Unk0x004d2c10(const CUnkTextRecord& p_record, bool p_first, bool p_second)
{
    int index = m_sources.m_count;
    CSndSource2d* source = new CSndSource2d(p_first, p_second);
    reinterpret_cast<CUnkRecordKeeper*>(source)->Unk0x004d3510(p_record, index);
    m_sources.Add(source);
    return index;
}

bool Unk0x004b7ec0(bool p_value, const DaviString& p_word); // leaf_methods_three.cpp

class CDaviGameObject {
public:
    void Unk0x004b7570(void* p_from, const DaviString& p_text); // scene_children.cpp
};

class CUnkRedrawn {
public:
    void Unk0x004e7280(bool p_now); // leaf_methods_three.cpp
};

struct CUnkCollider {
    char m_unk0x00[0x19];
    bool m_solid; // 0x19
};

class CUnkCollidingThing {
public:
    void Unk0x004e71b0(void* p_from, const DaviString& p_text);

    char m_unk0x00[0x104];
    bool m_shown; // 0x104
    char m_unk0x105[0x1e4 - 0x105];
    bool m_dirty; // 0x1e4
    char m_unk0x1e5[0x1e8 - 0x1e5];
    DaviString m_word; // 0x1e8
    char m_unk0x1ec[0x3dc - 0x1ec];
    CUnkCollider* m_collider; // 0x3dc
};

// The command that switches colliding. "Collide" stands for the word the object was made with.
// FUNCTION: KNIGHTRIDER 0x004e71b0
void CUnkCollidingThing::Unk0x004e71b0(void* p_from, const DaviString& p_text)
{
    DaviString word = p_text;
    if (!_strcmpi(word.Text(), "Collide")) {
        word = m_word;
    }
    bool shown = m_shown && !m_dirty;
    if (Unk0x004b7ec0(shown, word)) {
        reinterpret_cast<CUnkRedrawn*>(this)->Unk0x004e7280(!shown);
    }
    if (m_collider) {
        bool solid = m_collider->m_solid;
        if (Unk0x004b7ec0(solid, word)) {
            m_collider->m_solid = !solid;
        }
    }
    reinterpret_cast<CDaviGameObject*>(this)->Unk0x004b7570(p_from, p_text);
}
