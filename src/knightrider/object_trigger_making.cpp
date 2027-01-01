// Making a trigger and reading its settings. CDaviGameObjectTriggerType, CDaviGameObjectTrigger, CDaviGameObjectPhantomType,
// CDaviGameObject and CDaviGameState are the game's names (from its RTTI), and the setting names are its texts; the other names
// are ours.

#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

// Found by trying: with this depth the row calls the deleting destructor of its texts, as in the original.
#pragma inline_depth(3)

// What the first argument points to: see object_factory_methods.cpp.
class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CUnk0x0052be00 {
public:
    void Unk0x0052be00(const DaviString& p_value); // leaf_getters_50f.cpp: sets the text at 0xf8
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7a00(int p_unk); // effect_factory_methods.cpp
};

// A row of texts that has its growing in place.
class CUnkTriggerTargets {
public:
    __forceinline int NextCapacity() const
    {
        int capacity = m_count + (m_count > 1 ? m_count : 1);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }
    __forceinline void Reserve(int p_capacity)
    {
        DaviString* items = (DaviString*) operator new(p_capacity * sizeof(DaviString));
        DaviString* to = items;
        DaviString* end = m_items + m_count;
        for (DaviString* from = m_items; from != end; from++) {
            new (to) DaviString(*from);
            DestroyItem(from);
            to++;
        }
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }
    __forceinline void Add(const DaviString& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity());
        }
        new (m_items + m_count) DaviString(p_item);
        m_count++;
    }

    DaviString* m_items; // 0x00
    int m_count;         // 0x04
    int m_capacity;      // 0x08
};

class CDaviGameObjectTrigger : public CDaviGameObject {
public:
    char m_unk0x04[0xe8 - 0x04];
    CUnkTriggerTargets m_targets; // 0xe8: "TriggerTargets"
    char m_unk0xf4[0x108 - 0xf4];
    DaviString m_customValue; // 0x108: "CustomValue"
};

class CUnkPhantom;

class CDaviGameObjectPhantomType {
public:
    // maker_factory_methods.cpp
    CUnkPhantom* Unk0x004baf30(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

class CDaviGameObjectTriggerType {
public:
    CDaviGameObject* Unk0x0052b5c0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

// Found by trying: with a class derived from IniSection for this, 0x0052b5c0 loads two registers in another order.
static inline CDaviSettingInfo* Entry(IniSection* p_section, int p_index)
{
    return reinterpret_cast<CDaviSettingInfo*>(p_section->m_entries[p_index]);
}

// Makes the phantom of the trigger and gives it the values of all lines of "TriggerTargets", whatever their keys are. With a
// section "Trigger" it gets the "Identifier" of it. LIKELY that section is always there by then: 0x004dc210, which reads
// "CustomValue" from it, adds a section that is missing.
// FUNCTION: KNIGHTRIDER 0x0052b5c0
CDaviGameObject* CDaviGameObjectTriggerType::Unk0x0052b5c0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    CDaviGameObjectTrigger* trigger = dynamic_cast<CDaviGameObjectTrigger*>(reinterpret_cast<CDaviGameObject*>(
        reinterpret_cast<CDaviGameObjectPhantomType*>(this)->Unk0x004baf30(p_state, p_file, p_a, p_b)));
    if (trigger) {
        trigger->m_customValue = reinterpret_cast<CDaviSettingList*>(p_file)
                                     ->Unk0x004dc210("Trigger")
                                     ->Unk0x004dca10("CustomValue", "")
                                     ->Unk0x004dd850();
        IniSection* targets = p_file->FindSection("TriggerTargets");
        if (targets) {
            int count = targets->m_entries.Count();
            for (int i = 0; i < count; i++) {
                DaviString target = Entry(targets, i)->Unk0x004dd850();
                trigger->m_targets.Add(target);
            }
        }
        IniSection* settings = p_file->FindSection("Trigger");
        if (settings) {
            DaviString identifier =
                reinterpret_cast<CDaviSettingCategory*>(settings)->Unk0x004dca10("Identifier", "")->Unk0x004dd850();
            reinterpret_cast<CUnk0x0052be00*>(trigger)->Unk0x0052be00(identifier);
        }
        reinterpret_cast<CDaviGameObjectSPOSimWait*>(trigger)->Unk0x004b7a00(0);
    }
    return trigger;
}
