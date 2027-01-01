// Making the arguments of a call in a mission script. The names are ours, except those that script_compiler.h calls the
// game's.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS
#include "script_compiler.h"

// As in davi_rc_ptr.h. Without the __forceinline the compiler calls the destructor for the last argument below.
template <>
class CDaviRCPtr<Daemon::CArgument> {
public:
    CDaviRCPtr(Daemon::CArgument* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    __forceinline ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    Daemon::CArgument* m_object; // 0x00
};

// Not a class of the game: a form found by trying. With it the release of an argument is put in place, as the original
// does for one of the four below (0x00555ceb); the other three call 0x00401c40. The plain CDaviRCPtr, with and without
// a limit of inlining, puts more releases in place than the original.
class CUnkReleasedArgument : public Daemon::CArgument {
public:
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
};

// Adds the arguments that are below a node to a call. As in the original, a monitor that is not found gives index -1,
// and what is before the first item is read (0x00555e56).
// Does not match yet: the original has the compiler in ebx and the child in edi, here it is the other way round; and it
// compares with 0 in the second half, where this compares with a register that holds 0.
// FUNCTION: KNIGHTRIDER 0x00555af0
bool Daemon::CCompiler::Unk0x00555af0(CUnkScriptScopes* p_scopes, CExpression* p_argument, CFunctionCall* p_call)
{
    if (p_argument->m_kind == 0xb) {
        if (p_argument->m_argumentCount > 0) {
            CExpression* child = p_argument->m_arguments[0];
            switch (child->m_kind) {
            case 9: {
                CFunctionCall* call = new CFunctionCall;
                p_call->m_row.Add(reinterpret_cast<const CDaviRCPtr<CArgument>&>(CDaviRCPtr<CUnkReleasedArgument>(
                    static_cast<CUnkReleasedArgument*>(new CArgument(call)))));
                if (!Unk0x00555900(p_scopes, child, call)) {
                    return false;
                }
                break;
            }
            case 0xc: {
                DaviString first(p_argument->m_name->m_text);
                DaviString second(child->m_name->m_text);
                CUnkNamePair* names = new CUnkNamePair(first, second);
                p_call->m_row.Add(CDaviRCPtr<CArgument>(new CArgument(names)));
                break;
            }
            }
        }
        else {
            // The kinds of Unk0x00553740: a number, a text and the word "alias" become a text, a name is looked up, and
            // the others add nothing (tables 0x00555f60 and 0x00555f54).
            switch (p_argument->m_name->m_kind) {
            case 1:
            case 6:
            case 0xe:
                p_call->m_row.Add(CDaviRCPtr<CArgument>(new CArgument(p_argument->m_name->m_text)));
                break;
            case 3: {
                CExpression* found = Unk0x00555f70(*p_scopes, p_argument->m_name->m_text);
                if (!found) {
                    m_error = 0x2605;
                    m_message = "semantic error : undefined symbol";
                    return false;
                }
                if (found->m_kind == 3) {
                    CUnkSearch* monitors = reinterpret_cast<CUnkSearch*>(&m_monitors);
                    int index = monitors->IndexOf(p_argument->m_name->m_text);
                    p_call->m_row.Add(CDaviRCPtr<CArgument>(
                        new CArgument(reinterpret_cast<CMonitor**>(monitors->m_items)[index])));
                }
                else if (!Unk0x00555af0(p_scopes, found, p_call)) {
                    return false;
                }
                break;
            }
            }
        }
    }
    else {
        for (int i = 0; i < p_argument->m_argumentCount; i++) {
            if (!Unk0x00555af0(p_scopes, p_argument->Argument(i), p_call)) {
                return false;
            }
        }
    }
    return true;
}
