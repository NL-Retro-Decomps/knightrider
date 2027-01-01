// Finds the parts of a vehicle that are animated, and keeps how each of them is played. The names are ours.

#include <string.h>

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// The type records of the engine: each one points at the record of its base class.
class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

// A node of the engine's tree, with what only a group has.
class CUnkPartNode {
public:
    virtual ~CUnkPartNode();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04
    virtual void v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34(), v38(), v3c();
    virtual void v40(), v44(), v48(), v4c();
    virtual CUnkPartNode* Unk0x50(const char* p_name); // LIKELY finds the node with this name, as 0x00517a60 uses it

    bool IsKindOf(const void* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0xe4 - 0x08];
    CUnkPartNode** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

inline CUnkPartNode* CastTo(const void* p_rtti, CUnkPartNode* p_object)
{
    return p_object ? (p_object->IsKindOf(p_rtti) ? p_object : 0) : 0;
}

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node
DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default); // scene_node_texts.cpp

// The words of the settings that hang on the nodes.
// GLOBAL: KNIGHTRIDER 0x00640b54
const char* g_unk0x00640b54 = "General";
// GLOBAL: KNIGHTRIDER 0x00640b58
const char* g_unk0x00640b58 = "Type";
// GLOBAL: KNIGHTRIDER 0x00640b5c
const char* g_unk0x00640b5c = "No Type";
// GLOBAL: KNIGHTRIDER 0x00640b60
const char* g_unk0x00640b60 = "AnimVehiclePart";
// GLOBAL: KNIGHTRIDER 0x00640b64
const char* g_unk0x00640b64 = "Speed";
// GLOBAL: KNIGHTRIDER 0x00640b68
const char* g_unk0x00640b68 = "AnimType";
// GLOBAL: KNIGHTRIDER 0x00640b6c
const char* g_unk0x00640b6c = "Duration";
// GLOBAL: KNIGHTRIDER 0x00640b70
const char* g_unk0x00640b70 = "ForceWholeFrames";
// GLOBAL: KNIGHTRIDER 0x00640b74
const char* g_unk0x00640b74 = "Group";
// GLOBAL: KNIGHTRIDER 0x00640b78
const char* g_unk0x00640b78 = "Start";
// GLOBAL: KNIGHTRIDER 0x00640b7c
const char* g_unk0x00640b7c = "Default";
// GLOBAL: KNIGHTRIDER 0x00640b80
const char* g_unk0x00640b80 = "Normal";
// GLOBAL: KNIGHTRIDER 0x00640b84
const char* g_unk0x00640b84 = "Backwards";
// GLOBAL: KNIGHTRIDER 0x00640b88
const char* g_unk0x00640b88 = "Looped";

struct CUnkWalked {
    int m_unk0x00;
    CUnkWalked* m_next; // 0x04
};

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

inline CUnkPartNode* AsGroup(CUnkPartNode* p_object)
{
    return p_object ? (reinterpret_cast<CUnkWalker*>(p_object)->Unk0x0043abd0(
                           reinterpret_cast<const CUnkWalked*>(&g_unk0x0065cdb0))
                              ? p_object
                              : 0)
                    : 0;
}

// How a part is played: the CUnkTimedState of leaf_methods_three.cpp, which plays it. Its methods are under the names
// that other files have them.
struct CUnkEmitterState {
    CUnkEmitterState(); // tiny_methods3.cpp

    int m_unk0x00[7];
    bool m_unk0x1c;
};

// The counted side of a node. Unlike CDaviRC, it does not set its count to -1 when it is destroyed.
class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnk0x00517390 {
public:
    void Unk0x00517390(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_menus_two.cpp: sets the node
};

class CUnkPulse {
public:
    void Unk0x00517400(float p_period); // tiny_methods3.cpp: sets the start, in frames
};

class CLeaf0x005173e0 {
public:
    void Unk0x005173e0(float p_unk); // leaf_getters_50.cpp: sets the duration, in frames
};

class CUnk0x00517440 {
public:
    void Unk0x00517440(char p_unk); // trivial_methods.cpp: sets if only whole frames are shown
};

class CUnk0x004ca3f0 {
public:
    void Unk0x004ca3f0(int p_unk); // trivial_methods.cpp: sets the speed
};

class CUnk0x0048d0d0 {
public:
    void Unk0x0048d0d0(int p_unk); // trivial_methods.cpp: sets the mode
};

class CUnk0x00517430 {
public:
    void Unk0x00517430(int p_unk); // trivial_methods.cpp: sets the number of the group
};

class CLeaf0x00517450 {
public:
    void Unk0x00517450(); // leaf_getters_100d.cpp: goes to the begin, or to the end when it is played backwards
};

DaviString* Unk0x004c5c70(DaviString* p_from, DaviString* p_end, DaviString* p_to); // numbered_names.cpp

struct IniEntry;

// Growing the row is a call, only declared here.
template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity); // 0x0043bd00, ini_file.cpp
};

class CUnkPartStates {
public:
    void Add(CUnkEmitterState* p_state)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(capacity);
        }
        new (m_items + m_count) CUnkEmitterState*(p_state);
        m_count++;
    }

    CUnkEmitterState** m_items; // 0x00
    int m_count;                // 0x04
    int m_capacity;             // 0x08
};

class CUnkPartGroups {
public:
    void Add(const DaviString& p_name)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            DaviString* items = (DaviString*) operator new(capacity * sizeof(DaviString));
            Unk0x004c5c70(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) DaviString(p_name);
        m_count++;
    }

    DaviString* m_items; // 0x00
    int m_count;         // 0x04
    int m_capacity;      // 0x08
};

// Found by trying: with _strcmpi straight in the functions below, the compiler picks other registers.
inline int Compare(const DaviString& p_text, const char* p_word)
{
    return _strcmpi(p_text.Text(), p_word);
}

