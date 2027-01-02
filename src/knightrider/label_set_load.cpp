// Reading the texts of the game from a file. The names are ours.

#include "davi_language.h"
#include "davi_rc.h"
#include "davi_setting.h"

class CDaviIniFile;

class CUnkIniLine {
public:
    DaviString Unk0x004dd820() const; // leaf_methods_three.cpp
};

class CDaviStringPool : public CDaviRC {
public:
    CDaviStringPool(); // copy_constructors.cpp

    DaviSortedArray<DaviString, DaviString> m_strings; // 0x08
};

class CUnkPoolLookup {
public:
    DaviString& Unk0x004e11e0(const DaviString& p_name); // string_pool_lookup.cpp
};

struct CUnkTextLines {
    char m_unk0x00[0x04];
    DaviArray<CDaviSettingInfo*> m_lines; // 0x04
};

// The row of davi_language.h with the search in place, in the form of director_state_adding.cpp.
class CUnkTextsByNumber : public DaviArray<CUnkText*> {
public:
    typedef int (*Compare)(CUnkText* p_text, const int& p_id);

    __forceinline void Search(const int& p_id, int& p_index, bool& p_found)
    {
        if (m_count == 0) {
            p_index = 0;
            p_found = false;
            return;
        }
        int up = m_descending ? 1 : -1;
        int first = 0;
        int last = m_count - 1;
        p_found = false;
        int middle;
        int order;
        do {
            middle = (first + last) / 2;
            order = m_compare(
                m_items[middle], p_id);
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

    // Gives the place, or -1 when the number is there already.
    __forceinline int Add(CUnkText* const& p_text, const int& p_id)
    {
        bool found;
        int index;
        Search(p_id, index, found);
        if (m_unique && found) {
            return -1;
        }
        InsertAt(index, p_text);
        return index;
    }

    int m_descending;  // 0x0c
    Compare m_compare; // 0x10
    bool m_unique;     // 0x14
};

// The class of davi_language.h, under the name that application_settings.cpp calls it by.
class CUnkLabelSet : public CUnk0x004ddfc0 {
public:
    void Unk0x004ddfe0(CDaviIniFile* p_file);
};

// Adds a text for every line of [TEXT], "number=text", and then lets the texts that are the same share their memory.
// Does not match yet: the original keeps the category and the counter in registers, and reads the line after it has
// made room for the text (0x004de027).
#pragma inline_depth(5)
// FUNCTION: KNIGHTRIDER 0x004ddfe0
void CUnkLabelSet::Unk0x004ddfe0(CDaviIniFile* p_file)
{
    CUnkTextLines* lines
        = reinterpret_cast<CUnkTextLines*>(reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("TEXT"));
    for (int i = 0; i < lines->m_lines.Count(); i++) {
        CDaviSettingInfo* line = lines->m_lines[i];
        CUnkText* text = new CUnkText(
            reinterpret_cast<CUnkIniLine*>(line)->Unk0x004dd820().ToInt(), line->Unk0x004dd850());
        reinterpret_cast<CUnkTextsByNumber&>(m_texts).Add(text, text->m_id);
    }
    CDaviStringPool pool;
    for (int j = 0; j < m_texts.Count(); j++) {
        m_texts[j]->m_text = reinterpret_cast<CUnkPoolLookup&>(pool).Unk0x004e11e0(m_texts[j]->m_text);
    }
}
#pragma inline_depth()
