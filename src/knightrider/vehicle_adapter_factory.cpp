// Which adapter a vehicle gets for a name of the settings. The names are ours.

#include "davi_string.h"

#include <string.h>

class CVehicleCoronaAdapter;
class CVehicleSireneAdapter;

struct CUnkAdapterPair;

class CVehicleParticleSystemAdapter {
public:
    CVehicleParticleSystemAdapter(const DaviString& p_name, const CUnkAdapterPair& p_pair); // counted_constructors_two.cpp

    char m_unk0x00[0x24];
};

class CUnk0x00502af0 {
public:
    CUnk0x00502af0(); // leaf_methods_three.cpp

    bool m_recalcNormals;
    bool m_lights;
    bool m_particles; // 0x02
    char m_unk0x03[0x19];
};

extern CUnk0x00502af0* g_unk0x0065bcc8; // twin_copies.cpp

inline CUnk0x00502af0* Unk0x0065bcc8Options()
{
    if (!g_unk0x0065bcc8) {
        g_unk0x0065bcc8 = new CUnk0x00502af0;
    }
    return g_unk0x0065bcc8;
}

CVehicleCoronaAdapter* Unk0x0050c210(const DaviString& p_name); // driver_states_and_adapters.cpp
CVehicleSireneAdapter* Unk0x00514b80(const DaviString& p_name); // sibling_shapes.cpp

static inline int CompareKind(const DaviString& p_type, const char* p_kind)
{
    DaviString kind(p_kind);
    return _strcmpi(p_type.Text(), kind.Text());
}

// FUNCTION: KNIGHTRIDER 0x0050ac60
void* Unk0x0050ac60(const DaviString& p_type, const DaviString& p_name, const CUnkAdapterPair& p_pair)
{
    if (!CompareKind(p_type, "Corona")) {
        return Unk0x0050c210(p_name);
    }
    if (!_strcmpi(p_type.Text(), "Sirene")) {
        return Unk0x00514b80(p_name);
    }
    if (!_strcmpi(p_type.Text(), "ParticleSystem") && Unk0x0065bcc8Options()->m_particles) {
        return new CVehicleParticleSystemAdapter(p_name, p_pair);
    }
    return 0;
}
