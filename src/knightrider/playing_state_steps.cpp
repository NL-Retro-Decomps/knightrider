// The steps of the playing state while the player is busy with the level, a pause or the debug menu. The class names
// CAppGameState.., CDaviGameState and CDebugInGameMenuState are the game's (from its RTTI); the other names are ours.
// CUnkEraHolder of playing_state_updates.cpp is the same object as CAppGameStatePlaying here.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS
#include "checked_list.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <stdlib.h>
#include <string.h>

// GLOBAL: KNIGHTRIDER 0x00633750
// ??_R0?AVCAppGameStatePause@@@8

// GLOBAL: KNIGHTRIDER 0x006337a0
// ??_R0?AVCDebugInGameMenuState@@@8

class CFixedProperty;

class CDaviGameState : public CDaviRC {
public:
    virtual ~CDaviGameState();

    // The two releases in place. The original uses these, the call of CDaviRC::Release and the destructor below.
    void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    void DropHere()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    char m_unk0x08[0x14 - 8];
    bool m_finished; // 0x14
};

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr() {}
    ~CDaviRCPtr();

    void* m_object;
};

// The copies of a state pointer, each with another way to release it.
class CUnkStateReleased : public CDaviRCPtr<CDaviGameState> {
public:
    CUnkStateReleased(const CDaviRCPtr<CDaviGameState>& p_other) : CDaviRCPtr<CDaviGameState>(p_other) {}
    ~CUnkStateReleased()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    CDaviGameState* operator->() const { return m_object; }
    CDaviGameState* Get() const { return m_object; }
};

class CUnkStateDropped : public CDaviRCPtr<CDaviGameState> {
public:
    CUnkStateDropped(const CDaviRCPtr<CDaviGameState>& p_other) : CDaviRCPtr<CDaviGameState>(p_other) {}
    ~CUnkStateDropped()
    {
        if (m_object) {
            m_object->Drop();
        }
    }
    CDaviGameState* Get() const { return m_object; }
};

class CUnkStateKept {
public:
    // Forced: the compiler no longer puts the third and fourth of these in place by itself.
    __forceinline CUnkStateKept(const CDaviRCPtr<CDaviGameState>& p_other)
    {
        CDaviRCPtr<CDaviGameState>* state = reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(&m_state);
        state->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(p_other);
    }
    CDaviGameState* Get() const { return static_cast<CDaviGameState*>(m_state.m_object); }

    CDaviRCPtr<CFixedProperty> m_state;
};

class CUnkTargetKept {
public:
    CUnkTargetKept(CDaviGameState* p_target) : m_target(p_target)
    {
        if (m_target) {
            m_target->AddRef();
        }
    }
    ~CUnkTargetKept()
    {
        if (m_target) {
            m_target->DropHere();
        }
    }
    CDaviGameState* Get() const { return m_target; }

    CDaviGameState* m_target;
};

// What the getter of the state gives back, with two of the releases.
class CUnkGotReleased {
public:
    CUnkGotReleased(const CUnkGotReleased& p_other);
    ~CUnkGotReleased()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    CDaviGameState* Get() const { return m_object; }

    CDaviGameState* m_object;
};

class CUnkGotKept : public CDaviRCPtr<CFixedProperty> {
public:
    CDaviGameState* Get() const { return static_cast<CDaviGameState*>(m_object); }
};

class CLeaf0x0040bd90 {
public:
    CDaviRCPtr<CDaviRC> Unk0x0040bd90() const; // leaf_getters_100b.cpp
};

// The same function twice: only the release of the copy that it gives back differs.
typedef CUnkGotReleased (CLeaf0x0040bd90::*CUnkGetReleased)() const;
typedef CUnkGotKept (CLeaf0x0040bd90::*CUnkGetKept)() const;

struct CUnkPlaySetup {
    char m_unk0x00[0xa0];
    int m_outcome; // 0xa0
};

