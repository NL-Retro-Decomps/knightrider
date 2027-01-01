// Looking up a function a script calls, and reading the first of its arguments. All names are ours, except those that
// script_compiler.h calls the game's.

#include "read_value.h"
#include "script_compiler.h"

// FUNCTION: KNIGHTRIDER 0x00555900
bool Daemon::CCompiler::Unk0x00555900(CUnkScriptScopes* p_scopes, CExpression* p_node, CFunctionCall* p_call)
{
    CUnkCompilerToken* const& name = p_node->m_name;
    int index = reinterpret_cast<CUnkSearch*>(&m_functions)->IndexOf(name->m_text);
    if (index == -1) {
        m_error = 0x23e8;
        m_message = DaviString::Format("semantic error : function '%s' not found", p_node->m_name->m_text.Text());
        return false;
    }
    p_call->m_address = (*reinterpret_cast<CUnkScriptFunction***>(&m_functions))[index]->m_address;
    if (p_node->m_argumentCount > 0) {
        if (!Unk0x00555af0(p_scopes, ReadValue(p_node->m_arguments[0]), p_call)) {
            return false;
        }
    }
    return true;
}
