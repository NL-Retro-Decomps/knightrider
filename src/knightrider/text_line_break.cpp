// Breaking a text into lines that fit a width. The names are ours.

#include "davi_string.h"

struct CUnkTextData;

class CUnkTextMeasurer {
public:
    float Unk0x00401450(CUnkTextData** p_text); // leaf_methods_three.cpp
    float Width(DaviString& p_text) { return Unk0x00401450(reinterpret_cast<CUnkTextData**>(&p_text)); }
    unsigned int Unk0x004014c0(unsigned int p_start);

    DaviString m_text; // 0x00
    char m_unk0x04[0x14 - 0x04];
    float m_limit; // 0x14
};

// Where the line that starts at p_start has to be broken to fit the width.
// FUNCTION: KNIGHTRIDER 0x004014c0
unsigned int CUnkTextMeasurer::Unk0x004014c0(unsigned int p_start)
{
    unsigned int fits = 0;
    unsigned int i;
    for (i = p_start; i < m_text.Length(); i++) {
        if (m_text.Text()[i] == ' ') {
            DaviString part = m_text.Mid(p_start, i - p_start);
            if (Width(part) < m_limit) {
                fits = i;
            }
            else {
                if (!fits) {
                    fits = i;
                }
                return fits;
            }
        }
    }
    DaviString rest = m_text.Mid(p_start, i - p_start);
    if (!(Width(rest) < m_limit) && fits) {
        return fits;
    }
    return m_text.Length();
}
