// Making the tree of a mission script from its tokens. The names are ours. script_compiler.h describes the same classes;
// this file has its own, because it needs the functions of the rows in place and as calls.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct IniSection;
class CDaviGameState;
class CUnkRowObject;

// The linker kept one copy of equal functions, which has the name of another class in our symbols.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    void* m_object;
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10
};

template <>
class DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    void Reserve(int p_capacity); // 0x004fb510
};

CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last, CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

// As in script_compiler.h. The kinds follow from the messages below: 3 is a name, 5 ';', 6 a text, 7 '(', 8 ')',
// 9 "condition", 10 "execute", 11 '{', 12 '}' and 13 '='. LIKELY 2 starts a monitor, 14 a declaration, 15 is '.' and
// 16 ','.
struct CUnkCompilerToken {
    int m_kind;        // 0x00
    DaviString m_text; // 0x04
    int m_line;        // 0x08
};

class CUnkLoadSession;

// The pointer to a new node, until the row has it.
class CUnkNewNode {
public:
    __forceinline CUnkNewNode(CUnkLoadSession* p_node);
    __forceinline ~CUnkNewNode();

    CUnkLoadSession* m_node;
};

// The same, where the original has the end of the node in place.
class CUnkNewNodeInPlace {
public:
    __forceinline CUnkNewNodeInPlace(CUnkLoadSession* p_node);
    __forceinline ~CUnkNewNodeInPlace();

    CUnkLoadSession* m_node;
};

// The nodes below a node. The original has the same Add everywhere, LIKELY; the compiler put more or less of it in
// place. The three here say how much.
struct CUnkNodeRow {
    __forceinline int Grown(int p_extra) const
    {
        int capacity = m_count + (m_count > p_extra ? m_count : p_extra);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }
    __forceinline void Add(const CUnkNewNode& p_node);
    template <class Held>
    __forceinline void AddGrowing(const Held& p_node)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(this)->Reserve(Grown(1));
        }
        new (m_items + m_count)
            CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_node));
        m_count++;
    }
    __forceinline void AddInPlace(const CUnkNewNodeInPlace& p_node);

    CUnkLoadSession** m_items; // 0x00
    int m_count;               // 0x04
    int m_capacity;            // 0x08
};

// A node of the tree, LIKELY Daemon::CExpression (script_compiler.h). It has the name that its maker 0x00553d10 uses.
class CUnkLoadSession : public CDaviRC {
public:
    CUnkLoadSession(); // 0x00556f60

    __forceinline void ReleaseInPlace()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_kind;                 // 0x08
    CUnkNodeRow m_children;     // 0x0c
    CUnkCompilerToken* m_token; // 0x18
};

CUnkNewNode::CUnkNewNode(CUnkLoadSession* p_node) : m_node(p_node)
{
    if (m_node) {
        m_node->AddRef();
    }
}

CUnkNewNode::~CUnkNewNode()
{
    if (m_node) {
        m_node->Release();
    }
}

CUnkNewNodeInPlace::CUnkNewNodeInPlace(CUnkLoadSession* p_node) : m_node(p_node)
{
    if (m_node) {
        m_node->AddRef();
    }
}

CUnkNewNodeInPlace::~CUnkNewNodeInPlace()
{
    if (m_node) {
        m_node->ReleaseInPlace();
    }
}

struct CUnkNodeCopy {
    __forceinline CUnkNodeCopy(CUnkLoadSession* p_node) : m_node(p_node)
    {
        if (p_node) {
            p_node->AddRef();
        }
    }

    CUnkLoadSession* m_node;
};

void CUnkNodeRow::Add(const CUnkNewNode& p_node)
{
    if (m_count + 1 > m_capacity) {
        reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(this)->Reserve(
            reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
    }
    new (m_items + m_count) CUnkNodeCopy(p_node.m_node);
    m_count++;
}

void CUnkNodeRow::AddInPlace(const CUnkNewNodeInPlace& p_node)
{
    if (m_count + 1 > m_capacity) {
        int capacity = (m_count > 1 ? m_count : 1) + m_count;
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        CUnkLoadSession** items = (CUnkLoadSession**) operator new(capacity * sizeof(CUnkLoadSession*));
        Unk0x004c9460(reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items),
            reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items + m_count), reinterpret_cast<CDaviRCPtr<CDaviRC>*>(items));
        operator delete(m_items);
        m_items = items;
        m_capacity = capacity;
    }
    new (m_items + m_count) CUnkNodeCopy(p_node.m_node);
    m_count++;
}

