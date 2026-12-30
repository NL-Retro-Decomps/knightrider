// Looking a key up in a stack of ini files, the last added first. CDaviIniRawTextEntry is the game's name; the
// other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkIniValue {
    char m_unk0x00[0x04];
    void* m_unk0x04; // 0x04
    int m_type;      // 0x08
    CUnkIniValue* m_inner; // 0x0c
};

class CDaviIniRawTextEntry : public CDaviRC {
public:
    int m_unk0x08;
    CUnkIniValue* m_value; // 0x0c
};

// As in davi_sorted_array.h, without the body: looking up is a call here.
template <class T, class K>
class DaviSortedArray {
public:
    int Search(const K& p_key, bool& p_found) const;

    T* m_items;
};

typedef DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString> CUnkIniTexts;

struct CUnkIniStack {
    CUnkIniTexts** m_files;
    int m_count; // 0x04
};

class CUnkIniReader {
public:
    void* Unk0x00555f70(const CUnkIniStack& p_stack, const DaviString& p_key);
};

// FUNCTION: KNIGHTRIDER 0x00555f70
void* CUnkIniReader::Unk0x00555f70(const CUnkIniStack& p_stack, const DaviString& p_key)
{
    for (int i = p_stack.m_count - 1; i >= 0; i--) {
        CUnkIniTexts* file = p_stack.m_files[i];
        bool found;
        int index = file->Search(p_key, found);
        if (found && index >= 0) {
            CUnkIniValue* value = file->m_items[index]->m_value;
            switch (value->m_type) {
            case 1:
                return value->m_inner->m_unk0x04;
            case 3:
                return value;
            }
            return 0;
        }
    }
    return 0;
}
