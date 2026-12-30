#ifndef SEPARATED_TEXT_H
#define SEPARATED_TEXT_H

#include "davi_string.h"

// A text of parts with a character between them. The names are ours.
class CUnkSeparatedText {
public:
    CUnkSeparatedText(); // 0x004de9f0

    DaviString m_text; // 0x00
    char m_separator;  // 0x04
};

#endif
