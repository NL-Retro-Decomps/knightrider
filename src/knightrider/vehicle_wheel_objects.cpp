// The wheels of a vehicle that are objects of their own. CVehicle, CGOPhysicalVehicle, CDaviGameObject and
// CDaviGameObjectWithVehiclePhysicsWheel are the game's names (from its RTTI), the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviGameState;
class NiNode;

// The linker kept one constructor for all counted pointers that are made from a node.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050

    NiNode* m_object;
};

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};

struct CUnkNodeKind {
    const char* m_name;
    const CUnkNodeKind* m_base;
};

struct CUnkPlacePoint {
    float m_x;
    float m_y;
    float m_z;
};

// A node of the engine's tree, as in state_steps_and_releases.cpp.
class CUnkWalkedNode {
public:
    virtual ~CUnkWalkedNode();
    virtual const CUnkNodeKind* GetType() const; // vtable+0x04

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkNodeKind* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    int m_refs; // 0x04
    char m_unk0x08[0x50 - 0x08];
    CUnkPlacePoint m_place; // 0x50
    char m_unk0x5c[0xe4 - 0x5c];
    CUnkWalkedNode** m_children; // 0xe4: of a group
    int m_unk0xe8;
    unsigned int m_count; // 0xec
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

static inline CUnkWalkedNode* CastGroup(CUnkWalkedNode* p_node)
{
    return p_node ? (p_node->IsKindOf(&g_unk0x0065cdb0) ? p_node : 0) : 0;
}

class CUnk0x00530cd0;
const char* Unk0x0048df90(CUnk0x00530cd0* p_from); // leaf_methods_eleven.cpp: the text of a node

struct CUnkTextRange {
    CUnkTextRange(const char* p_text); // tiny_methods2.cpp

    const char* m_begin;
    const char* m_at;
    int m_unk0x08;
};

class CUnkTextPart {
public:
    // medium_passers.cpp: whether a setting of a section has this value
    bool Unk0x004dfed0(const char* p_text, unsigned int p_length, const char* p_word, int p_exact);
};

class CUnkStateMaker {
public:
    void* Unk0x004bded0(
        CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second, int p_third); // state_maker_forward.cpp
};
typedef void* (CUnkStateMaker::*CUnkMakeFromNode)(CDaviRCPtr<NiNode> p_node, int p_first, int p_second, int p_third);

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // level_object_adding.cpp
};

class CDaviGameObject;

class CDaviObjectRefProp : public CDaviRC {
public:
    CDaviGameObject* m_object; // 0x08
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    CDaviObjectRefProp* Prop()
    {
        reinterpret_cast<CDaviObjectWithRefProp*>(this)->Unk0x004da6b0();
        return m_prop;
    }
    bool IsLast() const { return m_prop && m_prop->Refs() - 1 == 1; }

    CDaviObjectRefProp* m_prop; // 0x04
};

class CDaviGameObjectWithVehiclePhysicsWheel : public CDaviGameObject {};

// GLOBAL: KNIGHTRIDER 0x0063c038
// ??_R0?AVCDaviGameObjectWithVehiclePhysicsWheel@@@8

// A pointer to an object that deletes the object when it is the last one.
struct CUnkObjectPointer {
    // Written out for the match: found by trying, the short form with ?: gives other code (0x0050fe1c).
    CUnkObjectPointer(CDaviGameObject* p_object)
    {
        if (!p_object) {
            m_prop = 0;
        }
        else {
            m_prop = p_object->Prop();
            if (m_prop) {
                m_prop->AddRef();
            }
        }
    }
    ~CUnkObjectPointer()
    {
        if (m_prop) {
            CDaviGameObject* object = m_prop->m_object;
            if (object && object->IsLast()) {
                delete object;
            }
            m_prop->Release();
        }
    }

    CDaviGameObject* Get() const { return m_prop ? m_prop->m_object : 0; }

    CDaviObjectRefProp* m_prop;
};

class CUnk0x004844c0;

// The same as in vehicle_alternative_shapes.cpp.
struct CUnkMakeContext {
    // Found by trying: with these two calls the registers come out as in the original.
    CUnk0x004844c0* Application() const { return m_application; }
    CUnkLevelObjects* Level() const { return m_level; }

    int m_unk0x00[2];
    CUnk0x004844c0* m_application; // 0x08
    CUnkLevelObjects* m_level;     // 0x0c
};

// What 0x0050fc20 makes for the vehicle.
class CGOPhysicalVehicle {
public:
    char m_unk0x00[0x18];
    CUnkPlacePoint m_wheels[4]; // 0x18: as in physical_vehicle_wheels.cpp
};

class CVehicle {
public:
    void Unk0x0050fcf0(CUnkMakeContext* p_context);

    CUnkWalkedNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x000[0x94];
    bool m_hasNode;         // 0x94
    CUnkWalkedNode* m_node; // 0x98
    char m_unk0x09c[0xc4 - 0x9c];
    CGOPhysicalVehicle* m_physics; // 0xc4
    char m_unk0x0c8[0x2e8 - 0xc8];
    CDaviGameObjectWithVehiclePhysicsWheel* m_wheels[4]; // 0x2e8
};

// Slot 0x6c of the vtable of CVehicle (0x00615270).
// Makes an object of each group below the vehicle whose settings have the type "wheel", and keeps where it stands. There is
// room for four; nothing checks that there are no more.
// FUNCTION: KNIGHTRIDER 0x0050fcf0
void CVehicle::Unk0x0050fcf0(CUnkMakeContext* p_context)
{
    CUnkStateMaker* type = static_cast<CUnkStateMaker*>(
        reinterpret_cast<CUnk0x004b5270*>(p_context->m_level)->Unk0x004b5270("VEHICLEwheel"));
    CUnkWalkedNode* node = Node();
    int count = 0;
    for (unsigned int i = 0; i < node->m_count; i++) {
        CUnkWalkedNode* child = CastGroup(node->m_children[i]);
        if (child) {
            CUnkTextRange range(Unk0x0048df90(reinterpret_cast<CUnk0x00530cd0*>(child)));
            if (reinterpret_cast<CUnkTextPart*>(&range)->Unk0x004dfed0(
                    "General", reinterpret_cast<unsigned int>("Type") /* LIKELY the key, not a length */, "wheel", 0)) {
                m_physics->m_wheels[count] = child->m_place;
                CUnkObjectPointer wheel(static_cast<CDaviGameObject*>(
                    (type->*reinterpret_cast<CUnkMakeFromNode>(&CUnkStateMaker::Unk0x004bded0))(
                        reinterpret_cast<NiNode*>(child), 0, reinterpret_cast<int>(p_context->Level()),
                        reinterpret_cast<int>(p_context->Application()))));
                if (wheel.Get()) {
                    CDaviGameObjectWithVehiclePhysicsWheel* object =
                        dynamic_cast<CDaviGameObjectWithVehiclePhysicsWheel*>(wheel.Get());
                    p_context->m_level->Unk0x004b5560(object);
                    m_wheels[count] = object;
                }
                count++;
            }
        }
    }
}