class CUnkPlayApplication {
public:
    char m_unk0x00[0x3ac];
    CUnkPlaySetup* m_setup; // 0x3ac
    char m_unk0x3b0[0x3f8 - 0x3b0];
    short m_unk0x3f8; // 0x3f8
};

// The time and the application; LIKELY the second number is how long the step takes.
struct CUnkPlayPoint {
    CUnkPlayPoint(const CUnkPlayPoint& p_other) : m_x(p_other.X()), m_y(p_other.Y()),
        m_application(p_other.m_application)
    {
    }
    float X() const { return m_x; }
    float Y() const { return m_y; }

    float m_x;
    float m_y;
    CUnkPlayApplication* m_application; // 0x08
};

// The same constructor for three numbers; the linker folded the two into one.
struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // tiny_methods.cpp

    float m_a;
    float m_b;
    float m_c;
};

class CUnkWireProperty {
public:
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
};

class CUnkWireOwner {
public:
    void Unk0x0048a200(); // lazy_properties.cpp: switches the drawing of lines only

    bool IsWire() const { return m_wire && (m_wire->m_flags & 1); }
    void SetWire(bool p_wire)
    {
        if (IsWire() != p_wire) {
            Unk0x0048a200();
        }
    }

    char m_unk0x00[0x20];
    CUnkWireProperty* m_wire; // 0x20
};

struct CUnkBatchRenderer {
    char m_unk0x00[0x2c];
    bool* m_batches; // 0x2c
};

struct CUnkBatchOwner {
    char m_unk0x00[0x14];
    CUnkBatchRenderer* m_renderer; // 0x14
};

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp
};

DaviString Unk0x0040c190(); // fixed_texts.cpp

struct CUnkPlayHit;
struct CUnkFrame;

class CUnkPlayTriggers {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Unk0x0c(void* p_hit);
    virtual void Unk0x10(CUnkPlayHit* p_hit, int p_unk);

    void* Sequences() { return reinterpret_cast<CUnk0x004b5270*>(this)->Unk0x004b5270(Unk0x0040c190()); }

    char m_unk0x04[0x60 - 4];
    CUnkWireOwner* m_world;  // 0x60
    CUnkBatchOwner* m_batch; // 0x64
};

struct CUnkSoundHandle {
    int m_sound;

    CUnkSoundHandle() {}
    CUnkSoundHandle(const CUnkSoundHandle& p_other) : m_sound(p_other.m_sound) {}
};

class CAppGameStateGame : public CDaviGameState {
public:
    char m_unk0x18[0x2c - 0x18];
    CUnkPlayTriggers* m_triggers; // 0x2c
    char m_unk0x30[0x40 - 0x30];
    CUnkSoundHandle m_music; // 0x40
};

class CAppGameStatePause : public CDaviGameState {
public:
    char m_unk0x18[0x34 - 0x18];
    int m_left; // 0x34: LIKELY that the player left the mission
};

class CUnkDebugOptions;

class CDebugInGameMenuState : public CDaviGameState {
public:
    char m_unk0x18[0x11c - 0x18];
    CUnkDebugOptions* m_options; // 0x11c
};

class CAppGameStatePlaying;

struct CUnkPlayHit {
    CUnkPlayHit(const CUnkPlayPoint& p_point, CUnkPlayTriggers* p_triggers, CAppGameStatePlaying* p_state) :
        m_point(p_point), m_triggers(p_triggers), m_state(p_state)
    {
    }

    CUnkPlayPoint m_point; // 0x00
    CUnkPlayTriggers* m_triggers; // 0x0c
    CAppGameStatePlaying* m_state; // 0x10
};

// The same, made with the constructor that is called.
struct CUnkPlayStart {
    CUnkPlayStart(const CUnkPlayPoint& p_point, CUnkPlayTriggers* p_triggers, CAppGameStatePlaying* p_state) :
        m_point(p_point.X(), p_point.Y(), reinterpret_cast<const CUnkThree&>(p_point).m_c), m_triggers(p_triggers),
        m_state(p_state)
    {
    }

