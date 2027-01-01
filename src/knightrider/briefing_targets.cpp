// The fifth step of the briefing: it gives KITT the targets of this part of the mission. CAppTargetTracker, its CTarget and
// CGOTarget are the game's names (from its RTTI). Which other names are the game's is in briefing_state.h.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS

#include "briefing_state.h"
#include "davi_sorted_array.h"

class CUnk0x004ddfc0 {
public:
    CUnk0x004ddfc0(); // davi_language.cpp

    const DaviString& Unk0x004de250(int p_number); // davi_language.cpp: the text of that number

    char m_unk0x00[0x1c];
};

extern CUnk0x004ddfc0* g_unk0x0065b624; // small_calls.cpp

static __forceinline CUnk0x004ddfc0* Texts()
{
    if (!g_unk0x0065b624) {
        g_unk0x0065b624 = new CUnk0x004ddfc0;
    }
    return g_unk0x0065b624;
}

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

class CUnkScriptDisplay {
public:
    void Unk0x00435a20(float p_first, float p_second, int p_third); // mission_compiler.cpp
};

class CUnk0x00435a60 {
public:
    void Unk0x00435a60(int p_unk); // trivial_methods.cpp
};

class CLeaf0x00436cf0 {
public:
    void Unk0x00436cf0(); // leaf_getters_100.cpp
};

class CLeaf0x00436d10 {
public:
    void Unk0x00436d10(); // leaf_getters_100.cpp
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

// As in target_collecting.cpp.
// GLOBAL: KNIGHTRIDER 0x006330f0
// ??_R0?AVCGOTarget@@@8
class CGOTarget : public CDaviGameObject {
public:
    char m_unk0x04[0xcc - 0x04];
    void* m_marker; // 0xcc
};

struct CUnkTargetCandidate {
    int m_unk0x00[2];
    CDaviGameObject* m_target; // 0x08
};

class CDaviIniRawTextEntry;

// Only declared here: ini_file_system.cpp has the search.
template <>
class DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString> {
public:
    int Search(const DaviString& p_key, bool& p_found) const;

    int IndexOf(const DaviString& p_key) const
    {
        bool found;
        int index = Search(p_key, found);
        return found ? index : -1;
    }
};

typedef DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString> CUnkCandidates;

// The targets that the level has, sorted by name.
struct CUnkTargetLevel {
    bool Find(const DaviString& p_name, CDaviGameObject*& p_target) const
    {
        const CUnkCandidates* row = reinterpret_cast<const CUnkCandidates*>(&m_candidates);
        int index = row->IndexOf(p_name);
        if (index >= 0) {
            p_target = m_candidates[index]->m_target;
            return true;
        }
        return false;
    }

    char m_unk0x00[0xb4];
    CUnkTargetCandidate** m_candidates; // 0xb4
};

class CAppTargetTracker {
public:
    class CTarget : public CDaviRC {
    public:
        CTarget(int p_unk0x08, int p_unk0x0c, int p_unk0x18, const DaviString& p_unk0x10, const DaviString& p_unk0x14,
                const DaviString& p_unk0x1c); // member_destructors_two.cpp

        int m_unk0x08;
        void* m_marker; // 0x0c
        DaviString m_unk0x10;
        DaviString m_unk0x14;
        int m_unk0x18;
        DaviString m_unk0x1c;
        int m_unk0x20;
        bool m_unk0x24;
        bool m_active; // 0x25
        bool m_unk0x26;
    };
};

// A pointer to a target, released with a call of 0x0043b940.
struct CUnkTargetHeld {
    CUnkTargetHeld(CAppTargetTracker::CTarget* p_target)
    {
        *reinterpret_cast<CAppTargetTracker::CTarget**>(this) = p_target;
        if (p_target) {
            p_target->AddRef();
        }
    }

