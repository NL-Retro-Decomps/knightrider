// The trigger that starts a camera of a movie when KITT drives through it: its constructor and the start. The class names
// without Unk are the game's (from its RTTI); the members and the other names are ours. movie_sequence.cpp has the steps
// and the end of the same effect.

#include "camera_property_static_base.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// The default settings and the name of the effect, defined in static_names_split.cpp.
extern DaviString g_unk0x00659354; // "0"
extern DaviString g_unk0x006591c0; // "1.0"
extern DaviString g_unk0x0065916c; // "1.0"
extern DaviString g_unk0x006591e8; // "0"
extern DaviString g_unk0x006590e8; // "StaticCamera01"
extern DaviString g_unk0x00659344; // "100"
extern DaviString g_unk0x006591b4; // "90.0"
extern DaviString g_unk0x00659380; // "MovieEffect"

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

class CDaviCameraPropertyDynamic : public CDaviCameraProperty {
public:
    CDaviCameraPropertyDynamic();
    virtual ~CDaviCameraPropertyDynamic();
};

class CDaviCameraPropertyDynamicFollow : public CDaviCameraPropertyDynamic {
public:
    CDaviCameraPropertyDynamicFollow();
    virtual ~CDaviCameraPropertyDynamicFollow();

    int m_target; // 0x0c
};

class CDaviCameraPropertyDynamicFollowOutside : public CDaviCameraPropertyDynamicFollow {
public:
    CDaviCameraPropertyDynamicFollowOutside();
    virtual ~CDaviCameraPropertyDynamicFollowOutside();

    CUnkTriple3 m_targetOffset; // 0x10
    CUnkTriple3 m_cameraOffset; // 0x1c
};

class CDaviCameraPropertyDynamicFollowSide : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CDaviCameraPropertyDynamicFollowSide(); // camera_dynamic_constructors.cpp
    virtual ~CDaviCameraPropertyDynamicFollowSide();

    void SetDistance(float p_distance) { m_distance = p_distance; }

    bool m_left;      // 0x28
    float m_distance; // 0x2c
};

class CDaviCameraPropertyDynamicFollowRotate : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CDaviCameraPropertyDynamicFollowRotate(); // camera_dynamic_constructors.cpp
    virtual ~CDaviCameraPropertyDynamicFollowRotate();

    void SetDistance(float p_distance) { m_distance = p_distance; }
    void SetRotation(float p_rotation) { m_rotation = p_rotation; }

    bool m_unk0x28;
    float m_angle;    // 0x2c
    float m_distance; // 0x30
    float m_rotation; // 0x34
};

class CDaviCameraPropertyDynamicFollowStatic : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CDaviCameraPropertyDynamicFollowStatic(); // camera_follow_static_constructor.cpp
    virtual ~CDaviCameraPropertyDynamicFollowStatic();

    CUnkTriple3 m_place; // 0x28
    char m_unk0x34[0x54 - 0x34];
};

class CUnkTarget0x0041e570;

class CUnkHolder0x0041e570 {
public:
    void Unk0x0041e570(CUnkTarget0x0041e570* p_object); // object_ptr_setters.cpp: sets the target of a camera
};

static inline void Follow(CDaviCameraPropertyDynamicFollow* p_camera, void* p_target)
{
    reinterpret_cast<CUnkHolder0x0041e570*>(p_camera)->Unk0x0041e570(static_cast<CUnkTarget0x0041e570*>(p_target));
}

class CUnkNamedObject;

class CUnkNamedSlots {
public:
    void Unk0x0041e0e0(CUnkNamedObject* p_object); // named_slot_replacing.cpp
};

class CDaviGameState;

class CUnkNamedStates {
public:
    CDaviGameState* Unk0x00420520(const DaviString& p_name); // named_state_lookup.cpp
};

class CUnk0x00420450 {
public:
    void Unk0x00420450(void* p_position); // movie_sequence.cpp: takes the name of an effect
};

// A node of the scene.
class CUnkPlacedNode {
public:
    virtual ~CUnkPlacedNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x84 - 0x08];
    CUnkTriple3 m_place; // 0x84: in the world
};

// A CStaticCamera (the game's name): 0x004319e0 searches the row at 0x40 that 0x004317f0 (camera_trigger.cpp) fills.
struct CUnkNamedEntry0x004319e0 {
    char m_unk0x00[0xc4];
    CUnkPlacedNode* m_node;  // 0xc4
    DaviString m_name;       // 0xc8
    DaviString m_targetName; // 0xcc
};

class CUnkNamedRow0x004319e0 {
public:
    CUnkNamedEntry0x004319e0* Unk0x004319e0(const DaviString& p_name); // row_name_lookups.cpp: the camera of this name
};

// A CStaticCameraTarget (the game's name), from the row at 0x4c that 0x004317f0 fills.
struct CUnkNamedEntry0x00431a40;

