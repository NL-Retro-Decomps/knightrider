// A screen that closes on three keys, and a pool of particles. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkHeld : public CDaviRC {
public:
    CDaviRCPtr<CUnkHeld> m_next; // 0x08
};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // game_state_tree.cpp
};

struct CUnkKeyData {
    char m_unk0x00[0x08];
    int m_key; // 0x08
};

struct CUnkKeyEvent {
    CUnkKeyData* m_data;
};

class CUnkKeyScreen {
public:
    bool Unk0x004e2260(int p_unused1, const CUnkKeyEvent* p_event, int p_unused2);

    void Next()
    {
        m_closed = true;
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(2, 0);
    }
    // The original calls Release in the first two places and has it inline in the third.
    void CloseByCall()
    {
        void (CDaviRC::*release)() = &CDaviRC::Release;
        if (m_sound) {
            (m_sound->*release)();
        }
        m_sound = 0;
        Next();
    }
    void Close()
    {
        if (m_sound) {
            m_sound->Release();
        }
        m_sound = 0;
        Next();
    }

    char m_unk0x00[0x14];
    bool m_closed; // 0x14
    char m_unk0x15[0x30 - 0x15];
    CDaviRC* m_sound; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004e2260
bool CUnkKeyScreen::Unk0x004e2260(int p_unused1, const CUnkKeyEvent* p_event, int p_unused2)
{
    if (p_event->m_data->m_key == 0x38) {
        CloseByCall();
    }
    if (p_event->m_data->m_key == 0) {
        CloseByCall();
    }
    if (p_event->m_data->m_key == 0x1b) {
        Close();
    }
    return true;
}

extern const float g_unk0x00613b5c;

struct CUnkParticle {
    CUnkParticle()
        : m_unk0x30(0), m_unk0x34(0), m_unk0x38(0), m_unk0x3c(0)
    {
        SetFirst(g_unk0x00613b5c);
        m_second = g_unk0x00613b5c;
        m_scale = 1.0f;
        m_alive = true;
        m_unk0x64 = 0;
        m_unk0x68 = 0;
    }

    void SetFirst(float p_value) { m_first = p_value; }

    char m_unk0x00[0x30];
    int m_unk0x30;
    int m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    float m_first;  // 0x40
    float m_second; // 0x44
    float m_scale;  // 0x48
    bool m_alive;   // 0x4c
    char m_unk0x4d[0x64 - 0x4d];
    int m_unk0x64;
    int m_unk0x68;
    char m_unk0x6c[0x70 - 0x6c];
};

// With the choice written as below, the inlined growth compares the count with one, as the original does.
template <>
inline int DaviArray<CUnkParticle*>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (extra < m_count ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

class CUnkParticlePool {
public:
    CUnkParticle* Unk0x004e4cd0();

    char m_unk0x00[0x7c];
    DaviArray<CUnkParticle*> m_free; // 0x7c
    char m_unk0x88[0xac - 0x88];
    int m_used; // 0xac
};

#pragma auto_inline(off)
// Gives a particle that was handed back, or a new one.
// FUNCTION: KNIGHTRIDER 0x004e4cd0
CUnkParticle* CUnkParticlePool::Unk0x004e4cd0()
{
    if (m_free.Count() == 0) {
        m_used++;
        return new CUnkParticle;
    }
    CUnkParticle* particle = m_free[m_free.Count() - 1];
    m_free.Remove(m_free.Count() - 1, 1);
    m_used++;
    return particle;
}
class CUnkParticleSource {
public:
    void Unk0x004e5b10(int p_unk);
    void Unk0x004e5bf0(CUnkParticle* p_particle, int p_unk);

    char m_unk0x00[0x6c];
    CUnkParticlePool* m_pool; // 0x6c
    char m_unk0x70[0x298 - 0x70];
    DaviArray<CUnkParticle*> m_particles; // 0x298
};

// STUB: KNIGHTRIDER 0x004e5bf0
void CUnkParticleSource::Unk0x004e5bf0(CUnkParticle* p_particle, int p_unk)
{
}
#pragma auto_inline(on)

// Sends out one more particle.
// FUNCTION: KNIGHTRIDER 0x004e5b10
void CUnkParticleSource::Unk0x004e5b10(int p_unk)
{
    CUnkParticle* particle = m_pool->Unk0x004e4cd0();
    Unk0x004e5bf0(particle, p_unk);
    m_particles.Add(particle);
}
