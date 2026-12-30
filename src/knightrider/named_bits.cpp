// The bits of the names that a text lists. The names are ours.

#include <string.h>

#include "davi_string.h"
#include "separated_text.h"

int Unk0x004dec40(const char* p_text, char p_separator);                        // tiny_methods2.cpp
DaviString Unk0x004dec70(const char* p_text, char p_separator, int p_index); // text_field.cpp

struct CUnkNamedBit {
    DaviString m_name; // 0x00
    int m_unk0x04;
};

class CUnkBitNames {
public:
    int Unk0x004d3270(const DaviString& p_names);

    CUnkNamedBit* m_rows; // 0x00
    int m_count;          // 0x04
};

// A bit for every name in the text, at the place of the name in the list.
// Does not match yet: the loop over the names loads its values in another order.
// FUNCTION: KNIGHTRIDER 0x004d3270
int CUnkBitNames::Unk0x004d3270(const DaviString& p_names)
{
    DaviString name;
    CUnkSeparatedText names;
    int bits = 0;
    names.m_separator = '|';
    names.m_text = p_names;

    int parts = Unk0x004dec40(names.m_text.Text(), names.m_separator);
    int count = m_count;
    for (int i = 0; i < parts; i++) {
        name = Unk0x004dec70(names.m_text.Text(), names.m_separator, i);
        for (int j = 0; j < count; j++) {
            const char* rowName = m_rows[j].m_name.Text();
            const char* wanted = name.Text();
            if (!_strcmpi(rowName, wanted)) {
                bits |= 1 << j;
                break;
            }
        }
    }
    return bits;
}
