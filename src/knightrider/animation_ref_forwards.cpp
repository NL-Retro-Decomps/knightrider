// Passes a play or stop on from a menu animation property to what it animates, and a few other short forwards.
// The names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CUnkCounted {
public:
    virtual ~CUnkCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

template <class T>
class CUnkRef {
public:
    CUnkRef(const CUnkRef<T>& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkRef()
    {
        if (m_object) {
            if (--m_object->m_refs == 0) {
                m_object->m_refs = -1;
                delete m_object;
            }
        }
    }

    T* m_object;
};

class CUnkPlayedObject : public CDaviRC {};

class CUnkObjectPlayer {
public:
    void Unk0x004a90c0(CDaviRCPtr<CUnkPlayedObject> p_object); // sibling_shapes.cpp
};

class CUnkHolder {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void Stop();
    virtual void Reset();

    void Unk0x004a9160(bool p_play, CUnkRef<CUnkCounted> p_object);
    void Unk0x004a9060(bool p_play, CUnkRef<CUnkCounted> p_object);

    char m_unk0x04[0x11 - 0x04];
    bool m_playing; // 0x11
    char m_unk0x12[0x30 - 0x12];
    CUnkCounted* m_current; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004a9060
void CUnkHolder::Unk0x004a9060(bool p_play, CUnkRef<CUnkCounted> p_object)
{
    if (p_play) {
        if (p_object.m_object != m_current) {
            Reset();
            reinterpret_cast<CUnkObjectPlayer*>(this)->Unk0x004a90c0(
                CDaviRCPtr<CUnkPlayedObject>(reinterpret_cast<CUnkPlayedObject*>(p_object.m_object)));
            m_playing = p_play;
        }
    }
    else {
        m_playing = false;
        Stop();
    }
}

class CUnkTextTarget {
public:
    void Unk0x004a8ff0(bool p_play, DaviString p_text);
};

class CUnkRefProperty4a8c50 {
public:
    void Unk0x004a8c50();

    char m_unk0x00[0x10];
    CUnkHolder* m_target;          // 0x10
    CUnkRef<CUnkCounted> m_object; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004a8c50
void CUnkRefProperty4a8c50::Unk0x004a8c50()
{
    if (m_target) {
        m_target->Unk0x004a9060(true, m_object);
    }
}

class CUnkRefProperty4a8c80 {
public:
    void Unk0x004a8c80();

    char m_unk0x00[0x10];
    CUnkHolder* m_target;          // 0x10
    CUnkRef<CUnkCounted> m_object; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004a8c80
void CUnkRefProperty4a8c80::Unk0x004a8c80()
{
    if (m_target) {
        m_target->Unk0x004a9060(false, m_object);
    }
}

class CUnkRefProperty4a8d50 {
public:
    void Unk0x004a8d50();

    char m_unk0x00[0x10];
    CUnkHolder* m_target;          // 0x10
    CUnkRef<CUnkCounted> m_object; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004a8d50
void CUnkRefProperty4a8d50::Unk0x004a8d50()
{
    if (m_target) {
        m_target->Unk0x004a9160(true, m_object);
    }
}

class CUnkRefProperty4a8d80 {
public:
    void Unk0x004a8d80();

    char m_unk0x00[0x10];
    CUnkHolder* m_target;          // 0x10
    CUnkRef<CUnkCounted> m_object; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004a8d80
void CUnkRefProperty4a8d80::Unk0x004a8d80()
{
    if (m_target) {
        m_target->Unk0x004a9160(false, m_object);
    }
}

class CUnkTextProperty4a8b80 {
public:
    void Unk0x004a8b80();

    char m_unk0x00[0x10];
    CUnkTextTarget* m_target; // 0x10
    DaviString m_text;        // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004a8b80
void CUnkTextProperty4a8b80::Unk0x004a8b80()
{
    if (m_target) {
        m_target->Unk0x004a8ff0(true, m_text);
    }
}

class CUnkTextProperty4a8bb0 {
public:
    void Unk0x004a8bb0();

