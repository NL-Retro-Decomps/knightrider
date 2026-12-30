// Putting an object in a sorted row when it is not there yet. All names are ours; the search and the insert are the
// copies the linker kept of ini_file_system.cpp.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_sorted_array.h"
#include "davi_string.h"
#include "ini_raw_text.h"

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
