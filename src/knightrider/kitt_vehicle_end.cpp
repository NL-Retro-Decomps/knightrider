// The destructor of CKittVehicle. The class names CKittVehicle and CPlayerVehicle are the game's (from its RTTI);
// the other names are ours. CDaviRC is declared here without bodies, so that DeleteThis stays a call.

#include "davi_array.h"

class CDaviRC {
public:
    void DeleteThis();

    virtual ~CDaviRC();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    int m_refs; // 0x04
};

// Counted like CDaviRC, with the count marked before the object goes.
class CUnkKittMarked {
public:
    virtual ~CUnkKittMarked();

    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkKittMarkedPointer {
    ~CUnkKittMarkedPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkKittMarked* m_object;
};

struct CUnkKittCalledPointer {
    ~CUnkKittCalledPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviRC* m_object;
};

// Counted in the engine's own way: it goes when the last pointer goes.
class CUnkKittEngineObject {
public:
    virtual ~CUnkKittEngineObject();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkKittEnginePointer {
    ~CUnkKittEnginePointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkKittEngineObject* m_object;
};

struct CUnkNumberedName {
    char m_unk0x00[8];
};

void Unk0x0043ca80(CUnkNumberedName* p_first, CUnkNumberedName* p_last); // tiny_calls.cpp

struct CUnkNumberedNameList {
    ~CUnkNumberedNameList()
    {
        Unk0x0043ca80(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkNumberedName* m_items; // 0x00
    int m_count;               // 0x04
    int m_capacity;            // 0x08
};

struct IniEntry;
// The list of ini entries is emptied through its own function, so it is declared as a whole.
template <>
class DaviArray<IniEntry*> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    IniEntry** m_items; // 0x00
    int m_count;        // 0x04
    int m_capacity;     // 0x08
};

class CUnkStoppingSound {
public:
    void Unk0x004d2fc0(); // leaf_methods_three.cpp
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // leaf_methods_five.cpp

// Only as far as the destructor reaches; see short_destructors.cpp.
class CPlayerVehicle {
public:
    virtual ~CPlayerVehicle();

    char m_unk0x04[0x410 - 4];
};

// VTABLE: KNIGHTRIDER 0x0060f680
class CKittVehicle : public CPlayerVehicle {
public:
    virtual ~CKittVehicle();

    CUnkNumberedNameList m_names; // 0x410
    char m_unk0x41c[0x490 - 0x41c];
    CUnkKittEnginePointer m_engineObject; // 0x490
    CUnkKittCalledPointer m_called;       // 0x494
    CUnkKittMarkedPointer m_marked;       // 0x498
    char m_unk0x49c[0x514 - 0x49c];
    DaviArray<int> m_lists[4];       // 0x514
    char m_unk0x544[0x548 - 0x544];
    DaviArray<IniEntry*> m_entries;  // 0x548
    CUnkKittMarkedPointer m_first;   // 0x554
    CUnkKittMarkedPointer m_second;  // 0x558
    CUnkKittMarkedPointer m_third;   // 0x55c
    char m_unk0x560[0x594 - 0x560];
};

// FUNCTION: KNIGHTRIDER 0x0042d540
CKittVehicle::~CKittVehicle()
{
    reinterpret_cast<CUnkStoppingSound*>(g_unk0x0065b5f4)->Unk0x004d2fc0();
}

// SYNTHETIC: KNIGHTRIDER 0x0042d520
// CKittVehicle::`scalar deleting destructor'
