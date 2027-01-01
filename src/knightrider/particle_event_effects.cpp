// Reading the events of a particle system and making the effect that each sets off. CEffectParticleSystemEvent,
// CEffectParticleSystemSettings and CDaviObjectPtr are the game's names (from its RTTI and its templates); the others are
// ours.

// The original calls both here.
#define DAVI_RC_CALLS_DELETE_THIS
#define DAVI_RC_CALLS_RELEASE

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "ini_file.h"

class CDaviGameState;
class CDaviGameObject;
class CFixedProperty;
class CUnkMarked;

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object; // 0x00
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // ini_file_system.cpp

    CFixedProperty* m_object; // 0x00
};

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp
};

struct CUnkUseCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkUsedThing {
public:
    virtual void Unk0x00(int p_flags);

    CUnkUseCount* m_uses; // 0x04
};

class CUnkThingProp : public CDaviRC {
public:
    CUnkUsedThing* m_object; // 0x08
};

template <class T>
class CDaviObjectPtr;

// What the look-up of the referred object gives; its end is in menu_window_focus.cpp.
template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr();

    CUnkThingProp* m_prop; // 0x00
};

class CDaviObjectRefProp;

// The same function ends both kinds of pointer.
template <>
class CDaviRCPtr<CDaviObjectRefProp> {
public:
    ~CDaviRCPtr()
    {
        reinterpret_cast<CDaviObjectPtr<CDaviGameObject>*>(this)->CDaviObjectPtr<CDaviGameObject>::~CDaviObjectPtr();
    }

    CDaviObjectRefProp* m_object; // 0x00
};

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

class CUnkEffectObject;

// The reference of an effect, held while it is handed over.
struct CUnkFoundProp {
    CUnkFoundProp(const CDaviRCPtr<CDaviObjectRefProp>& p_other)
        : m_state(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_other))
    {
    }
    ~CUnkFoundProp()
    {
        reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(this)->CDaviRCPtr<CFixedProperty>::~CDaviRCPtr();
    }

    CDaviRCPtr<CDaviGameState> m_state; // 0x00
};

// A pointer to an effect that empties when the effect goes.
class CUnkEffectPtr {
public:
    CUnkEffectPtr() : m_prop(0) {}
    ~CUnkEffectPtr()
    {
        CUnkThingProp* prop = m_prop;
        if (prop && prop->m_object && prop->m_object->m_uses && prop->m_object->m_uses->m_count - 1 == 1) {
            prop->m_object->Unk0x00(prop->m_object->m_uses->m_count - 1);
        }
        if (m_prop) {
            m_prop->Release();
        }
    }

    bool IsEmpty() const { return !m_prop || !m_prop->m_object; }
    void Take(void* p_prop)
    {
        reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(static_cast<CUnkMarked*>(p_prop));
    }
    void Drop()
    {
        if (m_prop) {
            m_prop->Release();
        }
        m_prop = 0;
    }
    void operator=(const CUnkEffectPtr& p_other)
    {
        if (&p_other != this) {
            if (p_other.IsEmpty()) {
                Take(0);
            }
            else {
                Take(p_other.m_prop);
            }
        }
    }
    // The same, but here the original has the dropping in place.
    void Set(const CUnkEffectPtr& p_other)
    {
        if (&p_other != this) {
            if (p_other.IsEmpty()) {
                Drop();
            }
            else {
                Take(p_other.m_prop);
            }
        }
    }
    void operator=(CUnkEffectObject* p_object)
    {
        if (!p_object) {
            Drop();
        }
        else {
            CUnkFoundProp found(reinterpret_cast<CDaviObjectWithRefProp*>(p_object)->Unk0x004da710());
            Take(found.m_state.m_object);
        }
    }

    CUnkThingProp* m_prop; // 0x00
};

class CUnkEventEffect {
public:
    CUnkEffectObject* Unk0x004f60c0(void* p_level); // effect_and_wheel_makers.cpp
};

// Counted in the same way, but let go through DeleteThis.
class CUnkEventFile {
public:
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            reinterpret_cast<CDaviRC*>(this)->DeleteThis();
        }
    }

    int m_unk0x00;
    int m_refs; // 0x04
};

class CEffectParticleSystemEvent : public CDaviRC {
public:
    CUnkEffectObject* Make(int p_level)
    {
        return reinterpret_cast<CUnkEventEffect*>(this)->Unk0x004f60c0(reinterpret_cast<void*>(p_level));
    }

    char m_unk0x08[0x18 - 0x08];
    CDaviRCPtr<CUnkEventFile> m_file; // 0x18
    CUnkEffectPtr m_effect;           // 0x1c
};

class CEffectParticleSystemSettings {
public:
    void Unk0x004f6f50(IniSection* p_section, void* p_level); // particle_event_list.cpp
};

class CUnkParticleReader {
public:
    void Unk0x004f7090(void* p_unk, CDaviIniFile* p_file, int p_last);

    char m_unk0x00[0x64];
    DaviArray<CDaviRCPtr<CEffectParticleSystemEvent> > m_events; // 0x64
};

// Reads the events until more than ten numbers are missing. Events with the same file share their effect. The last
// argument is the level, which 0x004f60c0 makes the effect in.
// FUNCTION: KNIGHTRIDER 0x004f7090
void CUnkParticleReader::Unk0x004f7090(void* p_unk, CDaviIniFile* p_file, int p_last)
{
    int missing = 0;
    for (int i = 0; i < 100; i++) {
        DaviString name = DaviString::Format("Event%d", i);
        IniSection* section = p_file->FindSection(name.Text());
        if (section) {
            reinterpret_cast<CEffectParticleSystemSettings*>(this)->Unk0x004f6f50(
                section, reinterpret_cast<void*>(p_last));
        }
        else if (++missing > 10) {
            break;
        }
    }
    for (int j = 0; j < m_events.Count(); j++) {
        CDaviRCPtr<CUnkEventFile> file = m_events[j]->m_file;
        CUnkEffectPtr effect;
        for (int k = 0; k < j; k++) {
            if (m_events[k]->m_file.Get() == file.Get()) {
                effect = m_events[k]->m_effect;
                break;
            }
        }
        if (effect.IsEmpty()) {
            effect = m_events[j]->Make(p_last);
        }
        m_events[j]->m_effect.Set(effect);
    }
}
