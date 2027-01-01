// Finding one setting in a text with the form of an .ini file, without taking the whole text in. All names are ours.

#include "davi_string.h"

#include <ctype.h>
#include <string.h>

int CompareMemory(const void* p_a, unsigned int p_sizeA, const void* p_b, unsigned int p_sizeB, int p_exact); // text_util.cpp

// How many errors all texts together had.
// GLOBAL: KNIGHTRIDER 0x0065b644
int g_unk0x0065b644;

inline bool IsSpace(char p_char)
{
    return p_char == '\r' || p_char == '\t' || p_char == ' ';
}

// The class of medium_passers.cpp; its constructor is LIKELY 0x004dfa70 (CUnkTextRange in tiny_methods2.cpp), which has
// the same three members.
class CUnkTextPart {
public:
    bool Unk0x004dfa90(const char* p_section, const char* p_key, const char** p_start, int* p_count);

private:
    void SkipSpaces()
    {
        while (IsSpace(*m_at)) {
            m_at++;
        }
    }

    // Goes to this character, or to the end of the line when that comes first, and gives how far that is.
    int SkipTo(char p_char)
    {
        const char* start = m_at;
        while (*m_at && *m_at != p_char && *m_at != '\n') {
            m_at++;
        }
        return m_at - start;
    }

    void SkipLine()
    {
        while (*m_at && *m_at != '\n') {
            m_at++;
        }
    }

    // Gives how many there were.
    int SkipLineEnds()
    {
        const char* start = m_at;
        while (*m_at == '\n') {
            m_at++;
        }
        return m_at - start;
    }

    // Found by trying: the text is a reference, so that the last call reads it again for each character.
    static void TrimEnd(const char* const& p_text, int& p_length)
    {
        while (p_length > 0 && IsSpace(p_text[p_length - 1])) {
            p_length--;
        }
    }

    // The game makes the text and does nothing with it.
    void Error(const char* p_what)
    {
        DaviString text = DaviString::Format("Syntax error in INI/UserData: %s", p_what);
        m_errors++;
        g_unk0x0065b644++;
    }

    const char* m_text; // 0x00
    const char* m_at;   // 0x04
    int m_errors;       // 0x08
};

// Looks up a setting of a section by its name (p_key), and gives where its value begins and how long it is. Its two callers
// are in medium_passers.cpp (0x004dfee4 and 0x004dff55).
// The search ends without a result at an error, at the end of the text and at the section behind the one asked for.
// FUNCTION: KNIGHTRIDER 0x004dfa90
bool CUnkTextPart::Unk0x004dfa90(const char* p_section, const char* p_key, const char** p_start, int* p_count)
{
    m_at = m_text;
    m_errors = 0;
    int sectionLength = strlen(p_section);
    int keyLength = strlen(p_key);
    bool inSection = false;  // in the one asked for
    bool anySection = false; // in any
    for (;;) {
        SkipSpaces();
        if (*m_at == '[') {
            m_at++;
            anySection = true;
            if (inSection) {
                return false;
            }
            SkipSpaces();
            const char* name = m_at;
            int length = SkipTo(']');
            TrimEnd(name, length);
            if (length == 0) {
                Error("Empty section name");
                return false;
            }
            if (*m_at != ']') {
                Error("Missing closing ']'");
                return false;
            }
            m_at++;
            if (length == sectionLength && CompareMemory(name, length, p_section, sectionLength, 0) == 0) {
                inSection = true;
            }
            SkipSpaces();
            SkipLineEnds();
        }
        else if (isalnum(static_cast<unsigned char>(*m_at))) {
            if (!anySection) {
                Error("Setting without section");
                return false;
            }
            const char* name = m_at;
            int length = SkipTo('=');
            if (*m_at != '=') {
                Error("Missing '='");
                return false;
            }
            m_at++;
            if (inSection) {
                TrimEnd(name, length);
                if (length == keyLength && CompareMemory(name, length, p_key, keyLength, 0) == 0) {
                    SkipSpaces();
                    *p_start = m_at;
                    SkipLine();
                    *p_count = m_at - *p_start;
                    TrimEnd(*p_start, *p_count);
                    return true;
                }
                SkipLine();
            }
            else {
                SkipLine();
            }
            SkipLineEnds();
        }
        else if (SkipLineEnds() == 0) {
            // One '/' is enough to skip a line.
            if (*m_at == '/') {
                m_at++;
                SkipLine();
                SkipLineEnds();
            }
            else {
                if (*m_at) {
                    Error("Unexpected character");
                }
                return false;
            }
        }
    }
}
