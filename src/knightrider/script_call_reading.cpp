// Reads a row of calls of a mission script. Daemon::CFunctionCall is the game's name (from its RTTI), the others are
// ours.

#define DAVI_RC_CALLS_BASE_CONSTRUCTOR
#include "davi_rc.h"
#include "davi_rc_ptr.h"

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

class CUnkRowObject;

template <class T>
class DaviArray {
public:
    void Reserve(int p_capacity);
};

struct CUnkScriptCall;

struct CUnkArgRow {
    CUnkArgRow() : m_items(0), m_count(0), m_capacity(0) {}
    void* m_items;
    int m_count;
    int m_capacity;
};

namespace Daemon
{
    // VTABLE: KNIGHTRIDER 0x00618920
    class CFunctionCall : public CDaviRC {
    public:
        CFunctionCall() {}
        virtual ~CFunctionCall();

        int m_address;
        CUnkArgRow m_row;
    };
}

struct CUnkScriptNode {
    int m_unk0x00[3];
    CUnkScriptNode** m_arguments; // 0x0c
    int m_argumentCount; // 0x10
};

struct CUnkCallRow {
    void Add(const CDaviRCPtr<Daemon::CFunctionCall>& p_call)
    {
        int extra = 1;
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(this)->Reserve(capacity);
        }
        new (m_items + m_count) CDaviRCPtr<Daemon::CFunctionCall>(p_call);
        m_count++;
    }

    CDaviRCPtr<Daemon::CFunctionCall>* m_items;
    int m_count;
    int m_capacity;
};

struct CUnkScriptBlock {
    int m_unk0x00[2];
    CUnkCallRow m_calls; // 0x08
};

class CUnkScriptReader {
public:
    bool Unk0x00555900(void* p_context, CUnkScriptNode* p_node, CUnkScriptCall* p_call);
    bool Unk0x005559b0(void* p_context, CUnkScriptNode* p_node, CUnkScriptBlock* p_block);
};

// The row is a chain: a call, and the rest of the row.
// FUNCTION: KNIGHTRIDER 0x005559b0
bool CUnkScriptReader::Unk0x005559b0(void* p_context, CUnkScriptNode* p_node, CUnkScriptBlock* p_block)
{
    switch (p_node->m_argumentCount) {
    case 0:
        return true;
    case 2:
    
    {
        CUnkScriptNode* first = p_node->m_arguments[0];
        Daemon::CFunctionCall* call = new Daemon::CFunctionCall;
        p_block->m_calls.Add(CDaviRCPtr<Daemon::CFunctionCall>(call));
        if (!Unk0x00555900(p_context, first, reinterpret_cast<CUnkScriptCall*>(call))) {
            return false;
        }
        return Unk0x005559b0(p_context, p_node->m_arguments[1], p_block) ? true : false;
    }
    }
    return false;
}
