// One step of the debug menu: the keys, and the chosen line that blinks. CDebugMenuState and CDebugMenuItem are the game's
// names (from its RTTI), the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "debug_menu.h"

extern const float g_unk0x0060e374; // float_constants.cpp: 1.0, the time of one blink
extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

// What a step is told, with two members more than the caller gives.
struct CUnkMenuStep : public CUnkStepInfo {
    CUnkMenuStep(const CUnkStepInfo& p_info, CDebugMenuState* p_state) : m_unk0x0c(0), m_state(p_state)
    {
        // Time() is there so that both numbers are copied as a float.
        m_time = p_info.Time();
        m_unk0x04 = reinterpret_cast<const CUnkStepInfo*>(&p_info.m_unk0x04)->Time();
        m_application = p_info.Application();
    }

    int m_unk0x0c;
    CDebugMenuState* m_state; // 0x10
};

struct CUnkLineColour {
    CUnkLineColour() {}
    CUnkLineColour(float p_r, float p_g, float p_b) : m_r(p_r), m_g(p_g), m_b(p_b) {}

    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

class CUnkColoured {
public:
    bool Unk0x004888b0(float p_a, float p_b, float p_c, float p_d); // leaf_methods_three.cpp
};
typedef bool (CUnkColoured::*CUnkSetColour)(CUnkLineColour p_colour);

// A line of the menu.
class CUnkCounted : public CDaviRC {
public:
    CUnkColoured* Text() { return reinterpret_cast<CUnkColoured*>(reinterpret_cast<char*>(this) + 0x1c); }
};

class CUnkCountedRef {
public:
    CUnkCountedRef(const CUnkCountedRef& p_other);
    ~CUnkCountedRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkCounted* m_object; // 0x00
};

class CUnkCursor {
public:
    CUnkCountedRef Unk0x00420c00(); // small_tables.cpp: the line that is chosen
};

class CUnkDimGroup {
public:
    void Unk0x00420b30(bool p_dimmed); // tiny_methods.cpp
};

// The name that the function has for its caller, in vehicle_file_readers.cpp.
struct CUnkPlaceRequest;
class CUnkPlaceSaver {
public:
    void Unk0x00421b20(const CUnkPlaceRequest* p_request);
};

// Goes from 0 to 1 in the first half of the period, and back in the second half.
inline float Wave(float p_time, float p_period)
{
    float half = p_period * 0.5f;
    if (p_time < half) {
        return p_time / half;
    }
    return g_unk0x0060e420 - (p_time - half) / half;
}

// FUNCTION: KNIGHTRIDER 0x00421b20
void CUnkPlaceSaver::Unk0x00421b20(const CUnkPlaceRequest* p_request)
{
    const CUnkStepInfo* info = reinterpret_cast<const CUnkStepInfo*>(p_request);
    CDebugMenuState* state = reinterpret_cast<CDebugMenuState*>(this);
    CUnkMenuStep step(*info, state);
    if (!state->m_list.Get() || state->m_unk0x30++ < 5) {
        return;
    }
    state->Unk0x00421840(&step);
    if (!state->m_list.Get()) {
        return;
    }
    CUnkCountedRef chosen = reinterpret_cast<CUnkCursor*>(state->m_list.Get())->Unk0x00420c00();
    if (chosen.m_object) {
        CUnkColoured* text = chosen.m_object->Text();
        reinterpret_cast<CUnkDimGroup*>(state->m_list.Get())->Unk0x00420b30(true);
        float time = info->m_time - state->m_time;
        CUnkLineColour colour(0.8f, 0.8f, 1.0f);
        if (time > g_unk0x0060e374) {
            state->m_time = info->Time();
            time = 0.0f;
        }
        colour.m_a = Wave(time, g_unk0x0060e374);
        if (colour.m_a < 0.0f) {
            colour.m_a = 0.0f;
        }
        else if (colour.m_a > g_unk0x0060e420) {
            colour.m_a = 1.0f;
        }
        (text->*reinterpret_cast<CUnkSetColour>(&CUnkColoured::Unk0x004888b0))(colour);
    }
}
