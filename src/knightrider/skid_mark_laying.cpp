// Laying a skid mark under a wheel, for as long as it skids. CRayCastWheelInfo and CDaviGameObjectSkidMark are the game's
// names (from its RTTI), the others are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnk0x004b5270;

class CUnk0x00509fe0 {
public:
    void* Unk0x00509fe0(CUnk0x004b5270* p_source); // leaf_methods_settings.cpp: finds the type of the skid marks
};

class CRayCastWheelInfo;

class CDaviGameObjectSkidMark {
public:
    bool Unk0x00500be0(CRayCastWheelInfo* p_wheel, float p_time); // adds a piece; false when that cannot be done
};

class CUnkMarker {
public:
    void Unk0x005012a0(); // sibling_shapes.cpp: ends the mark, which then fades
};

// The step that a wheel skids in.
struct CUnkSkidSource {
    float Time() const { return m_time; }
    float Delta() const { return m_delta; }
    CUnk0x004b5270* Source() const { return m_source; }

    float m_time;  // 0x00
    float m_delta; // 0x04
    int m_unk0x08;
    CUnk0x004b5270* m_source; // 0x0c
};

class CRayCastWheelInfo {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual bool Unk0x14(); // vtable+0x14: whether the wheel is on the ground
};

class CUnkKeyed;
struct CUnkPairOfValues;

// The reference to a mark.
class CUnkMarkReference : public CDaviRC {
public:
    CDaviGameObjectSkidMark* m_mark; // 0x08
};

class CUnkTimer {
public:
    bool Unk0x00509e60(float p_delta, float p_limit); // tiny_methods3.cpp: counts on, and tells when the limit is reached
};

class CUnkSkidHold {
public:
    bool Unk0x00509d90(CUnkKeyed* p_key, CUnkPairOfValues* p_pair, CUnkSkidSource* p_source); // skid_mark_hold.cpp
    void Unk0x00509e90(bool p_on, CRayCastWheelInfo* p_wheel, CUnkPairOfValues* p_pair, CUnkSkidSource* p_source);

    // Ends the mark and lets go of it.
    void End()
    {
        reinterpret_cast<CUnkMarker*>(m_ref->m_mark)->Unk0x005012a0();
        m_ref = 0;
    }

    bool Wait(float p_delta, float p_limit)
    {
        return reinterpret_cast<CUnkTimer*>(this)->Unk0x00509e60(p_delta, p_limit);
    }

    CDaviRCPtr<CUnkMarkReference> m_ref; // 0x00
    int m_unk0x04[2];
    float m_time; // 0x0c: how long the wheel has skidded without a mark, or has a mark without skidding
};

static inline bool Lay(CDaviGameObjectSkidMark* p_mark, CRayCastWheelInfo* p_wheel, float p_time)
{
    return p_mark->Unk0x00500be0(p_wheel, p_time);
}

// A mark begins after 0.1 and ends after 0.08, or at once when the wheel has left the ground.
// Two things are so in the original. The time is not set back when the wheel skids again while it still has its mark, so
// short stops add up. And "lifted" can never be true where a mark begins, because "on" is false then.
// FUNCTION: KNIGHTRIDER 0x00509e90
void CUnkSkidHold::Unk0x00509e90(
    bool p_on, CRayCastWheelInfo* p_wheel, CUnkPairOfValues* p_pair, CUnkSkidSource* p_source)
{
    bool lifted = false;
    bool on;
    if (!reinterpret_cast<CUnk0x00509fe0*>(this)->Unk0x00509fe0(p_source->Source())) {
        return;
    }
    on = p_on;
    if (!p_wheel->Unk0x14()) {
        on = false;
        lifted = true;
    }
    if (m_ref.Get() && m_ref->m_mark && on) {
        if (!Lay(m_ref->m_mark, p_wheel, p_source->Time())) {
            End();
            m_time = 0.0f;
        }
    }
    else if ((!m_ref.Get() || !m_ref->m_mark) && on) {
        if (lifted || Wait(p_source->Delta(), 0.1f)) {
            if (Unk0x00509d90(reinterpret_cast<CUnkKeyed*>(p_wheel), p_pair, p_source)) {
                m_ref->m_mark->Unk0x00500be0(p_wheel, p_source->Time());
            }
            m_time = 0.0f;
        }
    }
    else if (m_ref.Get() && m_ref->m_mark && !on) {
        if (lifted || Wait(p_source->Delta(), 0.08f)) {
            End();
            m_time = 0.0f;
        }
    }
}
