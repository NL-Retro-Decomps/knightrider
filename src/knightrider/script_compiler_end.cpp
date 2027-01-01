// The destructor of Daemon::CCompiler, the base of CAppMissionCompiler. The class name is the game's (from its RTTI),
// the other names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CFixedProperty;

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940
    void* m_object;
};

class CUnkSessionHolder {
public:
    void Unk0x005533b0(CDaviRC* p_session); // leaf_methods_three.cpp
};

struct CUnkNumberedName {
    ~CUnkNumberedName();

    int m_number;
    int m_unk0x04;
    DaviString m_name;
};

void Unk0x004a8db0(CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last); // race_chunk_destructor.cpp

struct CUnkHeldRow {
    ~CUnkHeldRow()
    {
        Unk0x004a8db0(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CDaviRCPtr<CDaviRC>* m_items;
    int m_count;
    int m_capacity;
};

struct CUnkCompilerToken {
    int m_kind;
    DaviString m_text;
};

namespace Daemon
{
    // VTABLE: KNIGHTRIDER 0x00618908
    class CCompiler : public CDaviRC {
    public:
        virtual ~CCompiler();

        DaviArray<CUnkNumberedName> m_names; // 0x08
        CUnkCompilerToken* m_token; // 0x14
        DaviString m_unk0x18;
        int m_unk0x1c;
        int m_unk0x20;
        DaviString m_message; // 0x24
        CDaviRCPtr<CDaviRC> m_session; // 0x28
        DaviArray<CDaviRCPtr<CFixedProperty> > m_functions; // 0x2c
        char m_unk0x38[0x44 - 0x38];
        CUnkHeldRow m_players; // 0x44
        char m_unk0x50[0x5c - 0x50];
        CUnkHeldRow m_unk0x5c; // 0x5c
    };
}

// FUNCTION: KNIGHTRIDER 0x00553270
Daemon::CCompiler::~CCompiler()
{
    delete m_token;
    reinterpret_cast<CUnkSessionHolder*>(this)->Unk0x005533b0(m_session.Get());
    m_session = 0;
}
