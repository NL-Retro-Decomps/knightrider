// The constructor of the compiler of mission scripts. LIKELY it gives it the commands that every script has: it passes six names,
// each with a function, to 0x005563b0. Daemon::CCompiler is the game's name (from its RTTI), as are the words of the scripts; the
// other names are ours.

#define DAVI_RC_PUTS_BASE_CONSTRUCTOR_IN_PLACE
#include "davi_rc.h"
#include "davi_string.h"

namespace Daemon {
class CArgument;
}

struct CUnkScriptContext;
struct CUnkScriptArguments;

typedef Daemon::CArgument* (*MissionCommand)(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments);

// The six lie in the scrambled pages (docs/research/open-questions.md), so they cannot be read. LIKELY they have the
// type of the other commands, because 0x00436d90 passes those to the same 0x005563b0, and do what the words below say.
Daemon::CArgument* MissionCommand0x00556520(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments);
Daemon::CArgument* MissionCommand0x00556540(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments);
Daemon::CArgument* MissionCommand0x00556580(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments);
Daemon::CArgument* MissionCommand0x00556590(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments);
Daemon::CArgument* MissionCommand0x005565a0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments);
Daemon::CArgument* MissionCommand0x005565e0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments);

// How the entries of a table are compared with a key. For 0x005564d0 (director_constructing.cpp) that is LIKELY, the commands by
// their name: it lies in the scrambled pages, but it is stored in its table where the next table has 0x005531b0.
void Unk0x005564d0();
template <class T>
class CDaviRCPtr;
class CUnkNamedAt0x08;
class CUnkNamedAt0x20;
int Unk0x005531b0(CDaviRCPtr<CUnkNamedAt0x08> p_entry, const DaviString& p_key); // name_comparators.cpp
int Unk0x00553200(CDaviRCPtr<CUnkNamedAt0x20> p_entry, const DaviString& p_key); // name_comparators.cpp

struct CUnkPlainRow {
    __forceinline CUnkPlainRow() : m_items(0), m_count(0), m_capacity(0) {}

    void* m_items;  // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// A row that is kept in order.
struct CUnkSymbolTable : public CUnkPlainRow {
    __forceinline CUnkSymbolTable(void* p_compare) : m_descending(0), m_compare(p_compare), m_unique(true) {}

    int m_descending; // 0x0c
    void* m_compare;  // 0x10
    bool m_unique;    // 0x14
};

// A piece of the text of a script.
struct CUnkCompilerToken {
    int m_kind;        // 0x00
    DaviString m_text; // 0x04
    int m_line;        // 0x08
};

// The members are those of script_compiler.h. Found by trying: the constructors of the bases and the rows have to be forced in place.
namespace Daemon {
class CCompiler : public CDaviRC {
public:
    __forceinline CCompiler()
        : m_token(0), m_line(0), m_error(0), m_session(0), m_functions(Unk0x005564d0), m_monitors(Unk0x005531b0),
          m_unk0x5c(Unk0x00553200), m_unk0x74(false), m_unk0x75(false)
    {
    }
    virtual ~CCompiler(); // script_compiler_end.cpp

    CUnkPlainRow m_tokens;       // 0x08
    CUnkCompilerToken* m_token;  // 0x14
    DaviString m_unk0x18;        // 0x18
    int m_line;                  // 0x1c
    int m_error;                 // 0x20
    DaviString m_message;        // 0x24
    void* m_session;             // 0x28
    CUnkSymbolTable m_functions; // 0x2c
    CUnkSymbolTable m_monitors;  // 0x44
    CUnkSymbolTable m_unk0x5c;   // 0x5c
    bool m_unk0x74;              // 0x74
    bool m_unk0x75;              // 0x75
};
}

// The same class under the name of mission_compiler.h, whose CAppMissionCompiler calls this constructor. It has no table of its
// own, so that the table of Daemon::CCompiler is the one that is stored, as in the original.
class __declspec(novtable) CUnkScriptCompiler : public Daemon::CCompiler {
public:
    CUnkScriptCompiler();

    // mission_compiler.cpp. LIKELY it adds a command: it lies in the scrambled pages, but 0x00553010 and 0x00436d90 pass it a name
    // and a function each time.
    void Unk0x005563b0(const DaviString& p_name, MissionCommand p_command);
};

// Does not match yet: only the addresses of the six commands differ. They are not in our program, because they cannot be read.
// FUNCTION: KNIGHTRIDER 0x00553010
CUnkScriptCompiler::CUnkScriptCompiler()
{
    m_token = new CUnkCompilerToken;
    Unk0x005563b0("activate", MissionCommand0x00556520);
    Unk0x005563b0("deactivate", MissionCommand0x00556540);
    Unk0x005563b0("always", MissionCommand0x00556580);
    Unk0x005563b0("never", MissionCommand0x00556590);
    Unk0x005563b0("string_is_same", MissionCommand0x005565a0);
    Unk0x005563b0("is_greater_or_equal", MissionCommand0x005565e0);
}