class CUnkNamedRow0x00431a40 {
public:
    CUnkNamedEntry0x00431a40* Unk0x00431a40(const DaviString& p_name); // row_name_lookups.cpp: the target of this name
};

class CUnk0x00431ab0 {
public:
    void* Unk0x00431ab0(); // trivial_methods.cpp: the name of the effect that runs when this one does not
};

class CUnkNamedValues {
public:
    int Unk0x004d3360(const char* p_name); // sound_sources_and_lookups.cpp
};

class CUnk0x004d2870 {
public:
    void Unk0x004d29f0(const char* p_name, int p_unk); // menu_sound_settings.cpp

    int Volume(const char* p_name) { return m_volumes.Unk0x004d3360(p_name); }

    char m_unk0x00[0x10];
    CUnkNamedValues m_volumes; // 0x10
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType();
};

class CMovieCameraTriggerType : public CDaviGameObjectType {
public:
    CUnkNamedEntry0x004319e0* Camera(const DaviString& p_name)
    {
        return reinterpret_cast<CUnkNamedRow0x004319e0*>(this)->Unk0x004319e0(p_name);
    }
    CUnkNamedEntry0x00431a40* Target(const DaviString& p_name)
    {
        return reinterpret_cast<CUnkNamedRow0x00431a40*>(this)->Unk0x00431a40(p_name);
    }

    // 0x40 is a row of CStaticCamera* and 0x4c one of CStaticCameraTarget*. camera_trigger.cpp, which fills them, calls
    // this class CMovieCameraTrigger.
    char m_unk0x04[0x58 - 0x04];
    CUnk0x00420450* m_director; // 0x58: a CDaviGameObjectCinematicDirector
    char m_unk0x5c[0x68 - 0x5c];
    int m_volume; // 0x68: of the music, from before the effect
    // 0x6c: goes up at the start of an effect with a game speed below 1, and down at the end of every effect (0x00432220).
    // So in the original it can become -1, and then the next slow effect does not silence the music.
    int m_slowEffects;
};

class CDaviGameObject {
public:
    CDaviGameObject(void* p_a, void* p_b);
    virtual ~CDaviGameObject();

    // Found by trying variants: with this one and Unk0x0c() below in place of the members, 0x00431ee0 gets the registers
    // of the original.
    CDaviGameObjectType* Type() const { return m_type; }

    char m_unk0x04[0x6c - 0x04];
    CDaviGameObjectType* m_type; // 0x6c
    char m_unk0x70[0xc4 - 0x70];
};

class CKittVehicle : public CDaviGameObject {};

struct CUnkTriggerContact {
    int Unk0x0c() const { return m_unk0x0c; }

    char m_unk0x00[0x0c];
    int m_unk0x0c; // 0x0c
};

CDaviGameObject* Unk0x004bb470(int p_unk); // scene_object_casts.cpp: the object that touches the trigger

class CDaviGameObjectPhantom : public CDaviGameObject {
public:
    CDaviGameObjectPhantom(void* p_unk, void* p_type); // phantom_constructor.cpp
    virtual ~CDaviGameObjectPhantom();

    char m_unk0xc4[0xe8 - 0xc4];
};

// CUnkMovieSequence of movie_sequence.cpp is this class too: its 0x00432100 is slot 1 of this vtable. Unk0x00431ee0() is
// slot 15 (vtable+0x3c). Of the virtual methods only the destructor is declared here.
// VTABLE: KNIGHTRIDER 0x0060f794
class CMovieCameraTrigger : public CDaviGameObjectPhantom {
public:
    CMovieCameraTrigger(void* p_unk, CMovieCameraTriggerType* p_type);

    void Unk0x00431ee0(CUnkTriggerContact* p_contact, int p_unk);

    CUnkTriple3 m_place;  // 0xe8
    float m_effectTime;   // 0xf4
    int m_effectType;     // 0xf8
    float m_elapsed;      // 0xfc
    bool m_running;       // 0x100
    float m_gameSpeed;    // 0x104
    bool m_speedChanges;  // 0x108: the game gets its new speed in the next step
    float m_oldSpeed;     // 0x10c
    bool m_leftSide;      // 0x110
    DaviString m_camera;  // 0x114
    float m_distance;     // 0x118
    float m_rotation;     // 0x11c
    DaviString m_identifier; // 0x120
    bool m_enabled;       // 0x124
    CKittVehicle* m_vehicle; // 0x128
    CDaviRCPtr<CDaviCameraPropertyDynamicFollowRotate> m_rotate; // 0x12c
    CDaviRCPtr<CDaviCameraPropertyDynamicFollowSide> m_side;     // 0x130
    CDaviRCPtr<CDaviCameraPropertyDynamicFollowStatic> m_static; // 0x134
};

