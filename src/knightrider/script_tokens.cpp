// Cuts the text of a script into tokens. Daemon::CCompiler is the game's name (from its RTTI), the others are ours.
// script_compiler.h has the whole class; the file stands apart because the kept tokens have another type here.

#include "davi_array.h"
#include "davi_string.h"

// With this depth the copy and the end of a token in Reserve are calls, as in the original, and the others stay in place.
#pragma inline_depth(4)

// A flag and a number in the same room. Its copy writes both, as in leaf_methods_three.cpp.
struct CUnkTagged {
    CUnkTagged() {}
    CUnkTagged(const CUnkTagged& p_other)
    {
        m_flag = p_other.m_flag;
        m_number = p_other.m_number;
    }

    union {
        char m_flag;
        int m_number;
    };
};

struct CUnkCompilerToken {
    CUnkTagged m_kind; // 0x00: 0 for what is skipped, 0x11 for an error, 0x12 for the end (script_token_reading.cpp)
    DaviString m_text; // 0x04
    int m_line;        // 0x08
};

// The copy of a token. Its bytes cannot be read: it lies in the scrambled pages (docs/research/open-questions.md). That it
// is this copy is LIKELY, from the place where it is called.
// LIBRARY: KNIGHTRIDER 0x00556680
// CUnkCompilerToken::CUnkCompilerToken

// The destructor of a token is the one of this type: the linker kept one copy (pair_searches.cpp).
struct CUnkNumberedName {
    int m_number;      // 0x00
    DaviString m_name; // 0x04
};

// As DaviArray, whose end of an item has the other type here.
struct CUnkTokenRow {
    void Clear()
    {
        DestroyItems(m_items, m_items + m_count);
        m_count = 0;
    }
    void Reserve(int p_capacity)
    {
        CUnkCompilerToken* items = (CUnkCompilerToken*) operator new(p_capacity * sizeof(CUnkCompilerToken));
        CUnkCompilerToken* to = items;
        CUnkCompilerToken* end = m_items + m_count;
        for (CUnkCompilerToken* from = m_items; from != end; from++) {
            new (to) CUnkCompilerToken(*from);
            reinterpret_cast<CUnkNumberedName*>(from)->~CUnkNumberedName();
            to++;
        }
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }
    int NextCapacity(int p_more) const
    {
        int capacity = m_count + (m_count > p_more ? m_count : p_more);
        if (capacity > 0xaaaaaaa) {
            capacity = 0xaaaaaaa;
        }
        return capacity;
    }
    void MakeRoom(int p_more)
    {
        if (m_count + p_more > m_capacity) {
            Reserve(NextCapacity(p_more));
        }
    }
    void Add(const CUnkCompilerToken& p_item)
    {
        MakeRoom(1);
        new (m_items + m_count) CUnkCompilerToken(p_item);
        m_count++;
    }

    CUnkCompilerToken* m_items; // 0x00
    int m_count;                // 0x04
    int m_capacity;             // 0x08
};

namespace Daemon
{
    class CCompiler {
    public:
        CUnkCompilerToken* Unk0x00553740(const char*& p_text); // script_token_reading.cpp: the next one
    };
}

class CDaviSettingInfo {
public:
    void Unk0x004b9a60(const DaviString& p_help); // effect_target_settings.cpp: does nothing
};

// Daemon::CCompiler, under the name of loop_sounds_and_steps.cpp.
class CUnkStepLoader {
public:
    bool Unk0x005535d0(DaviString* p_text);

    char m_unk0x00[0x08];
    CUnkTokenRow m_tokens; // 0x08
    char m_unk0x14[0x1c - 0x14];
    int m_line; // 0x1c
};

// Gives false at the first error. The last token that is kept is the end.
// FUNCTION: KNIGHTRIDER 0x005535d0
bool CUnkStepLoader::Unk0x005535d0(DaviString* p_text)
{
    m_tokens.Clear();
    m_line = 1;
    const char* text = p_text->Text();
    bool end = false;
    while (!end) {
        CUnkCompilerToken* token = reinterpret_cast<Daemon::CCompiler*>(this)->Unk0x00553740(text);
        if (token->m_kind.m_number == 0x11) {
            reinterpret_cast<CDaviSettingInfo*>(this)->Unk0x004b9a60(*reinterpret_cast<const DaviString*>(token));
            return false;
        }
        end = token->m_kind.m_number == 0x12;
        if (token->m_kind.m_number) {
            m_tokens.Add(*token);
        }
    }
    return true;
}