    CUnkThree m_point; // 0x00
    CUnkPlayTriggers* m_triggers; // 0x0c
    CAppGameStatePlaying* m_state; // 0x10
};

class CUnkStateTarget {
public:
    void Unk0x0041de70(void* p_unk); // leaf_getters_50f.cpp
};

class CMemoryCardTarget {
public:
    void Unk0x004be9a0(int p_unk0, int p_unk1); // small_methods2.cpp
};

struct CUnkGaugeEvent;

class CUnkRace {
public:
    void Unk0x00415490(const CUnkGaugeEvent* p_event); // race_reset.cpp
};

struct CUnkStartRequest;

class CUnkGameStarter {
public:
    void Unk0x00415ca0(CUnkStartRequest* p_request); // game_start_state.cpp
};

class CUnkEraHolder {
public:
    void Unk0x00415d70(const CUnkPlayPoint& p_point); // playing_state_updates.cpp
    void Unk0x00416530(const CUnkPlayPoint& p_point);
};

class CUnkSequenceSet {
public:
    void Unk0x00431ac0(CUnkFrame* p_frame); // row_growth_and_walks.cpp
};

class CUnk0x00421e70 {
public:
    void* Unk0x00421e70(void* p_unk); // method_forwards2.cpp
};

class CLeaf0x00421e00 {
public:
    int Unk0x00421e10(); // tiny_forwards.cpp
};

// An option of the debug menu. Its value is the index of its current text in its list of texts, -1 when it is not
// there (0x00421dc0).
class CUnkDebugOption {
public:
    int Value() { return reinterpret_cast<CLeaf0x00421e00*>(this)->Unk0x00421e10(); }

    char m_unk0x00[0x20];
    bool m_pressed; // 0x20
};

class CUnkDebugOptions {
public:
    CUnkDebugOption* Option(const DaviString& p_name)
    {
        return static_cast<CUnkDebugOption*>(
            reinterpret_cast<CUnk0x00421e70*>(this)->Unk0x00421e70(const_cast<DaviString*>(&p_name)));
    }
};

class CAppGameStateSubmission : public CDaviGameState {
public:
    CAppGameStateSubmission(int p_unk); // game_state_constructors.cpp

    char m_unk0x18[0x48 - 0x18];
};

class CUnkFormSound {
public:
    void Unk0x004d3680(bool p_unk); // leaf_methods_two.cpp
};

class CUnk0x004d2870 {
public:
    CUnkSoundHandle Unk0x004d2be0(const DaviString& p_name); // sound_bank_users.cpp

    char m_unk0x00[0x1c];
    CheckedList<CUnkFormSound*> m_sounds; // 0x1c
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

// The pointer to the state of a part of the mission.
struct CUnkSubmissionRef {
    void operator=(CAppGameStateSubmission* p_state)
    {
        if (p_state) {
            p_state->AddRef();
        }
        if (m_state) {
            m_state->DropHere();
        }
        m_state = p_state;
    }

    CAppGameStateSubmission* m_state;
};

class CAppGameStatePlaying {
public:
    void Unk0x00415f60(const CUnkPlayPoint& p_point);
    void Unk0x004161b0(const CUnkPlayPoint& p_point);
    void Unk0x00416690(const CUnkPlayPoint& p_point, int p_unk);
    void Unk0x004167e0(const CUnkPlayPoint& p_point);

    CUnkTargetKept TargetKept() const { return CUnkTargetKept(m_target.m_object); }