// The CAnimatableVehiclePartManager of part_manager_destructor.cpp, under the name by which leaf_methods_three.cpp
// calls it. The CUnkTimedList of that file, which plays the parts (0x00517720), is the same object too.
class CUnkPartSetup {
public:
    void Unk0x00517760(CDaviRCPtr<CUnkPlainCounted> p_part);
    bool Unk0x00517a60(const DaviString& p_name, float p_speed, float p_start, float p_duration,
                       const DaviString& p_type, const DaviString& p_group, bool p_wholeFrames);

    char m_unk0x00[8];
    CUnkPartNode* m_part;     // 0x08, counted
    CUnkPartStates m_states;  // 0x0c
    CUnkPartGroups m_groups;  // 0x18
};

// Adds a node if its settings say that it is an animated part, and looks through the groups below it if they do not. What
// is below an animated part is left out. A duration of -1 stands for the time from "Start" to "End". The type is compared
// without regard to case.
// FUNCTION: KNIGHTRIDER 0x00517760
void CUnkPartSetup::Unk0x00517760(CDaviRCPtr<CUnkPlainCounted> p_part)
{
    DaviString type;
    DaviString animation;
    DaviString group;
    CUnkPartNode* node = reinterpret_cast<CUnkPartNode*>(p_part.Get());
    type = Unk0x0048e3d0(node, g_unk0x00640b54, g_unk0x00640b58, g_unk0x00640b5c);
    if (Compare(type, g_unk0x00640b60) == 0) {
        float start = Unk0x0048e3d0(node, g_unk0x00640b60, g_unk0x00640b78, "0").ToFloat();
        float duration = Unk0x0048e3d0(node, g_unk0x00640b60, g_unk0x00640b6c, "-1").ToFloat();
        if (duration == -1.0f) {
            float end = Unk0x0048e3d0(node, g_unk0x00640b60, "End", "0").ToFloat();
            duration = end - start;
        }
        animation = Unk0x0048e3d0(node, g_unk0x00640b60, g_unk0x00640b68, g_unk0x00640b80);
        group = Unk0x0048e3d0(node, g_unk0x00640b60, g_unk0x00640b74, g_unk0x00640b7c);
        bool wholeFrames = Unk0x0048e3d0(node, g_unk0x00640b60, g_unk0x00640b70, "0").ToBool();
        float speed = Unk0x0048e3d0(node, g_unk0x00640b60, g_unk0x00640b64, "1.0").ToFloat();
        Unk0x00517a60(Unk0x0048dda0(node), speed, start, duration, animation, group, wholeFrames);
    }
    else {
        for (unsigned int i = 0; i < node->m_size; i++) {
            CUnkPartNode* child = CastTo(&g_unk0x0065cdb0, node->m_children[i]);
            if (child) {
                Unk0x00517760(CDaviRCPtr<CUnkPlainCounted>(reinterpret_cast<CUnkPlainCounted*>(child)));
            }
        }
    }
}

// Adds an animated part. Gives false when the model has no node with this name that is a group. The words for the type and
// the names of the groups are compared without regard to case. A type that is none of the three words gives mode 3: the
// part is there, but stands still (0x00517470).
// FUNCTION: KNIGHTRIDER 0x00517a60
bool CUnkPartSetup::Unk0x00517a60(const DaviString& p_name, float p_speed, float p_start, float p_duration,
                                  const DaviString& p_type, const DaviString& p_group, bool p_wholeFrames)
{
    CUnkPartNode* found = AsGroup(m_part->Unk0x50(p_name.Text()));
    CDaviRCPtr<CUnkPlainCounted> node(reinterpret_cast<CUnkPlainCounted*>(found));
    if (!node.Get()) {
        return false;
    }
    CUnkEmitterState* state = new CUnkEmitterState;
    reinterpret_cast<CUnk0x00517390*>(state)->Unk0x00517390(node);
    reinterpret_cast<CUnkPulse*>(state)->Unk0x00517400(p_start);
    reinterpret_cast<CLeaf0x005173e0*>(state)->Unk0x005173e0(p_duration);
    reinterpret_cast<CUnk0x00517440*>(state)->Unk0x00517440(p_wholeFrames);
    reinterpret_cast<CUnk0x004ca3f0*>(state)->Unk0x004ca3f0(reinterpret_cast<int&>(p_speed));
    if (Compare(p_type, g_unk0x00640b80) == 0) {
        reinterpret_cast<CUnk0x0048d0d0*>(state)->Unk0x0048d0d0(0);
    }
    else if (Compare(p_type, g_unk0x00640b84) == 0) {
        reinterpret_cast<CUnk0x0048d0d0*>(state)->Unk0x0048d0d0(1);
    }
    else if (Compare(p_type, g_unk0x00640b88) == 0) {
        reinterpret_cast<CUnk0x0048d0d0*>(state)->Unk0x0048d0d0(2);
    }
    else {
        reinterpret_cast<CUnk0x0048d0d0*>(state)->Unk0x0048d0d0(3);
    }
    int i;
    for (i = 0; i < m_groups.m_count; i++) {
        if (_strcmpi(m_groups.m_items[i].Text(), p_group.Text()) == 0) {
            reinterpret_cast<CUnk0x00517430*>(state)->Unk0x00517430(i);
            break;
        }
    }
    // A name that is not there yet gets the next number.
    if (i == m_groups.m_count) {
        reinterpret_cast<CUnk0x00517430*>(state)->Unk0x00517430(m_groups.m_count);
        m_groups.Add(p_group);
    }
    reinterpret_cast<CLeaf0x00517450*>(state)->Unk0x00517450();
    m_states.Add(state);
    return true;
}
