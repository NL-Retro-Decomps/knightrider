// KITT's dashboard on the screen: finding its dials, texts and pictures in the scene, and moving them with the car. The names
// of the CApp, CDavi, CDGO, CKitt and CFixedProperty classes and the names of the elements are the game's (from its RTTI and
// its texts); the other names are ours.

#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <math.h>
#include <stdlib.h>

extern const float g_unk0x0060e360; // kitt_dashboard_numbers.cpp: 0.5, LIKELY how long the arrow takes to turn
extern const float g_unk0x0060e420; // float_constants.cpp: 1.0
extern float g_unk0x0065cca0;       // corona_quad_sizing.cpp: LIKELY pi

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp: keeps a value between two limits

class CDaviGameState;
class CDaviObjectRefProp;
class CDaviGameObject;
class CFixedProperty;
class CUnkMarked;
struct CUnkNodeKind;

// The copy and the release of a counted pointer that are calls. The linker folded the equal ones into one each; these are
// the types that they have in our symbols (game_state_tree.cpp, ini_file_system.cpp).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340
    ~CDaviRCPtr();

    CDaviGameState* m_object; // 0x00
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940

    CFixedProperty* m_object; // 0x00
};

template <class T>
class CDaviObjectPtr;

template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr(); // 0x0043b680

    CDaviRCPtr<CDaviGameState> m_ref; // 0x00
};

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

// 0x004da710 is declared with another return type in object_ref_prop.cpp. Here the result is released by 0x0043b680, the
// destructor of a CDaviObjectPtr, so the call goes through a pointer to a member with that return type.
typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*CUnkGetRef)();

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

// The copy of a counted pointer: made with a call, and released with a call of its
// destructor or of CDaviRC::Release. The original has both.
struct CUnkCopiedRef {
    CUnkCopiedRef(const CDaviRCPtr<CDaviGameState>& p_ref)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(p_ref);
    }

    CDaviRC* m_object; // 0x00
};

struct CUnkDestroyedRef : public CUnkCopiedRef {
    CUnkDestroyedRef(const CDaviRCPtr<CDaviGameState>& p_ref) : CUnkCopiedRef(p_ref) {}
    ~CUnkDestroyedRef() { reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(this)->~CDaviRCPtr<CFixedProperty>(); }
};

struct CUnkReleasedRef : public CUnkCopiedRef {
    CUnkReleasedRef(const CDaviRCPtr<CDaviGameState>& p_ref) : CUnkCopiedRef(p_ref) {}
    ~CUnkReleasedRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }
};

class CUnkDialOwner {
public:
    void Unk0x00552ad0(float p_value); // leaf_methods_nine.cpp: shows a value from 0 to 1
};

class CUnkRenamed {
public:
    void Unk0x004a5110(const DaviString& p_name); // tiny_calls2.cpp: takes another text
};

class CLeaf0x004a5140 {
public:
    void Unk0x004a5140(int p_unk); // leaf_getters_100.cpp: LIKELY takes the number of a text of the language
};

class CUnk0x005527f0 {
public:
    void Unk0x005527f0(); // object_factory_methods.cpp: LIKELY makes the letters again
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CDGOOverlayElement : public CDaviGameObject {
public:
    char m_unk0x04[0xc8 - 0x04];
    DaviString m_name; // 0xc8
    bool m_visible;    // 0xcc: LIKELY, see the blinking of the arrow in Unk0x0041cf80
};

class CDGOOverlayElementAnimable : public CDGOOverlayElement {
public:
    void Show(float p_value) { reinterpret_cast<CUnkDialOwner*>(this)->Unk0x00552ad0(p_value); }
};

class CDGOOverlayElementAnimableText : public CDGOOverlayElementAnimable {
public:
    void SetText(const DaviString& p_text) { reinterpret_cast<CUnkRenamed*>(m_text)->Unk0x004a5110(p_text); }
    void SetLine(int p_line) { reinterpret_cast<CLeaf0x004a5140*>(m_text)->Unk0x004a5140(p_line); }
    void Refresh() { reinterpret_cast<CUnk0x005527f0*>(this)->Unk0x005527f0(); }

