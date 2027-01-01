// Where KITT has to go to reach the target that is chosen: along the chunks of the road when the target is far, straight to
// it when it is near. CKittVehicle, CDaviRaceChunk and CDaviRaceChunkSystem are the game's names (from its RTTI), the others
// are ours. CONFIRMED: 0x00430930 is a method of CKittVehicle: 0x0042d7f0, slot 1 of its vtable (0x0060f680), calls it with
// its own this pointer. That the row is the chunk system is STRONGLY SUPPORTED: it hangs at 0x14 of what is at 0x64 of the
// level, as in chunk_number_of_target.cpp, has its chunks at 0x08 as in chunk_system_end.cpp, and the game's own names for
// the settings that are used with it (0x508 and 0x510) speak of chunks.

#include <math.h>
#include <stdlib.h>

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator+(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkTriple3 operator*(float p_scale) const { return CUnkTriple3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }
    float Dot(const CUnkTriple3& p_other) const { return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z; }
    float Length() const { return static_cast<float>(sqrt(m_x * m_x + m_y * m_y + m_z * m_z)); }
    double LengthHere() const { return sqrt(m_x * m_x + m_y * m_y + m_z * m_z); }
    void Normalize()
    {
        float length = Length();
        if (length > 0.000001f) {
            float scale = g_unk0x0060e420 / length;
            m_x *= scale;
            m_y *= scale;
            m_z *= scale;
        }
        else {
            m_x = 0.0f;
            m_y = 0.0f;
            m_z = 0.0f;
        }
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

class CDaviRaceChunk {
public:
    int m_unk0x00;
    int m_index;         // 0x04
    CUnkTriple3 m_point; // 0x08
};

class CDaviRaceChunkSystem {
public:
    bool Has(int p_index) const { return p_index < m_count && m_chunks[p_index]; }
    CDaviRaceChunk* At(int p_index) const { return m_chunks[p_index]; }

    char m_unk0x00[0x08];
    CDaviRaceChunk** m_chunks; // 0x08
    int m_count;               // 0x0c
};

struct CUnkChunkVisuals {
    char m_unk0x00[0x14];
    CDaviRaceChunkSystem* m_system; // 0x14
};

struct CUnkGuidedLevel {
    char m_unk0x00[0x64];
    CUnkChunkVisuals* m_vizMgr; // 0x64
};

struct CUnkGuidedStep {
    char m_unk0x00[0x0c];
    CUnkGuidedLevel* m_level; // 0x0c
};

struct CUnkPlacedNode {
    char m_unk0x00[0x84];
    CUnkTriple3 m_worldPlace; // 0x84
};

struct CUnkScriptSceneObject {
    CUnkPlacedNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_hasNode;         // 0x94
    CUnkPlacedNode* m_node; // 0x98
};

struct CUnkScriptTarget {
    char m_unk0x00[0x08];
    CUnkScriptSceneObject* m_object; // 0x08
};

// As in mission_compiler.cpp; in kitt_target_choosing.cpp the items and the count are a DaviArray.
class CUnkScriptTargets {
public:
    char m_unk0x00[0x08];
    CUnkScriptTarget** m_items; // 0x08
    unsigned int m_count;       // 0x0c
    char m_unk0x10[0x14 - 0x10];
    int m_current; // 0x14
};

// How a target is searched. The script command "set_target_search_method" (0x00438810, mission_compiler.cpp) sets it, with
// the texts "closest", "prefer forward" and "prefer backward".
enum TargetSearch {
    TargetSearch_Closest = 0,
    TargetSearch_PreferForward = 1,
    TargetSearch_PreferBackward = 2
};

class CKittVehicle {
public:
    void Unk0x00430930(CUnkGuidedStep* p_step);
    const float* Unk0x00430de0(const CDaviRaceChunk* p_chunk);          // leaf_methods_nine.cpp
    CDaviRaceChunk* Unk0x00430e10(CDaviRaceChunkSystem* p_system, const float* p_point, int* p_index);

    const CUnkTriple3& PointOf(const CDaviRaceChunk* p_chunk)
    {
        return *reinterpret_cast<const CUnkTriple3*>(Unk0x00430de0(p_chunk));
    }
    CDaviRaceChunk* Closest(CDaviRaceChunkSystem* p_system, const CUnkTriple3& p_point, int* p_index)
    {
        return Unk0x00430e10(p_system, &p_point.m_x, p_index);
    }
    CUnkPlacedNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_hasNode;         // 0x94
    CUnkPlacedNode* m_node; // 0x98
    char m_unk0x9c[0x400 - 0x9c];
    int m_search;     // 0x400: TargetSearch
    bool m_alongRoad; // 0x404
    float m_distance; // 0x408: to the target
    char m_unk0x40c[0x498 - 0x40c];
    CUnkScriptTargets* m_targets; // 0x498
    char m_unk0x49c[0x4fc - 0x49c];
    CUnkTriple3 m_goal; // 0x4fc

    // 0x0042c690 reads these from section "HUD_TargetView" of the settings; the spelling is the game's.
    float m_roadSteps; // 0x508: "ChunkIndexDistanceTreshold" (10), from so many chunks on the road is followed
    float m_nearChunk; // 0x50c: "RoadDistanceTreshold" (250), how close to its chunk the vehicle goes for a next one
    int m_stepsAhead;  // 0x510: "NrOfChunksToLookFurther" (5), how many chunks that one is further

    char m_unk0x514[0x588 - 0x514];
    int m_ownChunk;    // 0x588
    int m_targetChunk; // 0x58c
};

// Does not match yet: the original keeps ownChunk and apart in ebp and difference in edi, here it is the other way round;
// count and steps have each other's place on the stack, and the original loads count again from there in the first
// switch. The control flow and the constants are the same. Other orders of the locals, abs without the local apart and
// helpers that take the count by reference did not bring it closer. The ring test as a method of the row gives the two
// places on the stack, but then its calculation makes calls, where the original has it inline. LengthHere and the local
// current were found by trying variants.
// FUNCTION: KNIGHTRIDER 0x00430930
void CKittVehicle::Unk0x00430930(CUnkGuidedStep* p_step)
{
    int current = m_targets->m_current;
    if (current < 0) {
        return;
    }
    CDaviRaceChunkSystem* system = p_step->m_level->m_vizMgr->m_system;
    CUnkTriple3 own = Node()->m_worldPlace;
    CUnkTriple3 target = m_targets->m_items[current]->m_object->Node()->m_worldPlace;
    CDaviRaceChunk* ownChunk = Closest(system, own, &m_ownChunk);
    CDaviRaceChunk* targetChunk = Closest(system, target, &m_targetChunk);
    int difference = targetChunk->m_index - ownChunk->m_index;
    int count = system->m_count;
    int apart = abs(difference);
    int steps = apart;

    // The road is a ring when its last chunk is close to its first.
    bool ring = (system->At(0)->m_point - system->At(count - 1)->m_point).Length() < 1000.0f;
    if (ring) {
        switch (m_search) {
        case TargetSearch_PreferBackward:
            if (difference > 0) {
                steps = count - difference;
            }
            break;
        case TargetSearch_PreferForward:
            if (difference < 0) {
                steps = difference + count;
            }
            break;
        case TargetSearch_Closest:
            if (apart > count >> 1) {
                steps = count - apart;
            }
            break;
        }
    }

    float length = static_cast<float>(steps);
    if (length >= m_roadSteps) {
        int direction = 0;
        switch (m_search) {
        case TargetSearch_PreferBackward:
            direction = -1;
            break;
        case TargetSearch_PreferForward:
            direction = 1;
            break;
        case TargetSearch_Closest:
            direction = difference >= 0 ? 1 : -1;
            if (ring && apart >= count >> 1) {
                direction = -direction;
            }
            break;
        }

        CUnkTriple3 point = PointOf(ownChunk);
        if ((own - point).Length() > m_nearChunk) {
            // Back to the road first: to the place closest to the vehicle on the line to the chunk beside this one.
            // A quirk of the original (0x00430b6e-0x00430b98): an index below zero is not refused, and without a chunk on
            // either side beside stays -1, so that the place before the first chunk is read.
            int beside = -1;
            if (system->Has(ownChunk->m_index + 1)) {
                beside = ownChunk->m_index + 1;
            }
            else if (system->Has(ownChunk->m_index - 1)) {
                beside = ownChunk->m_index - 1;
            }
            CUnkTriple3 other = PointOf(system->At(beside));
            CUnkTriple3 line = other - point;
            line.Normalize();
            m_goal = line * line.Dot(own - point) + point;
        }
        else {
            int index = m_stepsAhead * direction + ownChunk->m_index;
            if (ring) {
                if (index < 0) {
                    index += count;
                }
                index %= count;
            }
            else {
                if (index < 0) {
                    index = 0;
                }
                if (index >= count) {
                    index = count - 1;
                }
            }
            m_goal = PointOf(system->At(index));
        }
        m_alongRoad = true;
        m_distance = length * 128.0f;
    }
    else {
        m_alongRoad = false;
        m_distance = (target - own).LengthHere();
        m_goal = target;
    }
}
