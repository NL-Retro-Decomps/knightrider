// The director adds a game state to its row, which is sorted by name, and looks one up. CDaviGameState is the game's name (from its RTTI);
// the others are ours. CONFIRMED that 0x00411170 (loading_cameras_making.cpp) gives it a CDaviCameraController, which has its name at
// 0x08 too (made by 0x0041dce0): CDaviGameState is LIKELY the wrong type here.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviGameState : public CDaviRC {
public:
    DaviString m_name; // 0x08
};

class CDaviIniRawTextEntry;

template <class T>
class DaviArray;

// The linker kept one copy of the inserting for all rows of counted pointers.
template <>
class DaviArray<CDaviRCPtr<CDaviIniRawTextEntry> > {
public:
    void Insert(CDaviRCPtr<CDaviIniRawTextEntry>* p_where, int p_count, const CDaviRCPtr<CDaviIniRawTextEntry>& p_item);
};

class CLeaf0x004a6a80 {
public:
    int* Unk0x004a6a80(int p_index); // leaf_getters_50.cpp: the item of a row
};

class CLeaf0x0041e1d0 {
public:
    void Unk0x0041e1d0(int p_unk); // leaf_getters_50.cpp
};

typedef CDaviRCPtr<CDaviGameState> CUnkStatePtr;

class CUnkStatesByName {
public:
    typedef int (*Compare)(CUnkStatePtr p_item, const DaviString& p_name);

    __forceinline void Search(const DaviString& p_name, int& p_index, bool& p_found)
    {
        if (m_count == 0) {
            p_index = 0;
            p_found = false;
            return;
        }
        int first = 0;
        int up = m_descending ? 1 : -1;
        p_found = false;
        int last = m_count - 1;
        int middle;
        int order;
        do {
            middle = (first + last) / 2;
            order = m_compare(
                *reinterpret_cast<CUnkStatePtr*>(reinterpret_cast<CLeaf0x004a6a80*>(this)->Unk0x004a6a80(middle)), p_name);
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
            p_index = middle + 1;
        }
        else {
            p_index = middle;
        }
    }

    __forceinline int Add(const CUnkStatePtr& p_item, const DaviString& p_name)
    {
        bool found;
        int index;
        Search(p_name, index, found);
        if (m_unique && found) {
            return -1;
        }
        reinterpret_cast<DaviArray<CDaviRCPtr<CDaviIniRawTextEntry> >*>(this)->Insert(
            reinterpret_cast<CDaviRCPtr<CDaviIniRawTextEntry>*>(m_items + index), 1,
            reinterpret_cast<const CDaviRCPtr<CDaviIniRawTextEntry>&>(p_item));
        return index;
    }

    __forceinline int IndexOf(const DaviString& p_name)
    {
        bool found;
        int index;
        Search(p_name, index, found);
        return found ? index : -1;
    }

    CUnkStatePtr* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
    int m_descending;      // 0x0c
    Compare m_compare;     // 0x10
    bool m_unique;         // 0x14
};

class CUnkStateDirector {
public:
    void Unk0x004205b0(CDaviGameState* p_state);

    char m_unk0x00[0xc4];
    CUnkStatesByName m_byName; // 0xc4
    int m_first;               // 0xdc
    int m_current;             // 0xe0
};

class CUnk0x00420450 {
public:
    void Unk0x00420450(void* p_name); // the same object, as movie_sequence.cpp knows it
};

// The first one that is added becomes the current one.
// Does not match yet: two registers are swapped, this and the state.
// FUNCTION: KNIGHTRIDER 0x004205b0
void CUnkStateDirector::Unk0x004205b0(CDaviGameState* p_state)
{
    reinterpret_cast<CLeaf0x0041e1d0*>(p_state)->Unk0x0041e1d0(reinterpret_cast<int>(this));
    m_byName.Add(CUnkStatePtr(p_state), p_state->m_name);
    if (m_current < 0) {
        m_current = 0;
    }
}

// Makes the state with this name the current one.
// FUNCTION: KNIGHTRIDER 0x00420450
void CUnk0x00420450::Unk0x00420450(void* p_name)
{
    CUnkStateDirector* director = reinterpret_cast<CUnkStateDirector*>(this);
    director->m_current = director->m_byName.IndexOf(*static_cast<const DaviString*>(p_name));
    if (director->m_current < 0) {
        director->m_current = director->m_first;
    }
}
