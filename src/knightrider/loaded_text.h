#ifndef LOADED_TEXT_H
#define LOADED_TEXT_H

#include "davi_string.h"

struct CUnkTextNoMembers {
};

// A text with its key, as it is read from a file. The name is ours.
struct CUnkLoadedText : public CUnkTextNoMembers {
    CUnkLoadedText() : m_key(0) {}
    ~CUnkLoadedText(); // leaf_getters_50d.cpp

    int m_key;
    DaviString m_name; // 0x04
};

#endif // LOADED_TEXT_H
