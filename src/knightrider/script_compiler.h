// The compiler of mission scripts: what it reads, and what it makes of that. Daemon::CCompiler, CExpression, CMonitor,
// CSymbol, CFunctionCall, CExecute and CArgument are the game's names (from its RTTI); the members and all other names
// are ours. mission_compiler.h describes the class that the game derives from the compiler.
//
// Which class is which. CONFIRMED by a function that stores the table: CCompiler 0x00618908 (0x00553270), CExecute
// 0x00618918 (0x00555450), CFunctionCall 0x00618920 (0x005559b0, 0x00555450, 0x00555af0), CSymbol 0x00618928
// (0x00555740) and CArgument 0x0060f08c (0x00555af0). STRONGLY SUPPORTED: CExpression, CMonitor, and that the functions
// below are methods of CCompiler: they pass on their own `this`, and its members are where 0x00553270 has them.
//
// Older files describe some of these classes for themselves, as far as they need them: member_destructors_three.cpp
// (CSymbol), array_member_destructors.cpp (CFunctionCall), member_deleting_destructors.cpp, mission_compiler_end.cpp and
// script_compiler_start.cpp (CCompiler), mission_compiler.cpp, mission_difficulty.cpp, static_pointers_552ea0.cpp, played_back_vehicle_step.cpp and
// scripted_chopper.cpp (CArgument). CUnkScriptCompiler in mission_compiler.h is CCompiler without its members.
// CUnkStepLoader in loop_sounds_and_steps.cpp is CCompiler too, STRONGLY SUPPORTED: 0x005535d0 calls 0x00553740, and
// 0x00555260 calls 0x00555740 and 0x00555450, with their own `this`.

#ifndef SCRIPT_COMPILER_H
#define SCRIPT_COMPILER_H

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct IniEntry;
struct IniSection;
struct IniUse;
class CDaviGameState;
class CDaviIniFile;
class CDaviIniRawTextEntry;
class CFixedProperty;
struct CUnkMenuValue;
class CUnkNamedAt0x08;
class CUnkRowObject;

// The linker kept one copy of equal functions, which has the name of another class in our symbols. They are only
// declared here, so that they are called.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    void* m_object;
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940
    void* m_object;
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10
};

template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity); // 0x0043bd00
};

template <>
class DaviArray<CDaviIniFile*> {
public:
    void Remove(int p_index, int p_count); // 0x004a88d0
};

template <>
class DaviArray<CUnkMenuValue> {
public:
    void Clear(bool p_free); // 0x0043bee0
};

template <>
class DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    void Reserve(int p_capacity); // 0x004fb510
};

template <>
class DaviArray<CDaviRCPtr<CDaviIniRawTextEntry> > {
public:
    void Insert(CDaviRCPtr<CDaviIniRawTextEntry>* p_where, int p_count,
        const CDaviRCPtr<CDaviIniRawTextEntry>& p_item); // 0x004ddb50
};

// The start of every row here: an empty one is made with 0x004a8570, or in place.
template <>
class DaviArray<IniUse*> {
public:
    DaviArray() : m_items(0), m_count(0), m_capacity(0) {}

    IniUse** m_items; // 0x00
    int m_count;      // 0x04
    int m_capacity;   // 0x08
};

int Unk0x005531b0(CDaviRCPtr<CUnkNamedAt0x08> p_entry, const DaviString& p_key); // name_comparators.cpp

// As in davi_sorted_array.h, without the body of the search, which is the one of ini_file_system.cpp.
template <class T, class K>
class DaviSortedArray;

template <>
class DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString> : public DaviArray<IniUse*> {
public:
    typedef int (*Compare)(CDaviRCPtr<CUnkNamedAt0x08> p_entry, const DaviString& p_key);

    DaviSortedArray(Compare p_compare, bool p_unique = true)
        : m_descending(0), m_compare(p_compare), m_unique(p_unique)
    {
    }
    ~DaviSortedArray() { reinterpret_cast<DaviArray<CUnkMenuValue>*>(this)->Clear(true); }

    int Search(const DaviString& p_key, bool& p_found) const; // 0x004d9280

    int IndexOf(const DaviString& p_key) const
    {
        bool found;
        int index = Search(p_key, found);
        return found ? index : -1;
    }

    int Add(const CDaviRCPtr<CDaviIniRawTextEntry>& p_item, const DaviString& p_key)
    {
        bool found;
        int index = Search(p_key, found);
        if (m_unique && found) {
            return -1;
        }
        reinterpret_cast<DaviArray<CDaviRCPtr<CDaviIniRawTextEntry> >*>(this)->Insert(
            reinterpret_cast<CDaviRCPtr<CDaviIniRawTextEntry>*>(m_items) + index, 1, p_item);
        return index;
    }

