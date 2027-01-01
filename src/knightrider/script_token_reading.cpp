// Taking a mission script apart into words. The names are ours, except those that script_compiler.h calls the game's.

#include "script_compiler.h"

// As methods of the compiler.
static inline CUnkScriptWords* WordsOf(Daemon::CCompiler* p_compiler)
{
    return reinterpret_cast<CUnkScriptWords*>(p_compiler);
}

// Takes the next piece off the text, and gives the one token of the compiler with what it is. The kinds: 0 a comment,
// 1 a number, 2 "monitor", 3 a name, 4 "object", 5 ';', 6 a text, 7 '(', 8 ')', 9 "condition", 0xa "execute", 0xb '{',
// 0xc '}', 0xd '=', 0xe "alias", 0xf '.', 0x10 ',', 0x11 an error, 0x12 the end.
// As in the original, a single '/' and a character that is not known give kind 0x11 and stay on the text, and the single
// '/' leaves no message. One end for all kinds was found by trying: with a `return` in each the code differs.
// FUNCTION: KNIGHTRIDER 0x00553740
CUnkCompilerToken* Daemon::CCompiler::Unk0x00553740(const char*& p_text)
{
    CUnkCompilerToken* token = m_token;
    token->m_kind = 0x11;
    token->m_text = "";
    while (WordsOf(this)->Unk0x00553c80(*p_text)) {
        if (*p_text == '\n') {
            m_line++;
        }
        p_text++;
    }
    if (!*p_text) {
        token->m_kind = 0x12;
        token->m_text = "";
        token->m_line = m_line;
        return token;
    }
    if (*p_text == '/') {
        if (p_text[1] == '/') {
            token->m_kind = 0;
            token->m_text = "";
            while (*p_text != '\n' && *p_text) {
                token->m_text += *p_text++;
            }
            if (*p_text == '\n') {
                m_line++;
                p_text++;
            }
        }
    }
    else if (WordsOf(this)->Unk0x00553c30(*p_text)) {
        token->m_text = "";
        bool point = false;
        while (WordsOf(this)->Unk0x00553c30(*p_text) || *p_text == '.') {
            if (*p_text == '.') {
                if (point) {
                    token->m_kind = 0x11;
                    token->m_line = m_line;
                    m_error = 0xc27;
                    m_message = "syntax error : unexpected '.'";
                    p_text++;
                    return token;
                }
                point = true;
            }
            token->m_text += *p_text++;
        }
        token->m_kind = 1;
    }
    else if (*p_text == ';') {
        token->m_kind = 5;
        token->m_text = "";
        p_text++;
    }
    else if (*p_text == '(') {
        token->m_kind = 7;
        token->m_text = "";
        p_text++;
    }
    else if (*p_text == ')') {
        token->m_kind = 8;
        token->m_text = "";
        p_text++;
    }
    else if (*p_text == '{') {
        token->m_kind = 0xb;
        token->m_text = "";
        p_text++;
    }
    else if (*p_text == '}') {
        token->m_kind = 0xc;
        token->m_text = "";
        p_text++;
    }
    else if (*p_text == '=') {
        token->m_kind = 0xd;
        token->m_text = "";
        p_text++;
    }
    else if (*p_text == '"') {
        token->m_text = "";
        p_text++;
        while (*p_text != '"') {
            if (!*p_text || *p_text == '\n') {
                token->m_kind = 0x11;
                token->m_line = m_line;
                m_error = 0xc1e;
                m_message = "syntax error : expected \"";
                p_text++;
                return token;
            }
            token->m_text += *p_text;
            p_text++;
        }
        p_text++;
        token->m_kind = 6;
    }
    else if (WordsOf(this)->Unk0x00553cb0(p_text, "monitor")) {
        token->m_kind = 2;
        token->m_text = "";
    }
    else if (WordsOf(this)->Unk0x00553cb0(p_text, "alias")) {
        token->m_kind = 0xe;
        token->m_text = "";
    }
    else if (WordsOf(this)->Unk0x00553cb0(p_text, "object")) {
        token->m_kind = 4;
        token->m_text = "";
    }
    else if (WordsOf(this)->Unk0x00553cb0(p_text, "condition")) {
        token->m_kind = 9;
        token->m_text = "";
    }
    else if (WordsOf(this)->Unk0x00553cb0(p_text, "execute")) {
        token->m_kind = 0xa;
        token->m_text = "";
    }
    else if (WordsOf(this)->Unk0x00553c50(*p_text) || *p_text == '_') {
        token->m_text = "";
        while (WordsOf(this)->Unk0x00553c50(*p_text) || WordsOf(this)->Unk0x00553c30(*p_text) || *p_text == '_') {
            token->m_text += *p_text++;
        }
        token->m_kind = 3;
    }
    else if (*p_text == '.') {
        token->m_kind = 0xf;
        token->m_text = "";
        p_text++;
    }
    else if (*p_text == ',') {
        token->m_kind = 0x10;
        token->m_text = "";
        p_text++;
    }
    else {
        m_error = 0xbb9;
        m_message = "syntax error : invalid symbol '";
        m_message += *p_text;
        m_message += '\'';
    }
    token->m_line = m_line;
    return token;
}
