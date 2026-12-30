// A force of a given name is made and kept. The names are ours, except CForceSystemActuators.

#include "davi_array.h"

class DaviString;
class CUnkPrototype;

class CUnkPrototypeSet {
public:
    CUnkPrototype* Unk0x004cad90(const DaviString& p_name, void* p_arguments); // named_prototypes.cpp
};

class CForceSystemActuators {
public:
    CForceSystemActuators(int p_unk); // leaf_getters_100c.cpp
    virtual ~CForceSystemActuators();

    void Unk0x004d23d0();

    char m_unk0x04[0x20 - 4];
};

template <>
inline int DaviArray<CUnkPrototype*>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

struct CUnkForceHolder {
    char m_unk0x00[0x94];
    CUnkPrototypeSet* m_forces; // 0x94
};

class CUnkForceTarget {
public:
    int Unk0x004ccaa0(const DaviString& p_name);

    char m_unk0x00[0x44];
    DaviArray<CUnkPrototype*> m_made;   // 0x44
    CForceSystemActuators* m_actuators; // 0x50
    char m_unk0x54[0xc0 - 0x54];
    CUnkForceHolder* m_holder; // 0xc0
};

// FUNCTION: KNIGHTRIDER 0x004ccaa0
int CUnkForceTarget::Unk0x004ccaa0(const DaviString& p_name)
{
    CUnkPrototype* force = m_holder->m_forces->Unk0x004cad90(p_name, this);
    if (force) {
        m_made.Add(force);
        if (!m_actuators) {
            m_actuators = new CForceSystemActuators(reinterpret_cast<int>(this));
            m_actuators->Unk0x004d23d0();
        }
    }
    return reinterpret_cast<int>(force);
}
