// The step of another object that works on a state of the game, like that of state_owner_update.cpp. All names
// are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviGameState : public CDaviRC {
public:
    char m_unk0x08[0x14 - 0x08];
    bool m_done;      // 0x14
    char m_unk0x15[0x1c - 0x15];
    int m_errorCount; // 0x1c

    void Drop()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
};

// Declared whole, so that the copy stays a call.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviGameState* operator->() const { return m_object; }
    CDaviGameState* Get() const { return m_object; }

    CDaviGameState* m_object; // 0x00
};

class CUnkStateTarget {
public:
    void Unk0x0041de70(void* p_state); // leaf_getters_50f.cpp
};

class CUnkErrorList {
public:
    DaviString Unk0x004bea60() const; // leaf_methods_four.cpp
};

class CLeaf0x00414f10 {
public:
    void Unk0x00414f10(void* p_message, int p_state); // leaf_getters_50f.cpp
};

class CUnk0x00414ed0 {
public:
    void Unk0x00414ed0(int p_state); // small_methods2.cpp
};

class CUnkStatePause {
public:
    void Unk0x00414ae0(void* p_state);
};

struct CUnkStateMode {
    int m_mode; // 0x00
};

struct CUnkStateRules {
    char m_unk0x00[0x3ac];
    CUnkStateMode* m_mode; // 0x3ac
};

struct CUnkWatchedState {
    char m_unk0x00[0x08];
    CUnkStateRules* m_rules; // 0x08
};

// The same counted pointer, but with the release that writes the count before the delete.
struct CUnkHeldState {
    CUnkHeldState(CDaviGameState* p_state) : m_state(p_state)
    {
        if (m_state) {
            m_state->AddRef();
        }
    }
    ~CUnkHeldState()
    {
        if (m_state) {
            m_state->Drop();
        }
    }

    CDaviGameState* m_state;
};

class CUnkStateKeeper {
public:
    void Unk0x00414da0(CUnkWatchedState* p_state);
    CDaviRCPtr<CDaviGameState> Watcher() const { return m_watcher; }
    int ErrorCount() const
    {
        CDaviGameState* watcher = m_watcher.Get();
        if (watcher) {
            watcher->AddRef();
        }
        bool failed = watcher->m_errorCount > 0;
        if (watcher) {
            watcher->Release();
        }
        return failed;
    }

    char m_unk0x00[0x0c];
    CDaviRCPtr<CDaviGameState> m_watcher; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00414da0
void CUnkStateKeeper::Unk0x00414da0(CUnkWatchedState* p_state)
{
    reinterpret_cast<CUnkStateTarget*>(Watcher().Get())->Unk0x0041de70(p_state);
    if (Watcher()->m_done) {
        if (static_cast<char>(ErrorCount())) {
            CUnkHeldState watcher(m_watcher.Get());
            reinterpret_cast<CLeaf0x00414f10*>(this)->Unk0x00414f10(
                &reinterpret_cast<CUnkErrorList*>(watcher.m_state)->Unk0x004bea60(), reinterpret_cast<int>(p_state));
            return;
        }
        switch (p_state->m_rules->m_mode->m_mode) {
        case 1:
            reinterpret_cast<CUnk0x00414ed0*>(this)->Unk0x00414ed0(reinterpret_cast<int>(p_state));
            break;
        case 0:
        case 2:
            reinterpret_cast<CUnkStatePause*>(this)->Unk0x00414ae0(p_state);
            break;
        }
    }
}

// Not written yet; here so that the call above has its name.
#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00414ae0
void CUnkStatePause::Unk0x00414ae0(void* p_state)
{
}
