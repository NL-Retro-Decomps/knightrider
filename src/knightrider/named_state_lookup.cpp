// Looking up a game state by name in a sorted row. All names are ours.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviGameState {
public:
    virtual void Destroy(int p_free);

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
    virtual ~CDaviGameState();

    int m_refs; // 0x04
};

int Unk0x0043c700(int p_value); // tiny_methods.cpp

class CUnkStatesByName {
public:
    typedef int (*Compare)(CDaviRCPtr<CDaviGameState> p_item, const DaviString& p_name);

    __forceinline int Search(const DaviString& p_name, bool& p_found)
    {
        if (m_states.Count() == 0) {
            p_found = false;
            return 0;
        }
        int first = 0;
        int up = m_descending ? 1 : -1;
        p_found = false;
        int last = m_states.Count() - 1;
        int middle;
        int order;
        do {
            middle = (first + last) / 2;
            order = Unk0x0043c700(m_compare(m_states[middle], p_name));
            if (order == 0) {
                p_found = true;
            }
            else if (order == up) {
                first = middle + 1;
            }
            else {
                last = middle - 1;
            }
        } while (!p_found && first <= last);
        if (!p_found && order == up) {
            return middle + 1;
        }
        return middle;
    }

    int IndexOf(const DaviString& p_name)
    {
        bool found;
        int index = Search(p_name, found);
        return found ? index : -1;
    }

    DaviArray<CDaviRCPtr<CDaviGameState> > m_states; // 0x00
    int m_descending;                                // 0x0c
    Compare m_compare;                               // 0x10
};

class CUnkNamedStates {
public:
    CDaviGameState* Unk0x00420520(const DaviString& p_name);

    char m_unk0x00[0xc4];
    CUnkStatesByName m_byName; // 0xc4
};

// FUNCTION: KNIGHTRIDER 0x00420520
CDaviGameState* CUnkNamedStates::Unk0x00420520(const DaviString& p_name)
{
    return m_byName.m_states[m_byName.IndexOf(p_name)].Get();
}
