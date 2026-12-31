// The texts that hang on the nodes of a scene: reading a setting from them, putting other words in them, taking them
// away, and finding a node by its name. The names are ours.

#include <string.h>

#include "davi_array.h"
#include "davi_string.h"

// The type records of the engine: each one points at the record of its base class.
class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern CUnkRtti g_unk0x0065ce30; // the type of a text, of leaf_methods_eleven.cpp
extern int g_unk0x0065cdb0;      // the type of a group, of name_links.cpp

class CUnkNiObject {
public:
    virtual void Unk0x00();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04

    bool IsKindOf(const void* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }
};

inline CUnkNiObject* Cast(const void* p_rtti, CUnkNiObject* p_object)
{
    return p_object ? (p_object->IsKindOf(p_rtti) ? p_object : 0) : 0;
}

// The same choice, written so that the result is not tested again.
inline CUnkNiObject* CastEarly(const void* p_rtti, CUnkNiObject* p_object)
{
    if (!p_object) {
        return 0;
    }
    return p_object->IsKindOf(p_rtti) ? p_object : 0;
}

class CUnkTagged : public CUnkNiObject {
public:
    char m_unk0x04[0x0c];
    CUnkTagged* m_next; // 0x10
    const char* m_tag;  // 0x14
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // trivial_methods.cpp: the first text
};

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

class CUnkTextNode : public CUnkNiObject {
public:
    void Unk0x0058c530(CUnkTagged* p_text);

    CUnkTagged* First() { return reinterpret_cast<CUnkTagged*>(reinterpret_cast<CUnk0x00530cd0*>(this)->Unk0x00530cd0()); }
    const char* Name() { return reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(this)->Unk0x004820c0()); }

    char m_unk0x04[0xe4 - 0x04];
    CUnkTextNode** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
    unsigned int m_used; // 0xf0
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0058c530
// CUnkTextNode::Unk0x0058c530

void CUnkTextNode::Unk0x0058c530(CUnkTagged* p_text)
{
}
#pragma auto_inline(on)

const char* Unk0x0048df90(CUnk0x00530cd0* p_from);                       // leaf_methods_eleven.cpp
int Unk0x0048e0c0(CUnkTextNode* p_node, const DaviString& p_text); // file_stream_steps.cpp

// As 0x0048df90 has it.
static inline const char* TextOf(CUnkTextNode* p_node)
{
    for (CUnkTagged* node = p_node->First(); node; node = node->m_next) {
        CUnkTagged* tagged = static_cast<CUnkTagged*>(Cast(&g_unk0x0065ce30, node));
        if (tagged) {
            return tagged->m_tag ? tagged->m_tag : "";
        }
    }
    return "";
}

struct CUnkTextRange {
    CUnkTextRange(const char* p_text); // tiny_methods2.cpp

    const char* m_begin;
    const char* m_at;
    int m_unk0x08;
};

class CUnkTextPart {
public:
    bool Unk0x004dff40(const char* p_text, unsigned int p_length, const char* p_default, DaviString& p_part); // medium_passers.cpp
};

// Reads a setting from the text of a node.
// FUNCTION: KNIGHTRIDER 0x0048e3d0
DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default)
{
    const char* text = TextOf(static_cast<CUnkTextNode*>(p_unk));
    if (text && *text) {
        CUnkTextRange range(text);
        DaviString part;
        reinterpret_cast<CUnkTextPart*>(&range)->Unk0x004dff40(
            p_section, reinterpret_cast<unsigned int>(p_key), p_default, part);
        return part;
    }
    return p_default;
}

// Takes the texts off a node, and off everything below it if asked. Gives their number.
// Does not match yet: the original puts the step that takes a text off behind the loop.
// FUNCTION: KNIGHTRIDER 0x0048dff0
int Unk0x0048dff0(CUnkTextNode* p_node, bool p_below)
{
    int count = 0;
    if (!p_node) {
        return 0;
    }
    bool removed;
    do {
        removed = false;
        for (CUnkTagged* text = p_node->First(); text && !removed; text = text->m_next) {
            if (text && text->IsKindOf(&g_unk0x0065ce30)) {
                p_node->Unk0x0058c530(text);
                removed = true;
                count++;
            }
        }
    } while (removed);
    if (p_below && p_node->IsKindOf(&g_unk0x0065cdb0)) {
        int size = p_node->m_size;
        for (int i = 0; i < size; i++) {
            count += Unk0x0048dff0(p_node->m_children[i], true);
        }
    }
    return count;
}

class CUnkWordList {
public:
    int Unk0x004e8db0(DaviString& p_text); // marked_word_replacing.cpp
    int Unk0x004e8f30(CUnkTextNode* p_node, bool p_below);
};

// Puts other words in the place of the marked ones in the text of a node, and gives their number.
// FUNCTION: KNIGHTRIDER 0x004e8f30
int CUnkWordList::Unk0x004e8f30(CUnkTextNode* p_node, bool p_below)
{
    int count = 0;
    const char* text = Unk0x0048df90(reinterpret_cast<CUnk0x00530cd0*>(p_node));
    if (text) {
        DaviString changed(text);
        int here = Unk0x004e8db0(changed);
        if (here) {
            Unk0x0048e0c0(p_node, changed);
            count = here;
        }
    }
    if (p_below) {
        for (unsigned int i = 0; i < p_node->m_size; i++) {
            CUnkTextNode* child = static_cast<CUnkTextNode*>(CastEarly(&g_unk0x0065cdb0, p_node->m_children[i]));
            if (child) {
                count += Unk0x004e8f30(child, p_below);
            }
        }
    }
    return count;
}

class CUnkNodeFinder {
public:
    CUnkTextNode* Unk0x0052db80(CUnkTextNode* p_node, const DaviString& p_name);
};

// The node with a name, from a node downwards.
// FUNCTION: KNIGHTRIDER 0x0052db80
CUnkTextNode* CUnkNodeFinder::Unk0x0052db80(CUnkTextNode* p_node, const DaviString& p_name)
{
    if (p_node && p_node->Name()) {
        const char* name = p_node->Name();
        if (strcmpi(p_name.Text(), name) != 0) {
            for (unsigned int i = 0; i < p_node->m_used; i++) {
                CUnkTextNode* child = static_cast<CUnkTextNode*>(Cast(&g_unk0x0065cdb0, p_node->m_children[i]));
                if (child) {
                    CUnkTextNode* found = Unk0x0052db80(child, p_name);
                    if (found) {
                        return found;
                    }
                }
            }
            return 0;
        }
        return p_node;
    }
    return 0;
}
