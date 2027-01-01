// The constructor of the type of particle systems. CParticleSystemType and CDaviNiTextureCache are the game's names (from
// its RTTI); the others are ours.

#include <string.h>

#include "particle_system.h"

class CLeaf0x004bdf30 {
public:
    void Unk0x004bdf30(unsigned char p_unk); // leaf_getters_50.cpp
};

inline CUnkOwnedTable::CUnkOwnedTable()
{
    m_size = 0x25;
    m_count = 0;
    m_chains = operator new(m_size * sizeof(void*));
    memset(m_chains, 0, m_size * sizeof(void*));
}

// Without textures to share it makes its own.
// FUNCTION: KNIGHTRIDER 0x004e3350
CParticleSystemType::CParticleSystemType(CDaviNiTextureCache* p_textures)
    : CDaviGameObjectType("ParticleSystem"), m_colorMorph(true), m_textures(p_textures), m_usedParticles(0), m_used(0),
      m_vertices(0)
{
    if (!m_textures.Get()) {
        m_textures = new CDaviNiTextureCache;
    }
    reinterpret_cast<CLeaf0x004bdf30*>(this)->Unk0x004bdf30(1);
}
