// The deleting destructor of the debug menu. CDebugMenuState, CDaviGameState and CDaviNiFontTextMgr are the game's
// names (from its RTTI); the others are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)
#pragma inline_depth(3)

struct CUnkMenuValue;
struct IniEntry;

// Emptying frees the row; the calls are only declared here.
template <>
class DaviArray<CUnkMenuValue> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    char m_row[0x0c];
};

template <>
class DaviArray<IniEntry*> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    char m_row[0x0c];
};

// A shared object that is released in place, with its count set to -1 first.
class CUnkMarkedHeld {
public:
    virtual ~CUnkMarkedHeld();

    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkMarkedHeldRef {
    ~CUnkMarkedHeldRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkMarkedHeld* m_object;
};

class CDaviNiFontTextMgr {
public:
    virtual ~CDaviNiFontTextMgr();

    char m_unk0x04[0x18 - 4];
};

// The classes between the panel and CDaviObjectVirtual are ours: they keep its destructor a call.
class CUnkPanelBase : public CDaviObjectVirtualNoCopy {};

class CUnkDebugPanel : public CUnkPanelBase {
public:
    int m_unk0x04;
    CDaviNiFontTextMgr m_manager; // 0x08
    char m_unk0x20[0x3c];
    DaviArray<CUnkMenuValue> m_values; // 0x5c
    char m_unk0x68[0x24];
    CDaviRCPtr<CDaviRC> m_shape; // 0x8c
    char m_unk0x90[0x0c];
    DaviArray<IniEntry*> m_lines; // 0x9c
};

class CDaviGameState : public CDaviRC {
public:
    virtual ~CDaviGameState();

    char m_unk0x08[0x28 - 8];
};

class CDebugMenuState : public CDaviGameState {
public:
    CDebugMenuState();

    CDaviRCPtr<CDaviRC> m_unk0x28; // 0x28
    CDaviRCPtr<CDaviRC> m_unk0x2c; // 0x2c
    int m_unk0x30;
    CDaviRCPtr<CDaviRC> m_unk0x34; // 0x34
    CDaviRCPtr<CDaviRC> m_unk0x38; // 0x38
    char m_unk0x3c[0x4c - 0x3c];
    CUnkDebugPanel m_panel; // 0x4c
    char m_unk0xf4[0x10c - 0xf4];
    CDaviRCPtr<CDaviRC> m_unk0x10c; // 0x10c
    CUnkMarkedHeldRef m_unk0x110;   // 0x110
    int m_unk0x114;
    CUnkMarkedHeldRef m_unk0x118; // 0x118
};

// SYNTHETIC: KNIGHTRIDER 0x00421730
// CDebugMenuState::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CDebugMenuState::CDebugMenuState()
{
}