    // The game, looked up the first time. The same function five times, each time with another way to release the copy.
    CAppGameStateGame* Game()
    {
        if (!m_game) {
            CUnkStateKept state(m_state);
            m_game = dynamic_cast<CAppGameStateGame*>(state.Get());
        }
        return m_game;
    }
    CAppGameStateGame* GameReleased()
    {
        if (!m_game) {
            CUnkStateReleased state(m_state);
            m_game = dynamic_cast<CAppGameStateGame*>(state.Get());
        }
        return m_game;
    }
    CAppGameStateGame* GameDropped()
    {
        if (!m_game) {
            CUnkStateDropped state(m_state);
            m_game = dynamic_cast<CAppGameStateGame*>(state.Get());
        }
        return m_game;
    }
    CAppGameStateGame* GameGot()
    {
        if (!m_game) {
            m_game = dynamic_cast<CAppGameStateGame*>(
                (reinterpret_cast<CLeaf0x0040bd90*>(this)->*reinterpret_cast<CUnkGetReleased>(
                    &CLeaf0x0040bd90::Unk0x0040bd90))().Get());
        }
        return m_game;
    }
    CAppGameStateGame* GameGotKept()
    {
        if (!m_game) {
            m_game = dynamic_cast<CAppGameStateGame*>(
                (reinterpret_cast<CLeaf0x0040bd90*>(this)->*reinterpret_cast<CUnkGetKept>(
                    &CLeaf0x0040bd90::Unk0x0040bd90))().Get());
        }
        return m_game;
    }

    void Start(const CUnkPlayPoint& p_point)
    {
        reinterpret_cast<CUnkGameStarter*>(this)->Unk0x00415ca0(
            reinterpret_cast<CUnkStartRequest*>(const_cast<CUnkPlayPoint*>(&p_point)));
    }

