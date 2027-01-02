// The constructor and the destructor of CKittVehicle. The class names CKittVehicle and CPlayerVehicle are the game's (from its RTTI);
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
    CUnkKittMarkedPointer() : m_object(0) {}
    ~CUnkKittMarkedPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkKittMarked* m_object;
};

struct CUnkKittCalledPointer {
    CUnkKittCalledPointer() : m_object(0) {}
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
    CUnkKittEnginePointer() : m_object(0) {}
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
    CUnkNumberedNameList() : m_items(0), m_count(0), m_capacity(0) {}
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
    DaviArray() : m_items(0), m_count(0), m_capacity(0) {}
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

extern const float g_unk0x00613b5c; // -1.0

struct CUnkKittTimer {
    CUnkKittTimer() : m_time(g_unk0x00613b5c), m_scale(1.0f), m_on(true) {}

    float m_time;  // 0x00
    float m_scale; // 0x04
    bool m_on;     // 0x08
};

// Two marks with what belongs to them; it starts on a multiple of four.
struct CUnkKittMarks {
    CUnkKittMarks() : m_first(false), m_second(false) {}

    bool m_first;  // 0x00
    bool m_second; // 0x01
    int m_unk0x04[12];
};

class CPlayerVehicleType;
class CKittVehicleType;

// Only as far as it is used here; see sibling_shapes.cpp.
class CPlayerVehicle {
public:
    CPlayerVehicle(void* p_unk, CPlayerVehicleType* p_type); // 0x00509730
    virtual ~CPlayerVehicle();

    char m_unk0x04[0x3b0 - 4];
};

// VTABLE: KNIGHTRIDER 0x0060f680
class CKittVehicle : public CPlayerVehicle {
public:
    CKittVehicle(void* p_unk, CKittVehicleType* p_type);
    virtual ~CKittVehicle();