    char m_unk0xd0[0xe8 - 0xd0];
    char m_text[0x54]; // 0xe8: the size is not known
};

// What stands for an object.
template <class T>
struct CUnkProxy {
    int m_unk0x00[2];
    T* m_object; // 0x08
};

template <class T>
struct CUnkElementEntry {
    T* Get() const { return !m_proxy ? 0 : m_proxy->m_object; }

    CUnkProxy<T>* m_proxy; // 0x00
};

// A pointer to an element, through what stands for it.
template <class T>
struct CUnkElementHold {
    template <class Found>
    __forceinline void Take(T* p_element, Found*)
    {
        if (!p_element) {
            if (m_proxy) {
                reinterpret_cast<CDaviRC*>(m_proxy)->Release();
            }
            m_proxy = 0;
        }
        else {
            Found found((reinterpret_cast<CDaviObjectWithRefProp*>(p_element)
                             ->*reinterpret_cast<CUnkGetRef>(&CDaviObjectWithRefProp::Unk0x004da710))()
                            .m_ref);
            reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(found.m_object));
        }
    }
    __forceinline void Set(T* p_element) { Take(p_element, static_cast<CUnkReleasedRef*>(0)); }
    __forceinline void SetByCall(T* p_element) { Take(p_element, static_cast<CUnkDestroyedRef*>(0)); }

    bool Has() const { return m_proxy && m_proxy->m_object; }
    T* operator->() const { return m_proxy->m_object; }

    CUnkProxy<T>* m_proxy; // 0x00
};

class CLeaf0x004a8580 {
public:
    int Unk0x004a8580(); // leaf_getters_100d.cpp: the object of a pointer
};

class CUnk0x0050a740 {
public:
    float Unk0x0050a760(); // driver_states.cpp: the damage, as a part of 1 (LIKELY, as in submission_steps.cpp)
};

class CUnkThreeFlags {
public:
    bool Unk0x004306e0(int p_index) const; // tiny_methods.cpp: whether KITT has this ability (LIKELY)
};

class CUnkFadedUser {
public:
    void Unk0x0041d640(float p_value); // node_fading.cpp: LIKELY how see-through the arrow is
};