    CUnkPointerByCall m_target; // 0x00
};

class CUnkAddItemA;

template <>
class DaviArray<CDaviRCPtr<CUnkAddItemA> > {
public:
    void Add(const CDaviRCPtr<CUnkAddItemA>& p_item); // davi_array_adds.cpp
};

// As in kitt_target_choosing.cpp, which has the same Advance().
class CUnkScriptTargets {
public:
    __forceinline void HideMarker()
    {
        if (m_current >= 0 && m_current < m_items.Count() && m_items[m_current]->m_marker) {
            reinterpret_cast<CLeaf0x00436d10*>(m_items[m_current]->m_marker)->Unk0x00436d10();
        }
    }

    // Goes on to the next active target, if there is one.
    __forceinline void Advance()
    {
        if (m_items.Count()) {
            HideMarker();
            for (unsigned int tried = 0; tried < m_items.Count(); tried++) {
                m_current++;
                if (m_current < 0 || m_current >= m_items.Count()) {
                    m_current = 0;
                }
                if (m_items[m_current]->m_active) {
                    if (m_items[m_current]->m_marker) {
                        reinterpret_cast<CLeaf0x00436cf0*>(m_items[m_current]->m_marker)->Unk0x00436cf0();
                    }
                    return;
                }
            }
            m_current = -1;
        }
    }

    void Add(CDaviGameObject* p_object, void* p_marker, int p_kind, const DaviString& p_name, const DaviString& p_text,
             const DaviString& p_path)
    {
        CUnkTargetHeld target(new CAppTargetTracker::CTarget(
            reinterpret_cast<int>(p_object), reinterpret_cast<int>(p_marker), p_kind, p_name, p_text, p_path));
        reinterpret_cast<DaviArray<CDaviRCPtr<CUnkAddItemA> >&>(m_items).Add(
            reinterpret_cast<const CDaviRCPtr<CUnkAddItemA>&>(target));
    }

    char m_unk0x00[0x08];
    DaviArray<CAppTargetTracker::CTarget*> m_items; // 0x08
    int m_current;                                  // 0x14
};

// A row of the table of targets.
struct CUnkTargetRow {
    char m_unk0x00[0x18];
    CUnk0x0043fcc0* m_name;  // 0x18: of the target in the level
    CUnk0x00530cd0* m_kind;  // 0x1c: the third argument of CTarget
    CUnk0x0043fcc0* m_file;  // 0x20: in the folder "nif"
    char m_unk0x24[0x28 - 0x24];
    CUnk0x00530cd0* m_text; // 0x28: the number of its text
};

struct CUnkVehicleRef {
    int m_unk0x00[2];
    CVehicle* m_vehicle; // 0x08
};

struct CUnkVehicleLink {
    CVehicle* Get() const { return !m_ref ? 0 : m_ref->m_vehicle; }

    CUnkVehicleRef* m_ref; // 0x00
};

// A vehicle that the mission made, with the number of its row.
struct CUnkMadeVehicle {
    int m_row;             // 0x00
    CUnkVehicleLink m_link; // 0x04
};

// The state that holds this one. Forced: without it the compiler calls the destructor.
struct CUnkParentReleased {
    CUnkParentReleased(const CDaviRCPtr<CDaviGameState>& p_other)
    {
        CDaviRCPtr<CDaviGameState>* state = reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this);
        state->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(p_other);
    }
    __forceinline ~CUnkParentReleased()
    {
        if (m_object) {
            reinterpret_cast<CUnkReleased*>(m_object)->ReleaseByDeleteThis();
        }
    }
    CDaviGameState* Get() const { return m_object; }

    CDaviGameState* m_object; // 0x00
};

// Which vehicle of the mission is the target of that place in the part, or -1.
static inline int VehicleOf(
    const DaviArray<CUnkMadeVehicle>& p_vehicles, CUnkTables* p_tables, CUnkPartRow* p_part, int p_target)
{
    for (int i = 0; i < p_vehicles.Count(); i++) {
        CFixedPropIntList* targets = p_part->m_targets;
        CUnkPartVehicleRow* vehicle = static_cast<CUnkPartVehicleRow*>(
            CUnkRowOf<CDaviRCPtr<CUnkMissionData> >::Get(p_tables->m_vehicles, p_vehicles[i].m_row));
        int number = vehicle->m_target->Unk0x00530cd0();
        if (targets->Unk0x0043f280(p_target) == number) {
            return i;
        }
    }
    return -1;
}