    int m_descending;  // 0x0c
    Compare m_compare; // 0x10
    bool m_unique;     // 0x14
};
typedef DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString> CUnkSearch;

// A piece of the text of a script.
struct CUnkCompilerToken {
    int m_kind;        // 0x00: see Daemon::CCompiler::Unk0x00553740
    DaviString m_text; // 0x04
    int m_line;        // 0x08
};

// A token that the compiler keeps: 0x005535d0 copies a CUnkCompilerToken into each. It has the name of the type in
// pair_searches.cpp because the destructor that is called for it (0x0043cab0) is known by that name. The linker kept one
// copy for both (LIKELY): that type is 8 bytes long, and the rows here are 12 bytes apart.
struct CUnkNumberedName {
    ~CUnkNumberedName();

    int m_number;      // 0x00: the kind of the token
    DaviString m_name; // 0x04: its text
    int m_line;        // 0x08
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

struct CUnkScriptFunction {
    int m_unk0x00[3];
    int m_address; // 0x0c
};

// The functions that take one letter of a script or a word off it. LIKELY members of the compiler, that do not use it:
// it passes itself (0x00553740).
class CUnkScriptWords {
public:
    bool Unk0x00553c30(char p_char); // tiny_methods3.cpp: whether it is a digit
    bool Unk0x00553c50(char p_char); // tiny_methods3.cpp: whether it is a letter
    bool Unk0x00553c80(char p_char); // tiny_methods3.cpp: whether it is white space
    bool Unk0x00553cb0(const char*& p_text, const DaviString& p_word); // leaf_methods_three.cpp: takes a word off
};

namespace Daemon
{
    class CArgument;

    // A node of the tree that the compiler makes of a script. That the nodes are of this class is STRONGLY SUPPORTED:
    // 0x00553d10 makes the first one of 0x1c bytes with 0x00556f60, which is next to the destructor of CExpression
    // (0x00556f90 in its table, 0x00618948). The table that 0x00556f60 stores cannot be read: it lies in the scrambled
    // pages (docs/research/discoveries.md).
    class CExpression : public CDaviRC {
    public:
        // LIKELY the original has a getter like this: with it the arguments of 0x00555740 are loaded in its order.
        CExpression* Argument(int p_index) const { return m_arguments[p_index]; }

        int m_kind;                // 0x08
        CExpression** m_arguments; // 0x0c
        int m_argumentCount;       // 0x10
        int m_argumentCapacity;    // 0x14
        CUnkCompilerToken* m_name; // 0x18
    };

    // A name that a script declares, and the node that does it.
    // VTABLE: KNIGHTRIDER 0x00618928
    class CSymbol : public CDaviRC {
    public:
        CSymbol(const DaviString& p_name, CExpression* p_node) : m_unk0x08(p_name), m_unk0x0c(p_node) {}
        virtual ~CSymbol();

        DaviString m_unk0x08;             // 0x08: the name
        CDaviRCPtr<CExpression> m_unk0x0c; // 0x0c
    };

    struct CUnkArgRow : public DaviArray<IniUse*> {
        void Add(const CDaviRCPtr<CArgument>& p_argument)
        {
            if (m_count + 1 > m_capacity) {
                reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(this)->Reserve(
                    reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
            }
            new (m_items + m_count)
                CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_argument));
            m_count++;
        }
    };

    // VTABLE: KNIGHTRIDER 0x00618920
    class CFunctionCall : public CDaviRC {
    public:
        CFunctionCall() {}
        virtual ~CFunctionCall();

        int m_address;    // 0x08
        CUnkArgRow m_row; // 0x0c
    };

    struct CUnkCallRow : public DaviArray<IniUse*> {
        // Here the original has the growing in place (0x005559b0).
        void Add(const CDaviRCPtr<CFunctionCall>& p_call)
        {
            int extra = 1;
            if (m_count + 1 > m_capacity) {
                int capacity = m_count + (m_count > extra ? m_count : extra);
                if (capacity > 0x1fffffff) {
                    capacity = 0x1fffffff;
                }
                reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(this)->Reserve(capacity);
            }
            new (m_items + m_count) CDaviRCPtr<CFunctionCall>(p_call);
            m_count++;
        }
    };

    // The functions that a monitor calls.
    // VTABLE: KNIGHTRIDER 0x00618918
    class CExecute : public CDaviRC {
    public:
        CExecute() {}
        virtual ~CExecute();

        CUnkCallRow m_calls; // 0x08
    };

