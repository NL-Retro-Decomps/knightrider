// Makes the list of what can be aimed at in a level. CGOTarget and CDaviGameObject are the game's names (from its
// RTTI), and the candidate is its CAppGameLevel::CTargetCandidate; the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// GLOBAL: KNIGHTRIDER 0x006330f0
// ??_R0?AVCGOTarget@@@8

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CGOTarget : public CDaviGameObject {
public:
    char m_unk0x04[0xc4 - 4];
    DaviString m_name; // 0xc4
};

// VTABLE: KNIGHTRIDER 0x0060e878
class CUnkTargetCandidate : public CDaviRC {
public:
    CUnkTargetCandidate(CGOTarget* p_target, const DaviString& p_name) : m_target(p_target), m_name(p_name) {}
    virtual ~CUnkTargetCandidate();

    CGOTarget* m_target; // 0x08
    DaviString m_name; // 0x0c
};

class CDaviIniRawTextEntry;

template <class T>
class DaviArray {
public:
    void Insert(T* p_where, int p_count, const T& p_item);

    T* m_items; // 0x00
    int m_count; // 0x04
    int m_capacity; // 0x08
};

template <class T, class K>
class DaviSortedArray : public DaviArray<T> {
public:
    int Search(const K& p_key, bool& p_found) const;

    int Add(const T& p_item, const K& p_key)
    {
        bool found;
        int index = Search(p_key, found);
        if (m_unique && found) {
            return -1;
        }
        Insert(m_items + index, 1, p_item);
        return index;
    }

    int m_descending;
    void* m_compare;
    bool m_unique;
};

typedef DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString> CUnkCandidates;

struct CUnkObjectUser {
    int m_unk0x00[2];
    CDaviGameObject* m_object; // 0x08
};

struct CUnkObjectLink {
    CDaviGameObject* Get() const { return !m_user ? 0 : Object(); }
    CDaviGameObject* Object() const { return m_user->m_object; }

    CUnkObjectUser* m_user;
};

struct CUnkTargetLevel {
    int m_unk0x00[2];
    CUnkObjectLink* m_objects; // 0x08
    int m_count; // 0x0c
    char m_unk0x10[0xb4 - 0x10];
    CUnkCandidates m_candidates; // 0xb4
};

struct CUnkTargetEvent {
    int m_unk0x00[3];
    CUnkTargetLevel* m_level; // 0x0c
};

// CONFIRMED a method of CAppGameStateLoading: 0x00412e10 calls it with its own this pointer.
class CAppGameStateLoading {
public:
    void Unk0x00413aa0(CUnkTargetEvent* p_event);
};

// FUNCTION: KNIGHTRIDER 0x00413aa0
void CAppGameStateLoading::Unk0x00413aa0(CUnkTargetEvent* p_event)
{
    CUnkTargetLevel* level = p_event->m_level;
    for (int i = 0; i < level->m_count; i++) {
        CGOTarget* target = dynamic_cast<CGOTarget*>(level->m_objects[i].Get());
        if (target) {
            const DaviString& name = target->m_name;
            CDaviRCPtr<CUnkTargetCandidate> candidate(new CUnkTargetCandidate(target, name));
            level->m_candidates.Add( reinterpret_cast<const CDaviRCPtr<CDaviIniRawTextEntry>&>(candidate), name);
        }
    }
}