// LIKELY Daemon::CCompiler (script_compiler.h); loop_sounds_and_steps.cpp has the same class.
class CUnkStepLoader {
public:
    bool Unk0x00553da0(int p_kind, CUnkLoadSession* p_node, int* p_index);

    char m_unk0x00[0x08];
    CUnkCompilerToken* m_tokens; // 0x08
    int m_count;                 // 0x0c
    char m_unk0x10[0x20 - 0x10];
    int m_error;          // 0x20
    DaviString m_message; // 0x24
};

// Whether the next token is there and of this kind.
#define NEXT_IS(KIND) (*p_index != m_count && m_tokens[*p_index].m_kind == (KIND))

#define FAIL(NUMBER, TEXT)                                                                                              \
    {                                                                                                                  \
        m_error = NUMBER;                                                                                               \
        m_message = TEXT;                                                                                               \
        return false;                                                                                                  \
    }

// Makes a node, puts it below this one and reads the given kind of thing into it.
#define READ(KIND)                                                                                                     \
    {                                                                                                                  \
        CUnkLoadSession* child = new CUnkLoadSession;                                                                  \
        p_node->m_children.Add(child);                                                                                 \
        if (!Unk0x00553da0(KIND, child, p_index)) {                                                                    \
            return false;                                                                                              \
        }                                                                                                              \
    }

#define READ_GROWING(KIND, HELD)                                                                                       \
    {                                                                                                                  \
        CUnkLoadSession* child = new CUnkLoadSession;                                                                  \
        p_node->m_children.AddGrowing(HELD(child));                                                                    \
        if (!Unk0x00553da0(KIND, child, p_index)) {                                                                    \
            return false;                                                                                              \
        }                                                                                                              \
    }

