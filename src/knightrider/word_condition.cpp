// Testing a word against a condition. All names are ours.

#include "davi_string.h"

#include <string.h>

class CUnkWordCondition {
public:
    bool Unk0x004e0130(const DaviString& p_text) const;

    DaviString m_word; // 0x00
    int m_kind;        // 0x04: any, at the start, somewhere, equal
    bool m_exact;      // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004e0130
bool CUnkWordCondition::Unk0x004e0130(const DaviString& p_text) const
{
    switch (m_kind) {
    case 0:
        return false;
    case 1:
        return true;
    case 2:
        if (!m_exact) {
            return !p_text.FindNoCase(m_word, 0);
        }
        return !p_text.Find(m_word, 0);
    case 3:
        if (!m_exact) {
            return p_text.FindNoCase(m_word, 0) >= 0;
        }
        return p_text.Find(m_word, 0) >= 0;
    case 4:
        if (!m_exact) {
            return !strcmpi(p_text.Text(), m_word.Text());
        }
        return !strcmp(p_text.Text(), m_word.Text());
    }
    return false;
}
