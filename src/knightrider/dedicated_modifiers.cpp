// The settings of a dedicated object are read, as many as the file holds. The names are ours, except the class names
// the program holds.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct IniSection;

class CDaviIniFile {
public:
    IniSection* FindSection(const char* p_name) const; // ini_file.cpp
};

class CAppGameObjectDedicatedType {
public:
    class CModifier : public CDaviRC {
    public:
        CModifier(); // record_constructors_small.cpp

        char m_unk0x08[0x30 - 8];
    };

    void Unk0x0052a490(CDaviIniFile* p_file);

    char m_unk0x00[0x34];
    CDaviRCPtr<CModifier>* m_items; // 0x34
    int m_count;                    // 0x38
    int m_capacity;                 // 0x3c
};

class CUnkSectionReader {
public:
    bool Unk0x0052a390(IniSection* p_section); // name_compares.cpp
};

CDaviRCPtr<CDaviRC>* Unk0x004c9460(CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last,
                                   CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

// The row of modifiers, which grows as a DaviArray does.
struct CUnkModifierRow {
    void Add(const CDaviRCPtr<CAppGameObjectDedicatedType::CModifier>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = m_count + 1 - m_count;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CAppGameObjectDedicatedType::CModifier>* items =
                (CDaviRCPtr<CAppGameObjectDedicatedType::CModifier>*) operator new(capacity * 4);
            Unk0x004c9460(reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items),
                          reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items + m_count),
                          reinterpret_cast<CDaviRCPtr<CDaviRC>*>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<CAppGameObjectDedicatedType::CModifier>(p_item);
        m_count++;
    }

    CDaviRCPtr<CAppGameObjectDedicatedType::CModifier>* m_items;
    int m_count;
    int m_capacity;
};

// FUNCTION: KNIGHTRIDER 0x0052a490
void CAppGameObjectDedicatedType::Unk0x0052a490(CDaviIniFile* p_file)
{
    int limit = 100;
    for (int i = 0; i < limit; i++) {
        IniSection* section = p_file->FindSection(DaviString::Format("DedicatedObjectSettings%d", i).Text());
        if (section) {
            CDaviRCPtr<CModifier> modifier(new CModifier);
            if (reinterpret_cast<CUnkSectionReader*>(modifier.Get())->Unk0x0052a390(section)) {
                reinterpret_cast<CUnkModifierRow*>(&m_items)->Add(modifier);
                limit += 100;
            }
        }
    }
}