// Reads one thing of a script, of the kind that the caller expects, and everything below it. Gives false, and keeps the
// number of the error and a text, when the tokens do not fit.
// FUNCTION: KNIGHTRIDER 0x00553da0
bool CUnkStepLoader::Unk0x00553da0(int p_kind, CUnkLoadSession* p_node, int* p_index)
{
    p_node->m_kind = p_kind;
    switch (p_kind) {
    case 0: // declarations and monitors
        if (*p_index < m_count) {
            switch (m_tokens[*p_index].m_kind) {
            case 0x12:
                p_node->m_kind = 0xe;
                break;
            case 0xe:
                READ(1)
                break;
            case 2:
                (*p_index)++;
                READ(3)
                READ(0)
                break;
            default:
                FAIL(0x23a3, "syntax error : expected declaration or monitor definition")
            }
            if (m_tokens[*p_index].m_kind == 5) {
                (*p_index)++;
                READ(0)
            }
        }
        else {
            p_node->m_kind = 0xe;
        }
        break;
    case 1: { // a declaration
        CUnkLoadSession* type = new CUnkLoadSession;
        type->m_kind = 0xa;
        type->m_token = &m_tokens[*p_index];
        p_node->m_children.Add(type);
        (*p_index)++;
        if (!NEXT_IS(3))
            FAIL(0x24f3, "syntax error : expected identifier")
        p_node->m_token = &m_tokens[*p_index];
        (*p_index)++;
        if (!NEXT_IS(0xd))
            FAIL(0x2333, "syntax error : expected '='")
        (*p_index)++;
        READ(0xb)
        break;
    }
    case 2: // the declarations of a monitor
        if (*p_index < m_count) {
            if (m_tokens[*p_index].m_kind == 0xe) {
                READ(1)
                if (!NEXT_IS(5))
                    FAIL(0x2333, "syntax error : expected ';'")
                (*p_index)++;
                READ(2)
            }
        }
        else {
            p_node->m_kind = 0xe;
        }
        break;
    case 3: // a monitor
        if (!NEXT_IS(3))
            FAIL(0x24f3, "syntax error : expected identifier")
        p_node->m_token = &m_tokens[*p_index];
        (*p_index)++;
        if (!NEXT_IS(0xb))
            FAIL(0x2333, "syntax error : expected '{'")
        (*p_index)++;
        READ(2)
        READ(4)
        READ(7)
        if (!NEXT_IS(0xc))
            FAIL(0x2333, "syntax error : expected '}'")
        (*p_index)++;
        break;
    case 4: // the condition of a monitor
        if (!NEXT_IS(9))
            FAIL(0x265f, "syntax error : expected 'condition'")
        (*p_index)++;
        if (!NEXT_IS(7))
            FAIL(0x2333, "syntax error : expected '('")
        (*p_index)++;
        if (!NEXT_IS(3))
            FAIL(0x24f3, "syntax error : expected identifier")
        p_node->m_token = &m_tokens[*p_index];
        (*p_index)++;
        if (!NEXT_IS(7))
            FAIL(0x2333, "syntax error : expected '('")
        (*p_index)++;
        READ(5)
        if (!NEXT_IS(8))
            FAIL(0x2333, "syntax error : expected ')'")
        (*p_index)++;
        if (!NEXT_IS(8))
            FAIL(0x2333, "syntax error : expected ')'")
        (*p_index)++;
        if (!NEXT_IS(5))
            FAIL(0x2333, "syntax error : expected ';'")
        (*p_index)++;
        break;
    case 5: // the arguments of a call, or none
        if (*p_index < m_count) {
            switch (m_tokens[*p_index].m_kind) {
            case 1:
            case 3:
            case 4:
            case 6:
                READ(6)
            }
        }
        else {
            p_node->m_kind = 0xe;
        }
        break;
    case 6: // an argument and those after it
        READ(0xb)
        if (m_count > *p_index && m_tokens[*p_index].m_kind == 0x10) {
            (*p_index)++;
            READ(6)
        }
        else if (*p_index == m_count) {
            p_node->m_kind = 0xe;
        }
        break;
    case 7: // what a monitor executes
        if (!NEXT_IS(0xa))
            FAIL(0x2415, "syntax error : expected 'execute'")
        (*p_index)++;
        if (!NEXT_IS(0xb))
            FAIL(0x2333, "syntax error : expected '{'")
        (*p_index)++;
        READ_GROWING(8, CUnkNewNode)
        if (!NEXT_IS(0xc))
            FAIL(0x2333, "syntax error : expected '}'")
        (*p_index)++;
        break;
    case 8: // a row of calls
        if (*p_index < m_count && m_tokens[*p_index].m_kind == 3) {
            READ_GROWING(9, CUnkNewNodeInPlace)
            if (!NEXT_IS(5))
                FAIL(0x2333, "syntax error : expected ';'")
            (*p_index)++;
            READ_GROWING(8, CUnkNewNodeInPlace)
        }
        else if (*p_index == m_count) {
            p_node->m_kind = 0xe;
        }
        break;
    case 9: // a call
        if (!NEXT_IS(3))
            FAIL(0x24f3, "syntax error : expected identifier")
        p_node->m_token = &m_tokens[*p_index];
        (*p_index)++;
        if (!NEXT_IS(7))
            FAIL(0x2333, "syntax error : expected '('")
        (*p_index)++;
        READ_GROWING(5, CUnkNewNodeInPlace)
        if (!NEXT_IS(8))
            FAIL(0x2333, "syntax error : expected ')'")
        (*p_index)++;
        break;
    case 0xb: { // an expression
        int count = m_count;
        if (*p_index < count) {
            switch (m_tokens[*p_index].m_kind) {
            case 3:
                if (*p_index + 1 < m_count && m_tokens[*p_index + 1].m_kind == 7) {
                    READ_GROWING(9, CUnkNewNodeInPlace)
                    break;
                }
            case 6:
                p_node->m_token = &m_tokens[*p_index];
                (*p_index)++;
                break;
            case 4: {
                (*p_index)++;
                if (!NEXT_IS(7))
                    FAIL(0x2333, "syntax error : expected '('")
                (*p_index)++;
                if (!NEXT_IS(6))
                    FAIL(0x23a8, "syntax error : expected a string")
                p_node->m_token = &m_tokens[*p_index];
                (*p_index)++;
                if (!NEXT_IS(8))
                    FAIL(0x2333, "syntax error : expected ')'")
                (*p_index)++;
                if (!NEXT_IS(0xf))
                    FAIL(0x2412, "syntax error : expected property")
                (*p_index)++;
                CUnkLoadSession* child = new CUnkLoadSession;
                p_node->m_children.AddInPlace(child);
                if (!Unk0x00553da0(0xc, child, p_index)) {
                    return false;
                }
                break;
            }
            case 1:
                p_node->m_token = &m_tokens[*p_index];
                (*p_index)++;
                break;
            default:
                FAIL(0x252d, "syntax error : expected an expression")
            }
        }
        else
            FAIL(0x252d, "syntax error : expected an expression")
        break;
    }
    case 0xc: // the name of a property
        if (!NEXT_IS(7))
            FAIL(0x2333, "syntax error : expected '('")
        (*p_index)++;
        if (!NEXT_IS(6))
            FAIL(0x23a8, "syntax error : expected a string")
        p_node->m_token = &m_tokens[*p_index];
        (*p_index)++;
        if (!NEXT_IS(8))
            FAIL(0x2333, "syntax error : expected ')'")
        (*p_index)++;
        break;
    }
    return true;
}