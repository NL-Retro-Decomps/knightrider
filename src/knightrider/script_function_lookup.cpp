// Looking up a function a script calls, and reading the first of its arguments. All names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_sorted_array.h"
#include "davi_string.h"
#include "ini_raw_text.h"
#include "read_value.h"

// The linker kept one copy of equal searches, the one of ini_file_system.cpp. The row is declared whole, so that
// the search stays a call.
template <>
class DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString> {
public:
    int Search(const DaviString& p_key, bool& p_found) const;

    int IndexOf(const DaviString& p_key) const
    {
        bool found;
        int index = Search(p_key, found);
        return found ? index : -1;
    }
};
typedef DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString> CUnkSearch;

struct CUnkScriptFunction {
    int m_unk0x00[3];
    int m_address; // 0x0c
};

struct CUnkScriptName {
    int m_unk0x00;
    DaviString m_text; // 0x04
};

struct CUnkScriptNode {
    int m_unk0x00[3];
    CUnkScriptNode** m_arguments; // 0x0c
    int m_argumentCount;          // 0x10
    int m_unk0x14;
    CUnkScriptName* m_name;       // 0x18
};

struct CUnkScriptCall {
    int m_unk0x00[2];
    int m_address; // 0x08
};

class CUnkScriptReader {
public:
    bool Unk0x00555900(void* p_context, CUnkScriptNode* p_node, CUnkScriptCall* p_call);
    bool Unk0x00555af0(void* p_context, CUnkScriptNode* p_argument, CUnkScriptCall* p_call);

    char m_unk0x00[0x20];
    int m_error;              // 0x20
    DaviString m_message;     // 0x24
    int m_unk0x28;
    CUnkScriptFunction** m_functions; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x00555900
bool CUnkScriptReader::Unk0x00555900(void* p_context, CUnkScriptNode* p_node, CUnkScriptCall* p_call)
{
    CUnkScriptName* const& name = p_node->m_name;
    int index = reinterpret_cast<CUnkSearch*>(&m_functions)->IndexOf(name->m_text);
    if (index == -1) {
        m_error = 0x23e8;
        m_message = DaviString::Format("semantic error : function '%s' not found", p_node->m_name->m_text.Text());
        return false;
    }
    p_call->m_address = m_functions[index]->m_address;
    if (p_node->m_argumentCount > 0) {
        if (!Unk0x00555af0(p_context, ReadValue(p_node->m_arguments[0]), p_call)) {
            return false;
        }
    }
    return true;
}