    char m_unk0x00[8];
    CDaviRCPtr<CDaviGameState> m_state;  // 0x08
    CDaviRCPtr<CDaviGameState> m_target; // 0x0c
    int m_stage;                         // 0x10
    bool m_finished;                     // 0x14
    char m_unk0x15[0x30 - 0x15];
    CAppGameStateGame* m_game;      // 0x30
    CUnkSubmissionRef m_submission; // 0x34
};

// When the state below this one is done and it was a pause, that resets the race. LIKELY the player left the mission
// when its member at 0x34 is set: then this sets the outcome to 2, runs the sequences that 0x004b5270 finds and marks
// this state as finished too.
// Both ways go on with the start of the game.
// FUNCTION: KNIGHTRIDER 0x00415f60
void CAppGameStatePlaying::Unk0x00415f60(const CUnkPlayPoint& p_point)
{
    reinterpret_cast<CUnkStateTarget*>(CUnkStateReleased(m_target).Get())->Unk0x0041de70(
        const_cast<CUnkPlayPoint*>(&p_point));
    bool finished = CUnkStateReleased(m_target)->m_finished;
    if (finished) {
        CAppGameStatePause* pause = dynamic_cast<CAppGameStatePause*>(CUnkStateReleased(m_target).Get());
        if (pause) {
            reinterpret_cast<CUnkRace*>(pause)->Unk0x00415490(reinterpret_cast<const CUnkGaugeEvent*>(&p_point));
            if (!pause->m_left) {
                Start(p_point);
            }
            else {
                p_point.m_application->m_setup->m_outcome = 2;
                CUnkPlayTriggers* triggers = Game()->m_triggers;
                void* sequences = triggers->Sequences();
                CUnkPlayStart start(p_point, Game()->m_triggers, this);
                static_cast<CUnkSequenceSet*>(sequences)->Unk0x00431ac0(reinterpret_cast<CUnkFrame*>(&start));
                Start(p_point);
                m_finished = true;
            }
        }
        else {
            Start(p_point);
        }
    }
    CUnkPlayStart hit(p_point, GameGot()->m_triggers, this);
    GameGotKept()->m_triggers->Unk0x0c(&hit);
}

// Does what was chosen in the debug menu, when that is done. "Test crash" is meant to crash the game: 1 and 2
// fill ten million bytes, from address zero or from this object on. 3 only writes inside a block of its own.
// FUNCTION: KNIGHTRIDER 0x004161b0
void CAppGameStatePlaying::Unk0x004161b0(const CUnkPlayPoint& p_point)
{
    CDebugInGameMenuState* menu = dynamic_cast<CDebugInGameMenuState*>(CUnkStateDropped(m_target).Get());
    reinterpret_cast<CUnkStateTarget*>(menu)->Unk0x0041de70(const_cast<CUnkPlayPoint*>(&p_point));
    if (menu->m_finished) {
        CUnkPlayApplication* application = p_point.m_application;
        CUnkDebugOptions* options = menu->m_options;
        bool batches = options->Option("Batches")->Value() == 1;
        *Game()->m_triggers->m_batch->m_renderer->m_batches = batches;
        bool wire = options->Option("Wireframe")->Value() == 1;
        if (Game()->m_triggers->m_world->IsWire() != wire) {
            Game()->m_triggers->m_world->SetWire(wire);
        }
        switch (options->Option("Test crash")->Value()) {
        case 3: {
            char* memory = static_cast<char*>(malloc(0x68));
            for (int i = 0; i < 100; i++) {
                *reinterpret_cast<int*>(memory + i) = 2813298;
            }
            free(memory);
            break;
        }
        case 2:
            memset(this, -1, 10000000);
            break;
        case 1:
            memset(0, -1, 10000000);
            break;
        }
        bool screenShot = options->Option("ScreenShot")->m_pressed;
        if (screenShot) {
            application->m_unk0x3f8 = 3;
        }
        Start(p_point);
    }
    CUnkPlayHit hit(p_point, GameDropped()->m_triggers, this);
    GameDropped()->m_triggers->Unk0x0c(&hit);
}

// Hands a call on to the level, or to the state below this one. By default that state is used after the copy of its
// pointer was released, as in the original.
// FUNCTION: KNIGHTRIDER 0x00416690
void CAppGameStatePlaying::Unk0x00416690(const CUnkPlayPoint& p_point, int p_unk)
{
    switch (m_stage) {
    default: {
        CDaviGameState* target = TargetKept().Get();
        if (target) {
            reinterpret_cast<CMemoryCardTarget*>(target)->Unk0x004be9a0(reinterpret_cast<int>(&p_point), p_unk);
        }
        break;
    }
    case 4:
        reinterpret_cast<CMemoryCardTarget*>(TargetKept().Get())->Unk0x004be9a0(reinterpret_cast<int>(&p_point), p_unk);
        break;
    case 2: {
        CUnkPlayHit hit(p_point, Game()->m_triggers, this);
        Game()->m_triggers->Unk0x10(&hit, p_unk);
        break;
    }
    }
}

// The step of each stage. The first one makes the state of the submission and starts the music of the track.
// FUNCTION: KNIGHTRIDER 0x004167e0
void CAppGameStatePlaying::Unk0x004167e0(const CUnkPlayPoint& p_point)
{
    switch (m_stage) {
    case 1: {
        m_submission = new CAppGameStateSubmission(reinterpret_cast<int>(GameReleased()));
        CUnkSoundHandle& music = GameReleased()->m_music;
        music = g_unk0x0065b5f4->Unk0x004d2be0("TrackMusic");
        // The reference to a copy was found by searching; without it the number comes in another register.
        int index = music.m_sound;
        const int& played = index;
        g_unk0x0065b5f4->m_sounds[played]->Unk0x004d3680(1);
        Start(p_point);
        break;
    }
    case 2:
        reinterpret_cast<CUnkEraHolder*>(this)->Unk0x00415d70(p_point);
        break;
    case 3:
        Unk0x00415f60(p_point);
        break;
    case 6:
        Unk0x004161b0(p_point);
        break;
    case 4:
        reinterpret_cast<CUnkEraHolder*>(this)->Unk0x00416530(p_point);
        break;
    }
}