    // A monitor: when the condition holds, the calls are made (LIKELY, from the words "condition" and "execute" that
    // 0x00553740 reads and the two members that 0x00555450 fills). That it is this class is STRONGLY SUPPORTED:
    // 0x00555260 makes it of 0x1c bytes with 0x00557070, which is next to 0x005570b0 in the table of CMonitor
    // (0x00618958). The table that 0x00557070 stores cannot be read: it lies in the scrambled pages.
    class CMonitor : public CDaviRC {
    public:
        DaviString m_name;                   // 0x08
        int m_unk0x0c;                       // 0x0c
        CDaviRCPtr<CFunctionCall> m_condition; // 0x10
        CDaviRCPtr<CExecute> m_execute;      // 0x14
        int m_unk0x18;                       // 0x18
    };

    // Two texts: the name of an object and the name of a part of it (SPECULATIVE, 0x00555af0).
    struct CUnkNamePair {
        CUnkNamePair(const DaviString& p_first, const DaviString& p_second) : m_first(p_first), m_second(p_second) {}

        DaviString m_first;  // 0x00
        DaviString m_second; // 0x04
    };

    // An argument of a function. Other files make the other kinds, and have the class with that type at 0x10: 1 true or
    // false (static_pointers_552ea0.cpp), 2 a whole number (played_back_vehicle_step.cpp), 3 a number
    // (mission_compiler.cpp, mission_difficulty.cpp) and 5 a place (scripted_chopper.cpp).
    class CArgument : public CDaviRC {
    public:
        CArgument(const DaviString& p_text) : m_unk0x08(4) { m_unk0x0c = p_text; }
        CArgument(CFunctionCall* p_call) : m_unk0x08(6) { m_call = p_call; }
        CArgument(CUnkNamePair* p_names) : m_unk0x08(7) { m_names = p_names; }
        CArgument(CMonitor* p_monitor) : m_unk0x08(8) { m_monitor = p_monitor; }

        virtual ~CArgument();

        void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
        void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

        int m_unk0x08;        // 0x08: the kind
        DaviString m_unk0x0c; // 0x0c
        union {
            CFunctionCall* m_call; // 0x10, kind 6
            CUnkNamePair* m_names; // kind 7
            CMonitor* m_monitor;   // kind 8
        };
    };
}

// The tables of symbols that hold at a place in a script, the innermost last.
struct CUnkScriptScopes {
    void Add(CUnkSearch* const& p_symbols)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CUnkSearch*(p_symbols);
        m_count++;
    }
    void RemoveLast() { reinterpret_cast<DaviArray<CDaviIniFile*>*>(this)->Remove(m_count - 1, 1); }

    CUnkSearch** m_items; // 0x00
    int m_count;          // 0x04
    int m_capacity;       // 0x08
};

namespace Daemon
{
    // VTABLE: KNIGHTRIDER 0x00618908
    class CCompiler : public CDaviRC {
    public:
        virtual ~CCompiler();

        CUnkCompilerToken* Unk0x00553740(const char*& p_text);
        bool Unk0x00555450(CUnkSearch* p_monitors, CUnkScriptScopes* p_scopes, CExpression* p_node);
        bool Unk0x00555740(CUnkScriptScopes* p_scopes, CExpression* p_node, int p_kind);
        bool Unk0x00555900(CUnkScriptScopes* p_scopes, CExpression* p_node, CFunctionCall* p_call);
        bool Unk0x005559b0(CUnkScriptScopes* p_scopes, CExpression* p_node, CExecute* p_block);
        bool Unk0x00555af0(CUnkScriptScopes* p_scopes, CExpression* p_argument, CFunctionCall* p_call);
        CExpression* Unk0x00555f70(const CUnkScriptScopes& p_scopes, const DaviString& p_key);

        DaviArray<CUnkNumberedName> m_names; // 0x08: the tokens of the script (0x005535d0)
        CUnkCompilerToken* m_token;          // 0x14
        DaviString m_unk0x18;
        int m_line;                          // 0x1c
        int m_error;                         // 0x20
        DaviString m_message;                // 0x24
        CDaviRCPtr<CDaviRC> m_session;       // 0x28
        DaviArray<CDaviRCPtr<CFixedProperty> > m_functions; // 0x2c: a CUnkSearch of CUnkScriptFunction
        char m_unk0x38[0x44 - 0x38];
        CUnkHeldRow m_monitors; // 0x44: a CUnkSearch of CMonitor, filled by 0x00555260
        char m_unk0x50[0x5c - 0x50];
        CUnkHeldRow m_unk0x5c; // 0x5c
        // LIKELY up to 0x78: the constructor of the derived class (0x00436d90) clears its own members from there.
        char m_unk0x68[0x78 - 0x68];
    };
}

#endif