    bool m_unk0x3b0; // 0x3b0
    int m_unk0x3b4; // 0x3b4
    float m_unk0x3b8; // 0x3b8
    float m_unk0x3bc; // 0x3bc
    float m_unk0x3c0; // 0x3c0
    float m_unk0x3c4; // 0x3c4
    int m_unk0x3c8; // 0x3c8
    bool m_unk0x3cc; // 0x3cc
    bool m_unk0x3cd; // 0x3cd
    bool m_unk0x3ce; // 0x3ce
    bool m_unk0x3cf; // 0x3cf
    bool m_unk0x3d0; // 0x3d0
    bool m_unk0x3d1; // 0x3d1
    int m_unk0x3d4; // 0x3d4
    int m_unk0x3d8; // 0x3d8
    bool m_unk0x3dc; // 0x3dc
    bool m_unk0x3dd; // 0x3dd
    bool m_unk0x3de; // 0x3de
    int m_unk0x3e0; // 0x3e0
    int m_unk0x3e4; // 0x3e4
    int m_unk0x3e8; // 0x3e8
    int m_unk0x3ec; // 0x3ec
    int m_unk0x3f0; // 0x3f0
    bool m_unk0x3f4; // 0x3f4
    float m_unk0x3f8; // 0x3f8
    int m_unk0x3fc; // 0x3fc
    int m_unk0x400; // 0x400
    bool m_unk0x404; // 0x404
    int m_unk0x408; // 0x408
    bool m_unk0x40c; // 0x40c
    CUnkNumberedNameList m_names; // 0x410
    int m_unk0x41c; // 0x41c
    int m_unk0x420; // 0x420
    int m_unk0x424; // 0x424
    int m_unk0x428; // 0x428
    int m_unk0x42c; // 0x42c
    int m_unk0x430; // 0x430
    int m_unk0x434; // 0x434
    float m_unk0x438; // 0x438
    float m_unk0x43c; // 0x43c
    float m_unk0x440; // 0x440
    bool m_unk0x444; // 0x444
    float m_unk0x448; // 0x448
    int m_unk0x44c; // 0x44c
    CUnkKittTimer m_unk0x450; // 0x450
    CUnkKittMarks m_unk0x45c; // 0x45c
    CUnkKittEnginePointer m_engineObject; // 0x490
    CUnkKittCalledPointer m_called; // 0x494
    CUnkKittMarkedPointer m_marked; // 0x498
    bool m_unk0x49c; // 0x49c
    int m_unk0x4a0; // 0x4a0
    bool m_unk0x4a4; // 0x4a4
    bool m_unk0x4a5; // 0x4a5
    int m_unk0x4a8; // 0x4a8
    int m_unk0x4ac; // 0x4ac
    int m_unk0x4b0; // 0x4b0
    int m_unk0x4b4; // 0x4b4
    int m_unk0x4b8; // 0x4b8
    int m_unk0x4bc; // 0x4bc
    int m_unk0x4c0; // 0x4c0
    float m_unk0x4c4; // 0x4c4
    float m_unk0x4c8; // 0x4c8
    float m_unk0x4cc; // 0x4cc
    float m_unk0x4d0; // 0x4d0
    float m_unk0x4d4; // 0x4d4
    float m_unk0x4d8; // 0x4d8
    float m_unk0x4dc; // 0x4dc
    float m_unk0x4e0; // 0x4e0
    float m_unk0x4e4; // 0x4e4
    bool m_unk0x4e8; // 0x4e8
    int m_unk0x4ec; // 0x4ec
    bool m_unk0x4f0; // 0x4f0
    float m_unk0x4f4; // 0x4f4
    bool m_unk0x4f8; // 0x4f8
    int m_unk0x4fc[6]; // 0x4fc
    DaviArray<int> m_lists[4]; // 0x514
    int m_unk0x544; // 0x544
    DaviArray<IniEntry*> m_entries; // 0x548
    CUnkKittMarkedPointer m_first; // 0x554
    CUnkKittMarkedPointer m_second; // 0x558
    CUnkKittMarkedPointer m_third; // 0x55c
    int m_unk0x560; // 0x560
    int m_unk0x564; // 0x564
    int m_unk0x568; // 0x568
    int m_unk0x56c; // 0x56c
    bool m_unk0x570; // 0x570
    bool m_unk0x571; // 0x571
    int m_unk0x574; // 0x574
    int m_unk0x578; // 0x578
    int m_unk0x57c; // 0x57c
    int m_unk0x580; // 0x580
    int m_unk0x584; // 0x584
    int m_unk0x588; // 0x588
    int m_unk0x58c; // 0x58c
    int m_unk0x590; // 0x590
};

// FUNCTION: KNIGHTRIDER 0x0042d250
CKittVehicle::CKittVehicle(void* p_unk, CKittVehicleType* p_type)
    : CPlayerVehicle(p_unk, reinterpret_cast<CPlayerVehicleType*>(p_type)), m_unk0x3b0(true), m_unk0x3b4(0),
      m_unk0x3b8(0.8f), m_unk0x3bc(300.0f), m_unk0x3c0(240.0f), m_unk0x3c4(30.0f), m_unk0x3cc(false),
      m_unk0x3cd(false), m_unk0x3ce(false), m_unk0x3cf(false), m_unk0x3d0(false), m_unk0x3d1(false), m_unk0x3d8(-1),
      m_unk0x3dc(false), m_unk0x3dd(false), m_unk0x3de(false), m_unk0x3e0(0), m_unk0x3e4(0), m_unk0x3ec(-1),
      m_unk0x3f4(false), m_unk0x3f8(3.0f), m_unk0x3fc(0), m_unk0x400(0), m_unk0x404(true), m_unk0x40c(false),
      m_unk0x41c(-1), m_unk0x420(-1), m_unk0x424(-1), m_unk0x428(-1), m_unk0x42c(-1), m_unk0x430(-1), m_unk0x434(-1),
      m_unk0x438(-1.0f), m_unk0x43c(-1.0f), m_unk0x440(-1.0f), m_unk0x444(false), m_unk0x448(2.0f), m_unk0x44c(0),
      m_unk0x49c(false), m_unk0x4a0(0), m_unk0x4a4(false), m_unk0x4a5(false), m_unk0x4a8(0), m_unk0x4ac(0),
      m_unk0x4b0(0), m_unk0x4b4(0), m_unk0x4b8(0), m_unk0x4bc(0), m_unk0x4c0(0), m_unk0x4c4(0.4f), m_unk0x4c8(3.0f),
      m_unk0x4cc(1.0f), m_unk0x4d0(0.2f), m_unk0x4d4(20.0f), m_unk0x4d8(2.0f), m_unk0x4dc(0.5f), m_unk0x4e0(210.0f),
      m_unk0x4e4(350.0f), m_unk0x4e8(false), m_unk0x4ec(0), m_unk0x4f0(false), m_unk0x4f4(1.0f), m_unk0x4f8(false),
      m_unk0x544(0), m_unk0x560(0), m_unk0x564(0), m_unk0x568(0), m_unk0x56c(0), m_unk0x570(true), m_unk0x571(false),
      m_unk0x574(0), m_unk0x578(0), m_unk0x57c(0), m_unk0x580(0), m_unk0x584(0), m_unk0x588(-1), m_unk0x58c(-1),
      m_unk0x590(0)
{
    reinterpret_cast<CUnkStoppingSound*>(g_unk0x0065b5f4)->Unk0x004d2fc0();
}

// FUNCTION: KNIGHTRIDER 0x0042d540
CKittVehicle::~CKittVehicle()
{
    reinterpret_cast<CUnkStoppingSound*>(g_unk0x0065b5f4)->Unk0x004d2fc0();
}

// SYNTHETIC: KNIGHTRIDER 0x0042d520
// CKittVehicle::`scalar deleting destructor'