    char m_unk0x00[0x10];
    CUnkTextTarget* m_target; // 0x10
    DaviString m_text;        // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004a8bb0
void CUnkTextProperty4a8bb0::Unk0x004a8bb0()
{
    if (m_target) {
        m_target->Unk0x004a8ff0(false, m_text);
    }
}

struct CUnkTriple3;
struct CUnkGroundColour;
struct CUnkFollowState;

class CUnkRoadFollower {
public:
    void Unk0x004af010(const CUnkTriple3& p_center, const CUnkTriple3& p_offset, float p_radius, unsigned int p_most,
        void** p_found, unsigned int& p_count, const CUnkFollowState* p_state); // road_things_near.cpp
    void Unk0x004af150(const CUnkTriple3& p_center, const CUnkTriple3& p_offset, float p_radius, unsigned int p_most,
        void** p_found, unsigned int& p_count, const CUnkFollowState* p_state);
    int Unk0x004af260(const CUnkTriple3& p_place, CUnkGroundColour* p_colour, bool* p_flag, CUnkTriple3* p_ground,
        const CUnkFollowState* p_state); // road_ground_colour.cpp
};

class CUnkArgumentForwarder {
public:
    void Unk0x004b0c20(const CUnkTriple3& p_center, const CUnkTriple3& p_offset, float p_radius, unsigned int p_most,
        void** p_found, unsigned int& p_count, const CUnkFollowState* p_state);
    void Unk0x004b0c50(const CUnkTriple3& p_center, const CUnkTriple3& p_offset, float p_radius, unsigned int p_most,
        void** p_found, unsigned int& p_count, const CUnkFollowState* p_state);
    void Unk0x004b1110(const CUnkTriple3& p_place, CUnkGroundColour* p_colour, bool* p_flag, CUnkTriple3* p_ground,
        const CUnkFollowState* p_state);

    char m_unk0x00[0x14];
    CUnkRoadFollower* m_target; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004b0c20
void CUnkArgumentForwarder::Unk0x004b0c20(const CUnkTriple3& p_center, const CUnkTriple3& p_offset, float p_radius,
    unsigned int p_most, void** p_found, unsigned int& p_count, const CUnkFollowState* p_state)
{
    m_target->Unk0x004af010(p_center, p_offset, p_radius, p_most, p_found, p_count, p_state);
}

// FUNCTION: KNIGHTRIDER 0x004b0c50
void CUnkArgumentForwarder::Unk0x004b0c50(const CUnkTriple3& p_center, const CUnkTriple3& p_offset, float p_radius,
    unsigned int p_most, void** p_found, unsigned int& p_count, const CUnkFollowState* p_state)
{
    m_target->Unk0x004af150(p_center, p_offset, p_radius, p_most, p_found, p_count, p_state);
}

// FUNCTION: KNIGHTRIDER 0x004b1110
void CUnkArgumentForwarder::Unk0x004b1110(const CUnkTriple3& p_place, CUnkGroundColour* p_colour, bool* p_flag,
    CUnkTriple3* p_ground, const CUnkFollowState* p_state)
{
    reinterpret_cast<CUnkRoadFollower*>(m_target)->Unk0x004af260(p_place, p_colour, p_flag, p_ground, p_state);
}

struct CUnkPlainRef {
    ~CUnkPlainRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkCounted* m_object;
};

// FUNCTION: KNIGHTRIDER 0x004903e0
void Unk0x004903e0(CUnkPlainRef* p_first, CUnkPlainRef* p_last)
{
    for (; p_first != p_last; ++p_first) {
        p_first->~CUnkPlainRef();
    }
}

struct CUnkOffsetPoint {
    char m_unk0x00[0x24];
    int m_point;
};

float Unk0x004ab940(int* p_first, int* p_second, int* p_third); // leaf_methods_three.cpp

// FUNCTION: KNIGHTRIDER 0x004abbf0
float Unk0x004abbf0(CUnkOffsetPoint* p_first, CUnkOffsetPoint* p_second, CUnkOffsetPoint* p_third)
{
    return Unk0x004ab940(&p_first->m_point, &p_second->m_point, &p_third->m_point);
}

class CUnkNode;

void* Unk0x004bac50(CUnkNode* p_node);

class CUnkNode {
public:
    char m_unk0x00[0x18];
    CUnkNode* m_parent; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004a0f80
void* Unk0x004a0f80(CUnkNode* p_node)
{
    void* found = 0;
    while (!found) {
        p_node = p_node->m_parent;
        if (!p_node) {
            return 0;
        }
        found = Unk0x004bac50(p_node);
    }
    return found;
}

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CDaviMenuWindow : public CDaviGameObject {};

// FUNCTION: KNIGHTRIDER 0x004a0fa0
CDaviMenuWindow* Unk0x004a0fa0(CUnkNode* p_node)
{
    CDaviMenuWindow* window = 0;
    while (!window) {
        p_node = p_node->m_parent;
        if (!p_node) {
            return 0;
        }
        CDaviGameObject* object = static_cast<CDaviGameObject*>(Unk0x004bac50(p_node));
        window = dynamic_cast<CDaviMenuWindow*>(object);
    }
    return window;
}

class CUnkVirtualTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void* Unk0x10();
};

class CUnkMaybeTarget {
public:
    void* Unk0x004aa1b0();

