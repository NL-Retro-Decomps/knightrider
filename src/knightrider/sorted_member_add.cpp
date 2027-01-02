// Putting an object in a sorted row when it is not there yet. All names are ours; the search and the insert are the
// copies the linker kept of ini_file_system.cpp.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_sorted_array.h"
#include "davi_string.h"
#include "ini_raw_text.h"

// The row with its insert in ini_file_system.cpp: only the whole class keeps the compiler from making one here.
template <>
class DaviArray<CDaviRCPtr<CDaviIniRawTextEntry> > {
public:
    void Insert(CDaviRCPtr<CDaviIniRawTextEntry>* p_where, int p_count, const CDaviRCPtr<CDaviIniRawTextEntry>& p_item);
    void InsertAt(int p_index, const CDaviRCPtr<CDaviIniRawTextEntry>& p_item) { Insert(m_items + p_index, 1, p_item); }
    const CDaviRCPtr<CDaviIniRawTextEntry>& operator[](int p_index) const { return m_items[p_index]; }
    int Count() const { return m_count; }

protected:
    CDaviRCPtr<CDaviIniRawTextEntry>* m_items; // 0x00
    int m_count;                               // 0x04
    int m_capacity;                            // 0x08
};

typedef DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString> CUnkSearch;
template <>
int CUnkSearch::Search(const DaviString& p_key, bool& p_found) const;

class CUnkMemberSet {
public:
    bool Unk0x004dd9c0(CDaviIniRawTextEntry* p_member);
};

// The row orders its objects by themselves, so the object is the key.
// FUNCTION: KNIGHTRIDER 0x004dd9c0
bool CUnkMemberSet::Unk0x004dd9c0(CDaviIniRawTextEntry* p_member)
{
    CUnkSearch* row = reinterpret_cast<CUnkSearch*>(this);
    const DaviString& key = reinterpret_cast<const DaviString&>(p_member);
    if (row->IndexOf(key) < 0) {
        row->Add(p_member, key);
        return true;
    }
    return false;
}
