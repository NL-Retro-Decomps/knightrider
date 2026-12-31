// The destructor of the game state of the simulation. The class names CAppGameStateSimGame and CDaviGameState are
// the game's (from its RTTI); the other names are ours.

#include "davi_array.h"
#include "davi_string.h"

class CFixedProperty;
template <class T>
class CDaviRCPtr;
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    void* m_object;
};

// A counted object with the -1 on its release, put in place.
class CUnkSimHeld {
public:
    virtual ~CUnkSimHeld();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkSimPointer {
    ~CUnkSimPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkSimHeld* m_object;
};

void Unk0x0043ba00(DaviString* p_first, DaviString* p_last); // tiny_calls.cpp

struct CUnkSimNames {
    ~CUnkSimNames()
    {
        Unk0x0043ba00(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    DaviString* m_items; // 0x00
    int m_count;         // 0x04
    int m_capacity;      // 0x08
};

struct CUnkAttachedPtr {
    ~CUnkAttachedPtr();

    void* m_object;
};

class CUnkSimParts {
public:
    ~CUnkSimParts();

    char m_unk0x00[0xc0];
};

class CDaviGameState {
public:
    virtual ~CDaviGameState();

    char m_unk0x04[0x28 - 4];
};

// VTABLE: KNIGHTRIDER 0x0060e964
class CAppGameStateSimGame : public CDaviGameState {
public:
    virtual ~CAppGameStateSimGame();

    CDaviRCPtr<CFixedProperty> m_first;  // 0x28
    CDaviRCPtr<CFixedProperty> m_second; // 0x2c
    int m_unk0x30;
    CDaviRCPtr<CFixedProperty> m_third;  // 0x34
    CDaviRCPtr<CFixedProperty> m_fourth; // 0x38
    char m_unk0x3c[0x4c - 0x3c];
    CUnkSimParts m_parts;                 // 0x4c
    CDaviRCPtr<CFixedProperty> m_fifth;   // 0x10c
    CDaviRCPtr<CFixedProperty> m_sixth;   // 0x110
    int m_unk0x114;
    CDaviRCPtr<CFixedProperty> m_seventh; // 0x118
    CUnkSimPointer m_held;                // 0x11c
    int m_unk0x120;
    DaviArray<CUnkAttachedPtr> m_attached; // 0x124
    DaviArray<DaviString> m_labels;        // 0x130
    CUnkSimPointer m_other;                // 0x13c
    int m_unk0x140;
    DaviArray<CUnkAttachedPtr> m_more; // 0x144
    CUnkSimNames m_names;              // 0x150
};

// FUNCTION: KNIGHTRIDER 0x004178d0
CAppGameStateSimGame::~CAppGameStateSimGame()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004178b0
// CAppGameStateSimGame::`scalar deleting destructor'

// At this depth the end of an item in a template (davi_array.h) stays a call of the deleting destructor. The compiler
// makes the templates at the end of the file, so that is where the depth counts.
#pragma inline_depth(3)
