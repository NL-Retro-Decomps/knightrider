#include "davi_array.h"
#include "form_texts.h"

// The list of players of a form: what it says about the player that is chosen. The names are ours.

extern CUnk0x0051e0a0 g_unk0x0065aa20;

struct IniEntry;
struct IniSection;

// The numbers of the list. The original grows it through the same code as the arrays of the ini file, which the
// linker shares between types of the same size.
class CUnkIdArray {
public:
    CUnkIdArray() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkIdArray()
    {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    void Add(const int& p_item)
    {
        MakeRoom(1);
        new (m_items + m_count) int(p_item);
        m_count++;
    }

    void MakeRoom(int p_count)
    {
        if (m_count + p_count > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + p_count)
            );
        }
    }

    int* m_items;
    int m_count;
    int m_capacity;
};

class CFixedProperty : public CDaviRC {
public:
    char m_unk0x08[0x18 - 0x08];
    CFixedPropIntList* m_list; // 0x18
};

class CUnkPropertyRef1 : public CDaviRCPtr<CFixedProperty> {};
class CUnk0x0043fc60 {
public:
    CUnkPropertyRef1 Unk0x0043fc60(int p_index);
};

// What the lookup above indexes.
class CUnkPropertyTree {
public:
    char m_unk0x00[0x0c];
    CDaviRCPtr<CFixedProperty>* m_items; // 0x0c
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0043fc60
CUnkPropertyRef1 CUnk0x0043fc60::Unk0x0043fc60(int p_index)
{
    return static_cast<const CUnkPropertyRef1&>(reinterpret_cast<CUnkPropertyTree*>(this)->m_items[p_index]);
}
#pragma auto_inline(on)

class CUnkListBar {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual bool Unk0x14(int p_value);
    virtual void Unk0x18(int p_value);
    virtual void Unk0x1c(int p_value);

    void Set(int p_value)
    {
        if (p_value != m_value) {
            if (m_unk0x10 && !m_owner->m_view->m_unk0x8c) {
                Unk0x1c(p_value);
            }
            else if (Unk0x14(p_value)) {
                m_before = m_last;
                m_last = p_value;
            }
            Unk0x18(p_value);
            m_value = p_value;
        }
    }

    class CView {
    public:
        char m_unk0x00[0x8c];
        bool m_unk0x8c; // 0x8c
    };

    class COwner {
    public:
        char m_unk0x00[0x34];
        CView* m_view; // 0x34
    };

    int m_unk0x04;
    COwner* m_owner; // 0x08
    int m_unk0x0c;
    bool m_unk0x10;  // 0x10
    char m_unk0x14[0x2c - 0x14];
    int m_before;    // 0x2c
    int m_last;      // 0x30
    int m_value;     // 0x34
};

// The control that lists the players.
class CUnkListView {
public:
    char m_unk0x00[0x408];
    CUnkListBar m_bar; // 0x408
    char m_unk0x440[0x4ac - 0x440];
    int m_count;       // 0x4ac
};

class CUnkPlayerListForm : public CUnkPlayerForm {
public:

    char m_unk0x2c8[0x324 - 0x2c8];
    CDaviGameObject* m_choice; // 0x324
    char m_unk0x328[0x338 - 0x328];
    CDaviGameObject* m_view;   // 0x338
};

static inline bool IsList(const CDaviGameObject* p_object)
{
    for (const CUnk0x0051e0a0* type = p_object->GetType(); type; type = type->m_parent) {
        if (type == &g_unk0x0065aa20) {
            return true;
        }
    }
    return false;
}

static inline CUnkListView* CastList(CDaviGameObject* p_object)
{
    return reinterpret_cast<CUnkListView*>(p_object ? (IsList(p_object) ? p_object : 0) : 0);
}

// Does not match yet: the original keeps its locals in other stack slots and calls the destructor of the
// property reference.
// FUNCTION: KNIGHTRIDER 0x00548f10
void CUnkPlayerForm::Unk0x00548f10()
{
    CUnkPlayerListForm* form = static_cast<CUnkPlayerListForm*>(this);
    DaviString names;
    DaviString title;
    DaviString mission;
    DaviString unused;
    int selected = 0;

    CUnk0x0043fc60* tree = reinterpret_cast<CUnk0x0043fc60*>(reinterpret_cast<void**>(m_unk0x2c4)[0x3c / 4]);
    CFixedProperty* property = tree->Unk0x0043fc60(0).Get();
    int count = property->m_list->Unk0x00556ea0();
    CUnkIdArray ids;
    for (int i = 0; i < count; i++) {
        property->m_list->Unk0x0043f280(i);
        ids.Add(property->m_list->Unk0x0043f280(i));
    }

    CUnkPlayerSlot* slot = m_unk0x2c4->Current();
    if (slot->m_unk0x0c) {
        CUnk0x00530cd0* name = m_unk0x2c4->Mission(1)->Name();
        mission = TextTable()->Unk0x004de250(name->Unk0x00530cd0());
        int number = CastMissionControl(form->m_choice)->m_index;
        title = DaviString::Format("-%s%d-", TextTable()->Unk0x004de250(0xde).Text(), number);
        names = DaviString::Format(
            "%s: %s~~%s: %d",
            TextTable()->Unk0x004de250(0x73).Text(),
            mission.Text(),
            TextTable()->Unk0x004de250(0xdf).Text(),
            0
        );
    }
    else {
        int id = m_unk0x2c4->Current()->Unk0x00530a30();
        CUnk0x00530cd0* name = m_unk0x2c4->Mission(id)->Name();
        mission = TextTable()->Unk0x004de250(name->Unk0x00530cd0());
        int number = slot->m_unk0x14;
        title = DaviString::Format("%s", slot->m_name.Text());
        names = DaviString::Format(
            "%s: %s~~%s: %d",
            TextTable()->Unk0x004de250(0x73).Text(),
            mission.Text(),
            TextTable()->Unk0x004de250(0xdf).Text(),
            number
        );
        for (int j = 0; j < ids.m_count; j++) {
            if (ids.m_items[j] == id) {
                selected = j;
                break;
            }
        }
    }

    Unk0x0053ebe0(reinterpret_cast<CUnk0x00549470*>(this)->Unk0x00549470(), title);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x00549430*>(this)->Unk0x00549430(), title);
    Unk0x0053ebe0(reinterpret_cast<CUnk0x005494b0*>(this)->Unk0x005494b0(), names);

    CUnkListView* view = CastList(form->m_view);
    if (selected >= 0 && selected < view->m_count) {
        view->m_bar.Set(selected);
    }
}
