#ifndef DAVI_LANGUAGE_H
#define DAVI_LANGUAGE_H

#include "davi_sorted_array.h"
#include "davi_string.h"

// The texts of the game by number, made on first use. Probably CDaviLanguage; the names here are ours, and the
// class and the global carry those small_calls.cpp has for them.

class CUnkText {
public:
    CUnkText() {}
    CUnkText(int p_id, const DaviString& p_text) : m_id(p_id), m_text(p_text) {}

    int m_id;          // 0x00
    DaviString m_text; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00613b50
class CUnk0x004ddfc0 {
public:
    CUnk0x004ddfc0();
    virtual ~CUnk0x004ddfc0();

    const DaviString& Unk0x004de250(int p_id);

    static int Compare(CUnkText* p_text, const int& p_id);

    DaviSortedArray<CUnkText*, int> m_texts; // 0x04
};

#endif
