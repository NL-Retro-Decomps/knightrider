// Putting one value into a row a number of times: three rows that share the source but not the type of their items. The
// names are ours, except CFixedProperty and CDaviGameState (from the game's RTTI).

#include "davi_array_insert.h"
#include "davi_string.h"

class CDaviGameState;
class CFixedProperty;

template <class T>
class CDaviRCPtr;

// The copy of a counted pointer, which the program folded into one function (game_state_tree.cpp).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    void* m_object; // 0x00
};

// The same for its end and its assignment (ini_file_system.cpp).
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();
    void operator=(const CDaviRCPtr<CFixedProperty>& p_other); // 0x0043b5a0

    void* m_object; // 0x00
};

// A counted pointer that does not mark the count of what it ends (target_settings.cpp).
class CUnkHullPartPtr {
public:
    void operator=(const CUnkHullPartPtr& p_other); // 0x0043ba90

    void* m_object; // 0x00
};

class CUnkNumberRow : public CUnkInsertRow<int> {
public:
    void InsertAt(int p_index, int p_count, const int& p_item);
};

// FUNCTION: KNIGHTRIDER 0x0043c540
void CUnkNumberRow::InsertAt(int p_index, int p_count, const int& p_item)
{
    InsertHere(m_items + p_index, p_count, p_item);
}

// A number and a name (pair_searches.cpp).
struct CUnkNumberedName {
    int m_number;      // 0x00
    DaviString m_name; // 0x04
};

// SYNTHETIC: KNIGHTRIDER 0x0043d280
// CUnkNumberedName::operator=

// FUNCTION: KNIGHTRIDER 0x0043cd30
template <>
void DaviArray<CUnkNumberedName>::Insert(CUnkNumberedName* p_where, int p_count, const CUnkNumberedName& p_item)
{
    static_cast<CUnkInsertRow<CUnkNumberedName>*>(this)->InsertHere(p_where, p_count, p_item);
}

// A number and two counted pointers.
struct CUnkNumberedPair {
    CUnkNumberedPair(const CUnkNumberedPair& p_other); // pair_searches.cpp
    ~CUnkNumberedPair();                               // leaf_constructors_engine.cpp

    int m_number;                       // 0x00
    CDaviRCPtr<CFixedProperty> m_first; // 0x04
    CUnkHullPartPtr m_second;           // 0x08
};

// FUNCTION: KNIGHTRIDER 0x0043cfb0
template <>
void DaviArray<CUnkNumberedPair>::Insert(CUnkNumberedPair* p_where, int p_count, const CUnkNumberedPair& p_item)
{
    static_cast<CUnkInsertRow<CUnkNumberedPair>*>(this)->InsertHere(p_where, p_count, p_item);
}