// Gives KITT the targets of the part: those that the level has by name, and else the vehicle of the mission with that
// number. Then the vehicles may drive, and the sixth step follows. Without a CKittVehicle the original goes wrong near the
// end: there it uses the pointer without looking whether there is one.
// An effective match: after the loop two variables are read back from the stack in the other order.
// FUNCTION: KNIGHTRIDER 0x0040c9d0
void CAppGameStateBriefing::Unk0x0040c9d0(CUnkPlayStep* p_step)
{
    CVehicle* vehicle = m_game->m_vehicle;
    CKittVehicle* kitt = dynamic_cast<CKittVehicle*>(vehicle);
    CUnkTables* tables = Tables(p_step);
    CAppGameStateSubmission* submission = dynamic_cast<CAppGameStateSubmission*>(CUnkParentReleased(m_parent).Get());
    int part = submission->m_part;
    CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
        CUnkRowOf<CUnkPointerByCall>::Get(tables->m_missions, submission->PlayingWithCalls()->m_mission));
    CUnkPartRow* row = static_cast<CUnkPartRow*>(
        CUnkRowOf<CUnkPointerByCall>::Get(tables->m_parts, mission->m_parts->Unk0x0043f280(part)));
    int count = row->m_targets->Unk0x00556ea0();
    if (kitt) {
        CUnkScriptTargets* tracker = reinterpret_cast<CUnkScriptTargets*>(kitt->m_shown);
        for (int i = 0; i < count; i++) {
            CFixedPropIntList* list = row->m_targets;
            CUnkTargetRow* target = static_cast<CUnkTargetRow*>(CUnkRowOf<CDaviRCPtr<CUnkMissionData> >::Get(tables->m_targets, list->Unk0x0043f280(i)));
            const DaviString& name = *static_cast<DaviString*>(target->m_name->Unk0x0043fcc0());
            CUnk0x00530cd0* number = target->m_text;
            const DaviString& text = Texts()->Unk0x004de250(number->Unk0x00530cd0());
            int kind = target->m_kind->Unk0x00530cd0();
            const DaviString& file = *static_cast<DaviString*>(target->m_file->Unk0x0043fcc0());
            CDaviGameObject* object = 0;
            bool found = reinterpret_cast<CUnkTargetLevel*>(m_game->m_triggers)->Find(name, object);
            DaviArray<CUnkMadeVehicle>& vehicles = reinterpret_cast<DaviArray<CUnkMadeVehicle>&>(m_game->m_vehicles);
            int index;
            if (!found) {
                index = VehicleOf(vehicles, tables, row, i);
            }
            if (found) {
                void* marker = 0;
                CGOTarget* placed = dynamic_cast<CGOTarget*>(object);
                if (placed) {
                    marker = placed->m_marker;
                }
                DaviString folder("nif");
                CUnkPlayApp* app = p_step->m_app;
                tracker->Add(object, marker, kind, name, text,
                             reinterpret_cast<CUnk0x004844c0*>(app)->Unk0x004844c0(file, folder));
            }
            else if (index >= 0) {
                DaviString folder("nif");
                CUnkPlayApp* app = p_step->m_app;
                CUnkVehicleLink& link = vehicles[index].m_link;
                tracker->Add(reinterpret_cast<CDaviGameObject*>(link.Get()), 0, kind, name, text,
                             reinterpret_cast<CUnk0x004844c0*>(app)->Unk0x004844c0(file, folder));
            }
        }
        tracker->Advance();
    }
    Unk0x0040d820(p_step, false);
    kitt->m_display->Unk0x00435a20(1.0f, 0.0f, 20);
    reinterpret_cast<CUnk0x00435a60*>(kitt->m_display)->Unk0x00435a60(0);
    Unk0x0040ce70(p_step);
}
