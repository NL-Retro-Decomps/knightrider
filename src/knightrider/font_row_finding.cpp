// A font is looked up by its name, and loaded and added to the row where it is not there yet. The names are ours.

#include <string.h>

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnkLoadedFont : public CDaviRC {
public:
    char m_unk0x08[0x140c - 0x08];
    DaviString m_name; // 0x140c
};

CUnkLoadedFont* Unk0x00486c00(const DaviString& p_name, void* p_application);

CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first,
    CDaviRCPtr<CDaviRC>* p_last,
    CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

class CUnkFontRows {
public:
    CUnkLoadedFont* Unk0x00486f70(const DaviString& p_name, void* p_application);

    CUnkLoadedFont* Find(const DaviString& p_name) const
    {
        for (int i = 0; i < m_count; i++) {
            if (!_strcmpi(m_items[i]->m_name.Text(), p_name.Text())) {
                return m_items[i];
            }
        }
        return 0;
    }

    void Add(const CDaviRCPtr<CUnkLoadedFont>& p_font)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CUnkLoadedFont** items = (CUnkLoadedFont**) operator new(capacity * 4);
            Unk0x004c9460(reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items),
                          reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items + m_count),
                          reinterpret_cast<CDaviRCPtr<CDaviRC>*>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<CUnkLoadedFont>(p_font);
        m_count++;
    }

    char m_unk0x00[0x08];
    CUnkLoadedFont** m_items; // 0x08
    int m_count;              // 0x0c
    int m_capacity;           // 0x10
};

// Does not match yet: registers and the order of a few instructions differ.
// FUNCTION: KNIGHTRIDER 0x00486f70
CUnkLoadedFont* CUnkFontRows::Unk0x00486f70(const DaviString& p_name, void* p_application)
{
    CUnkLoadedFont* font = Find(p_name);
    if (!font) {
        font = Unk0x00486c00(p_name, p_application);
        if (font) {
            Add(CDaviRCPtr<CUnkLoadedFont>(font));
        }
    }
    return font;
}

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00486c00
CUnkLoadedFont* Unk0x00486c00(const DaviString& p_name, void* p_application)
{
    return 0;
}
#pragma auto_inline(on)