    char m_unk0x00[0x20];
    CUnkVirtualTarget* m_target; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004aa1b0
void* CUnkMaybeTarget::Unk0x004aa1b0()
{
    if (m_target) {
        return m_target->Unk0x10();
    }
    return 0;
}

class CUnkCalledTarget;

typedef void (CUnkCalledTarget::*CUnkTargetMethod)(int);

class CUnkCalledTarget {};

class CUnkMethodCall {
public:
    void Unk0x0049dca0(int p_value);

    int m_unk0x00;
    int m_unk0x04;
    CUnkTargetMethod m_method; // 0x08
    int m_offset;              // 0x0c
    char* m_object;            // 0x10
};

// FUNCTION: KNIGHTRIDER 0x0049dca0
void CUnkMethodCall::Unk0x0049dca0(int p_value)
{
    if (m_object && m_method) {
        (reinterpret_cast<CUnkCalledTarget*>(m_object + m_offset)->*m_method)(p_value);
    }
}

class CUnkStringValue {
public:
    void Unk0x0043bd80(DaviString p_value); // string_value_and_zone.cpp
};

class CUnkTextPlayer {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();

    char m_unk0x04[0x11 - 4];
    bool m_playing; // 0x11
    char m_unk0x12[0x30 - 0x12];
    DaviString m_text; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004a8ff0
void CUnkTextTarget::Unk0x004a8ff0(bool p_play, DaviString p_text)
{
    CUnkTextPlayer* player = reinterpret_cast<CUnkTextPlayer*>(this);
    if (p_play) {
        if (p_text != player->m_text) {
            player->V10();
            reinterpret_cast<CUnkStringValue*>(this)->Unk0x0043bd80(p_text);
            player->m_playing = p_play;
        }
    }
    else {
        player->m_playing = false;
        player->V0c();
    }
}

struct CUnkRange {
    float m_from;
    float m_to;

    bool operator!=(const CUnkRange& p_other) const { return m_from != p_other.m_from || m_to != p_other.m_to; }
};

class CUnkRangePlayer {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual bool V14(float p_from, float p_to);

    void Play(const CUnkRange& p_range)
    {
        V10();
        if (V14(p_range.m_from, p_range.m_to)) {
            m_previous = m_current;
            m_current = p_range;
        }
        m_playing = true;
    }

    char m_unk0x04[0x11 - 4];
    bool m_playing; // 0x11
    char m_unk0x12[0x2c - 0x12];
    CUnkRange m_previous; // 0x2c
    CUnkRange m_current;  // 0x34
};

class CUnkRangeProperty {
public:
    void Unk0x004a89f0();

    char m_unk0x00[0x10];
    CUnkRangePlayer* m_target; // 0x10
    CUnkRange m_range;         // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004a89f0
void CUnkRangeProperty::Unk0x004a89f0()
{
    CUnkRangePlayer* target = m_target;
    if (target) {
        CUnkRange range = m_range;
        if (range != target->m_current) {
            target->Play(range);
        }
    }
}