struct CUnkPosition {
    CUnkPosition() {}
    CUnkPosition(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkPosition operator-(const CUnkPosition& p_other) const
    {
        return CUnkPosition(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkRotation {
    float m_entries[9];
};

struct CUnkPlacedNode {
    char m_unk0x00[0x60];
    CUnkRotation m_worldTurn;  // 0x60
    CUnkPosition m_worldPlace; // 0x84
};

// The members have the names of kitt_target_guiding.cpp and kitt_board_computer.cpp.
struct CUnkScriptTargets {
    char m_unk0x00[0x14];
    int m_current; // 0x14
};

struct CKittBoardComputer {
    // Whether there is another text since the last time.
    bool TakeChanged()
    {
        bool changed = m_changed;
        m_changed = false;
        return changed;
    }

    char m_unk0x00[0x1c];
    // STRONGLY SUPPORTED: 0x0040d180 (briefing_steps.cpp) puts the text of the goal here and sets m_changed, and this file
    // shows it in "ObjectiveText".
    DaviString m_objective; // 0x1c
    bool m_changed;         // 0x20
};

class CKittVehicle : public CDaviGameObject {
public:
    CUnkPlacedNode* Node() const { return m_hasNode ? m_node : 0; }
    bool Can(int p_index) const { return reinterpret_cast<const CUnkThreeFlags*>(this)->Unk0x004306e0(p_index); }
    float Damage() { return reinterpret_cast<CUnk0x0050a740*>(this)->Unk0x0050a760(); }

    char m_unk0x04[0x94 - 0x04];
    bool m_hasNode;         // 0x94
    CUnkPlacedNode* m_node; // 0x98
    char m_unk0x9c[0x240 - 0x9c];
    float m_speed; // 0x240
    char m_unk0x244[0x2a8 - 0x244];
    float m_steering; // 0x2a8: STRONGLY SUPPORTED, from -1 to 1 (0x0050bee8; vehicle_steering_driver.cpp)
    char m_unk0x2ac[0x3b4 - 0x2ac];
    int m_mode; // 0x3b4
    char m_unk0x3b8[0x3bc - 0x3b8];
    float m_high; // 0x3bc
    char m_unk0x3c0[0x40c - 0x3c0];
    // STRONGLY SUPPORTED: 0x00430790 sets it when it starts a sound, and 0x004307e0 clears it when that has ended.
    bool m_talking; // 0x40c
    char m_unk0x40d[0x494 - 0x40d];
    CKittBoardComputer* m_computer; // 0x494
    CUnkScriptTargets* m_targets;   // 0x498
    char m_unk0x49c[0x4ec - 0x49c];
    // LIKELY what is left of the super pursuit mode, shown in "SPM": it falls by 0.1 x the step (0x0042ef93), rises by
    // 0.05 x the step (0x0042f20d) and is kept from 0 to 1 (0x0042f222).
    float m_pursuitLeft; // 0x4ec
    char m_unk0x4f0[0x4f4 - 0x4f0];
    // STRONGLY SUPPORTED: how far the turbo boost is recharged, shown in "Turbo". It starts at 1 (0x0042d428), is set to 0
    // (0x0042b8bb) and rises by 0.4 x the step up to 1 (0x0042d810 to 0x0042d841).
    float m_boostCharge; // 0x4f4
    char m_unk0x4f8[0x4fc - 0x4f8];
    CUnkPosition m_goal; // 0x4fc
};

struct CUnkStepInfo {
    float Step() const { return m_step; }

    float m_now;  // 0x00: LIKELY, the arrow blinks with it
    float m_step; // 0x04
};

// The car that is held, as the original asks for it: with a call.
struct CUnkCarHold {
    CKittVehicle* Kitt()
    {
        return dynamic_cast<CKittVehicle*>(
            reinterpret_cast<CDaviGameObject*>(reinterpret_cast<CLeaf0x004a8580*>(this)->Unk0x004a8580()));
    }

    void* m_ref; // 0x00
};

// overlay_scene_loading.cpp describes it.
class CAppOverlayController {
public:
    virtual ~CAppOverlayController();
    void Unk0x0041c2a0(const DaviString& p_path, CUnkNodeKind* p_kind); // vtable+0x04 of 0x0060edb8

    char m_unk0x04[0x14 - 0x04];
    CUnkElementEntry<CDGOOverlayElement>* m_elements; // 0x14
    int m_count;                                      // 0x18
    int m_capacity;                                   // 0x1c
    CUnkCarHold m_car;                                // 0x20
};

// base_derived_constructors.cpp has the constructor and overlay_controller_destructors.cpp the destructor. The two methods
// are virtual in the game: they are in the table 0x0060edc8. Here they are plain methods named after their addresses, as in
// overlay_scene_loading.cpp: the annotation of the table is in base_derived_constructors.cpp, whose class does not have
// them yet.
class CAppOverlayControllerKittInfo : public CAppOverlayController {
public:
    virtual ~CAppOverlayControllerKittInfo();
    void Unk0x0041c6f0(const DaviString& p_path, const CUnkStepInfo* p_info); // vtable+0x04 of 0x0060edc8
    void Unk0x0041cf80(const CUnkStepInfo* p_info);                           // vtable+0x08

    CUnkElementHold<CDGOOverlayElementAnimable> m_speed;             // 0x24
    CUnkElementHold<CDGOOverlayElementAnimable> m_damage;            // 0x28
    CUnkElementHold<CDGOOverlayElementAnimable> m_turbo;             // 0x2c
    CUnkElementHold<CDGOOverlayElementAnimable> m_pursuit;           // 0x30
    CUnkElementHold<CDGOOverlayElementAnimable> m_steering;          // 0x34
    CUnkElementHold<CDGOOverlayElementAnimable> m_nose;              // 0x38
    CUnkElementHold<CDGOOverlayElementAnimable> m_talker;            // 0x3c
    CUnkElementHold<CDGOOverlayElementAnimable> m_arrow;             // 0x40
    CUnkElementHold<CDGOOverlayElementAnimableText> m_speedText;     // 0x44
    CUnkElementHold<CDGOOverlayElementAnimableText> m_speedLabel;    // 0x48
    CUnkElementHold<CDGOOverlayElementAnimableText> m_damageText;    // 0x4c
    CUnkElementHold<CDGOOverlayElementAnimableText> m_damageLabel;   // 0x50
    CUnkElementHold<CDGOOverlayElementAnimableText> m_turboLabel;    // 0x54
    CUnkElementHold<CDGOOverlayElementAnimableText> m_pursuitLabel;  // 0x58
    CUnkElementHold<CDGOOverlayElementAnimableText> m_objectiveText; // 0x5c
    DaviString m_objective;                                          // 0x60
    float m_untilScroll;                                             // 0x64
    int m_scrolled;                                                  // 0x68: how many letters
    bool m_noseMoves;                                                // 0x6c
    float m_noseAt;                                                  // 0x70
    float m_noseSpeed;                                               // 0x74
    float m_angle;                                                   // 0x78: of the arrow
    float m_lastAngle;                                               // 0x7c
    float m_turned;                                                  // 0x80: the time since m_angle was worked out
};

// Loads the scene and keeps the elements that have a name that it knows. The labels get their texts at once.
// The explicit DaviString in the comparisons, which labels use SetByCall, and the reference to m_damage were found by
// trying: without the reference, this and the addresses of the members change registers in the whole function.
// Does not match yet: the original puts the address of m_damage in edi first (0x0041c816) and then in ecx; here it goes
// straight to ecx.
// FUNCTION: KNIGHTRIDER 0x0041c6f0
void CAppOverlayControllerKittInfo::Unk0x0041c6f0(const DaviString& p_path, const CUnkStepInfo* p_info)
{
    Unk0x0041c2a0(p_path, reinterpret_cast<CUnkNodeKind*>(const_cast<CUnkStepInfo*>(p_info)));
    for (int i = 0; i < m_count; i++) {
        CDGOOverlayElement* element = m_elements[i].Get();
        DaviString name = element->m_name;
        CUnkElementHold<CDGOOverlayElementAnimable>& damage = m_damage;
        CDGOOverlayElementAnimable* animable = dynamic_cast<CDGOOverlayElementAnimable*>(element);
        if (animable) {
            if (!name.CompareNoCase(DaviString("Speed"))) {
                m_speed.Set(animable);
            }
            if (!name.CompareNoCase(DaviString("Damage"))) {
                damage.Set(animable);
            }
            else if (!name.CompareNoCase(DaviString("Turbo"))) {
                m_turbo.Set(animable);
            }
            else if (!name.CompareNoCase(DaviString("SPM"))) {
                m_pursuit.Set(animable);
            }
            else if (!name.CompareNoCase(DaviString("SteeringWheel"))) {
                m_steering.Set(animable);
            }
            else if (!name.CompareNoCase(DaviString("NoseAnimation"))) {
                m_nose.Set(animable);
            }
            else if (!name.CompareNoCase(DaviString("Talker"))) {
                m_talker.Set(animable);
            }
            else if (!name.CompareNoCase(DaviString("Arrow"))) {
                m_arrow.Set(animable);
            }
        }
        CDGOOverlayElementAnimableText* text = dynamic_cast<CDGOOverlayElementAnimableText*>(element);
        if (text) {
            if (!name.CompareNoCase(DaviString("SpeedText"))) {
                m_speedText.Set(text);
            }
            else if (!name.CompareNoCase(DaviString("SpeedTextLabel"))) {
                m_speedLabel.SetByCall(text);
                m_speedLabel->SetText("MPH");
                m_speedLabel->Refresh();
            }
            else if (!name.CompareNoCase(DaviString("DamageText"))) {
                m_damageText.Set(text);
            }
            else if (!name.CompareNoCase(DaviString("DamageTextLabel"))) {
                m_damageLabel.SetByCall(text);
                m_damageLabel->SetLine(0x179);
                m_damageLabel->Refresh();
            }
            else if (!name.CompareNoCase(DaviString("SPMTextLabel"))) {
                m_pursuitLabel.Set(text);
                m_pursuitLabel->SetLine(0x17b);
                m_pursuitLabel->Refresh();
            }
            else if (!name.CompareNoCase(DaviString("TurboTextLabel"))) {
                m_turboLabel.Set(text);
                m_turboLabel->SetLine(0x18e);
                m_turboLabel->Refresh();
            }
            else if (!name.CompareNoCase(DaviString("ObjectiveText"))) {
                m_objectiveText.SetByCall(text);
                m_objectiveText->SetText("");
                m_objectiveText->Refresh();
            }
        }
    }
}

// That this is a function of its own was found by trying: the division then loads the highest speed first.
static inline float Absolute(float p_value)
{
    return static_cast<float>(fabs(p_value));
}

// One step: shows the speed, the damage, how far the turbo boost is recharged, what is left of the super pursuit mode
// (LIKELY), the steering and the arrow to the target, and lets the text of the objective walk past.
// Does not match yet: the z of the place to go to, which is not used, is copied one step too early (0x0041d297 and
// 0x0041d2a4).
// FUNCTION: KNIGHTRIDER 0x0041cf80
void CAppOverlayControllerKittInfo::Unk0x0041cf80(const CUnkStepInfo* p_info)
{
    CKittVehicle* car = m_car.Kitt();
    CKittVehicle* kitt = m_car.Kitt();
    float speed = static_cast<float>(fabs(car->m_speed));
    float part = Unk0x004cbad0(speed * 3.6f / Absolute(car->m_high), 0.0f, 1.0f);
    if (m_speed.Has()) {
        m_speed->Show(part);
    }
    if (m_speedText.Has()) {
        m_speedText->SetText(DaviString::Format("%d", static_cast<int>(speed * 2.25f))); // LIKELY miles per hour, from the label "MPH"
        m_speedText->Refresh();
    }
    float damage = car->Damage();
    if (m_damage.Has()) {
        m_damage->Show(damage);
    }
    if (m_damageText.Has()) {
        // Quirks of the original: the last % has nothing after it, and no Refresh follows, unlike for the speed.
        m_damageText->SetText(DaviString::Format("%d %", static_cast<int>(damage * 100.0f)));
    }
    if (m_turbo.Has() && kitt) {
        bool can = kitt->Can(1);
        m_turboLabel->m_visible = can;
        m_turbo->m_visible = can;
        if (can) {
            m_turbo->Show(kitt->m_boostCharge);
        }
    }
    if (m_pursuit.Has() && kitt) {
        bool can = kitt->Can(0);
        m_pursuitLabel->m_visible = can;
        m_pursuit->m_visible = can;
        if (can) {
            m_pursuit->Show(kitt->m_pursuitLeft);
        }
    }
    if (m_steering.Has() && kitt) {
        // Found by trying: in one expression the compiler makes it 0.5 - 0.5 * x.
        float turned = kitt->m_steering * -0.5f;
        m_steering->Show(turned + 0.5f);
    }
    if (m_talker.Has() && kitt) {
        float open;
        if (kitt->m_talking) {
            open = rand() * (1.0f / 32767);
        }
        else {
            open = 0.0f;
        }
        m_talker->Show(open);
    }
    if (m_arrow.Has() && kitt) {
        if (kitt->m_targets->m_current >= 0) {
            // The arrow gets a new angle every half second, and turns to it in the next half (LIKELY seconds).
            if (m_turned >= g_unk0x0060e360) {
                CUnkPosition place = kitt->Node()->m_worldPlace;
                CUnkPosition goal = kitt->m_goal;
                CUnkPosition to = goal - place;
                double wanted = atan2(to.m_x, to.m_y);
                CUnkRotation turn = kitt->Node()->m_worldTurn;
                m_lastAngle = m_angle;
                m_angle = wanted - atan2(turn.m_entries[1], turn.m_entries[0]);
                if (m_angle > g_unk0x0065cca0) {
                    m_angle -= g_unk0x0065cca0 * 2.0f;
                }
                if (m_angle < -g_unk0x0065cca0) {
                    m_angle += g_unk0x0065cca0 * 2.0f;
                }
                m_turned -= g_unk0x0060e360;
            }
            float difference = m_angle - m_lastAngle;
            if (difference > g_unk0x0065cca0) {
                difference -= g_unk0x0065cca0 * 2.0f;
            }
            if (difference < -g_unk0x0065cca0) {
                difference += g_unk0x0065cca0 * 2.0f;
            }
            float angle = m_turned / g_unk0x0060e360 * difference + m_lastAngle;
            m_turned += p_info->Step();
            if (angle < 0.0f) {
                angle += g_unk0x0065cca0 * 2.0f;
            }
            float round = angle / (g_unk0x0065cca0 * 2.0f);
            m_arrow->Show(round);
            // From 0.3 to 0.7 of a whole turn, LIKELY when the target is behind the car, the arrow blinks.
            if (round >= 0.3f && round < 0.7f) {
                m_arrow->m_visible = (static_cast<int>(p_info->m_now * 9.0f) & 3) != 0;
                reinterpret_cast<CUnkFadedUser*>(this)->Unk0x0041d640(0.75f);
            }
            else {
                m_arrow->m_visible = true;
                reinterpret_cast<CUnkFadedUser*>(this)->Unk0x0041d640(0.75f);
            }
        }
        else {
            m_arrow->m_visible = false;
        }
    }
    if (m_nose.Has() && kitt) {
        if (kitt->m_mode == 1) {
            m_noseMoves = true;
            m_noseSpeed = 0.4f;
        }
        else if (kitt->m_mode == 4) {
            m_noseMoves = true;
            m_noseSpeed = -0.4f;
        }
        if (m_noseMoves) {
            // Without Show: found by trying, the number is then copied as the original does.
            reinterpret_cast<CUnkDialOwner*>(m_nose.operator->())->Unk0x00552ad0(m_noseAt);
            float at = p_info->Step() * m_noseSpeed + m_noseAt;
            m_noseAt = at;
            if (at < 0.0f || at > g_unk0x0060e420) {
                m_noseAt = Unk0x004cbad0(at, 0.0f, 1.0f);
                m_noseMoves = false;
            }
        }
    }
    if (m_objectiveText.Has() && kitt) {
        CKittBoardComputer* computer = car->m_computer;
        if (computer->TakeChanged()) {
            m_objective = DaviString("          ") + computer->m_objective;
        }
        if (m_untilScroll <= 0.0f) {
            m_scrolled++;
            m_untilScroll = 0.25f;
            if (m_scrolled >= m_objective.Length()) {
                m_scrolled = 0;
            }
            if (m_objective.Length() > 0) {
                // Ten letters, which go on with the beginning of the text after its end.
                int over = m_objective.Length() - m_scrolled - 10;
                if (over > 0) {
                    over = 0;
                }
                int length = over + 10;
                int rest = 10 - length;
                if (rest < 0) {
                    rest = 0;
                }
                DaviString shown = m_objective.Mid(m_scrolled, length) + m_objective.Mid(0, rest);
                m_objectiveText->SetText(shown);
                m_objectiveText->Refresh();
            }
        }
        m_untilScroll -= p_info->Step();
    }
}
