// Putting other words in the place of the marked words of a text, without regard to case. The names are ours.

#include "davi_array.h"
#include "davi_string.h"

#include <ctype.h>

class CUnkWordList {
public:
    int Unk0x004e8db0(DaviString& p_text);

    char m_unk0x00[0x08];
    DaviArray<DaviString> m_words;  // 0x08
    DaviArray<DaviString> m_others; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004e8db0
int CUnkWordList::Unk0x004e8db0(DaviString& p_text)
{
    int count = 0;
    int at = p_text.Find("<<", 0);
    while (at >= 0) {
        int left = p_text.Length() - at;
        for (int i = 0; i < m_words.Count(); i++) {
            if ((int) m_words[i].Length() > left) {
                continue;
            }
            const char* word = m_words[i].Text();
            const char* here = p_text.Text() + at;
            while (*word && toupper((unsigned char) *here) == toupper((unsigned char) *word)) {
                word++;
                here++;
            }
            if (!*word) {
                count++;
                p_text.Remove(at, m_words[i].Length() - m_others[i].Length());
                for (int k = 0; k < (int) m_others[i].Length(); k++) {
                    p_text.SetAt(at++, m_others[i].Text()[k]);
                }
                break;
            }
        }
        at = p_text.Find("<<", at);
    }
    return count;
}