// FUNCTION: KNIGHTRIDER 0x00431b30
CMovieCameraTrigger::CMovieCameraTrigger(void* p_unk, CMovieCameraTriggerType* p_type)
    : CDaviGameObjectPhantom(p_unk, p_type), m_place(0.0f, 0.0f, 0.0f), m_effectTime(g_unk0x006591c0.ToFloat()),
      m_effectType(g_unk0x00659354.ToInt()), m_elapsed(0.0f), m_running(false), m_gameSpeed(g_unk0x0065916c.ToFloat()),
      m_speedChanges(false), m_oldSpeed(1.0f), m_leftSide(g_unk0x006591e8.ToBool()), m_camera(g_unk0x006590e8),
      m_distance(g_unk0x00659344.ToFloat()), m_rotation(g_unk0x006591b4.ToFloat()), m_enabled(true), m_vehicle(0)
{
    m_rotate = new CDaviCameraPropertyDynamicFollowRotate;
    m_rotate->m_targetOffset = CUnkTriple3(0.0f, 0.0f, 0.0f);
    m_rotate->m_cameraOffset = CUnkTriple3(0.0f, -100.0f, 30.0f);
    m_side = new CDaviCameraPropertyDynamicFollowSide;
    m_side->m_targetOffset = CUnkTriple3(0.0f, 0.0f, 0.0f);
    m_side->m_cameraOffset = CUnkTriple3(0.0f, -100.0f, 30.0f);
    m_static = new CDaviCameraPropertyDynamicFollowStatic;
    m_static->m_targetOffset = CUnkTriple3(0.0f, 0.0f, 0.0f);
    m_static->m_cameraOffset = CUnkTriple3(0.0f, -100.0f, 30.0f);
}

static inline void Show(CMovieCameraTriggerType* p_type, CDaviCameraProperty* p_camera)
{
    reinterpret_cast<CUnkNamedSlots*>(
        reinterpret_cast<CUnkNamedStates*>(p_type->m_director)->Unk0x00420520(g_unk0x00659380))
        ->Unk0x0041e0e0(reinterpret_cast<CUnkNamedObject*>(p_camera));
}

// Starts the effect when what touches the trigger is KITT.
// Does not match yet: only the address of the 1.0 differs, 0x0060e420 in the original. STRONGLY SUPPORTED: the original has
// a literal here too. With the constant by name the compiler puts the store to m_speedChanges before the comparison, also
// when m_gameSpeed is read into a variable first; with a literal the order is that of the original.
// FUNCTION: KNIGHTRIDER 0x00431ee0
void CMovieCameraTrigger::Unk0x00431ee0(CUnkTriggerContact* p_contact, int p_unk)
{
    if (p_contact && m_enabled) {
        CDaviGameObject* object = Unk0x004bb470(p_contact->Unk0x0c());
        CKittVehicle* kitt = dynamic_cast<CKittVehicle*>(object);
        if (kitt) {
            m_vehicle = kitt;
            CMovieCameraTriggerType* type = dynamic_cast<CMovieCameraTriggerType*>(Type());
            if (*static_cast<DaviString*>(reinterpret_cast<CUnk0x00431ab0*>(type)->Unk0x00431ab0())
                != g_unk0x00659380) {
                type->m_director->Unk0x00420450(&g_unk0x00659380);
            }
            switch (m_effectType) {
            case 0:
                m_rotate->m_angle = 0.0f;
                Follow(m_rotate.Get(), kitt);
                m_rotate->SetDistance(m_distance);
                m_rotate->SetRotation(m_rotation);
                Show(type, m_rotate.Get());
                break;
            case 1:
                m_side->m_left = m_leftSide;
                Follow(m_side.Get(), kitt);
                m_side->SetDistance(m_distance);
                Show(type, m_side.Get());
                break;
            case 2: {
                CUnkNamedEntry0x004319e0* camera = type->Camera(m_camera);
                if (_strcmpi(camera->m_targetName.Text(), "Kitt")) {
                    CUnkNamedEntry0x00431a40* target = type->Target(camera->m_targetName);
                    Follow(m_static.Get(), target);
                }
                else {
                    Follow(m_static.Get(), kitt);
                }
                {
                    CDaviRCPtr<CUnkPlacedNode> node = camera->m_node;
                    m_static->m_place = node->m_place;
                }
                Show(type, m_static.Get());
                break;
            }
            }
            m_speedChanges = true;
            if (m_gameSpeed < 1.0f) {
                int effects = type->m_slowEffects;
                if (effects == 0) {
                    type->m_volume = g_unk0x0065b5f4->Volume("MUSIC");
                    g_unk0x0065b5f4->Unk0x004d29f0("MUSIC", 0);
                }
                type->m_slowEffects = effects + 1;
            }
            m_running = true;
        }
    }
}
