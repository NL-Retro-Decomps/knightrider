// Adds a force at a place of an object. CPhysicalActuatorForce and IVP_Actuator_Two_Point are the names in the
// program's RTTI, the others are ours.

#include "davi_array.h"

struct CUnkActuatorSetup;

class IVP_Actuator_Two_Point {
public:
    virtual ~IVP_Actuator_Two_Point();
    char m_unk0x04[0x70 - 4];
};

class CPhysicalActuatorForce : public IVP_Actuator_Two_Point {
public:
    CPhysicalActuatorForce(CUnkActuatorSetup* p_setup, void* p_template);
    virtual ~CPhysicalActuatorForce();
    char m_unk0x70[0x94 - 0x70];
};

struct CUnkVector3 {
    float m_x;
    float m_y;
    float m_z;
};

void Unk0x004d0980(CUnkVector3& p_vector);

struct CUnkSpot {
    CUnkSpot() {}
    float m_x;
    float m_y;
    float m_z;
};

class CUnk0x004cbcd0 {
public:
    CUnk0x004cbcd0* Unk0x004cbcd0();
};

class CUnkRouteAnchor {
public:
    void Unk0x0045b1b0(void* p_object, float p_x, float p_y, float p_z);
    int m_unk0x00[5];
};

struct CUnkRouteTemplate {
    CUnkRouteTemplate() { reinterpret_cast<CUnk0x004cbcd0*>(this)->Unk0x004cbcd0(); }
    int m_unk0x00;
    CUnkRouteAnchor* m_from;
    CUnkRouteAnchor* m_to;
};

template <class T> struct CUnkGrownRow
{
    void Append(const T& p_item)
    {
        int extra = 1;
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            T* items = (T*) operator new(capacity * sizeof(T));
            T* to = items;
            T* end = m_items + m_count;
            for (T* from = m_items; from != end; from++) {
                new (to) T(*from);
                to++;
            }
            operator delete(m_items);
            m_capacity = capacity;
            m_items = items;
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }
    T* m_items;
    int m_count;
    int m_capacity;
};

class CUnkRoute {
public:
    int Unk0x004cd1c0(const CUnkSpot& p_spot);
    char m_unk0x00[0xc];
    void* m_object;
    int m_unk0x10;
    CUnkGrownRow<CPhysicalActuatorForce*> m_forces;
    char m_unk0x20[0xc0 - 0x20];
    CUnkActuatorSetup* m_setup;
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0045b1b0
// CUnkRouteAnchor::Unk0x0045b1b0
void CUnkRouteAnchor::Unk0x0045b1b0(void* p_object, float p_x, float p_y, float p_z) {}
#pragma auto_inline(on)

// Gives the number of the new force.
// FUNCTION: KNIGHTRIDER 0x004cd1c0
int CUnkRoute::Unk0x004cd1c0(const CUnkSpot& p_spot)
{
    CUnkRouteTemplate parts;
    CUnkRouteAnchor anchor;
    CUnkVector3 place = *reinterpret_cast<const CUnkVector3*>(&p_spot);
    Unk0x004d0980(place);
    anchor.Unk0x0045b1b0(m_object, place.m_x, place.m_y, place.m_z);
    parts.m_from = &anchor;
    parts.m_to = &anchor;
    CPhysicalActuatorForce* force = new CPhysicalActuatorForce(m_setup, &parts);
    int index = m_forces.m_count;
    m_forces.Append(force);
    return index;
}

struct CUnkForcedBody {
    char m_unk0x00[0x0c];
    void* m_object; // 0x0c
    CUnkActuatorSetup* Setup() const { return m_setup; }
    char m_unk0x10[0xc0 - 0x10];
    CUnkActuatorSetup* m_setup; // 0xc0
};

class CUnkBodyForces {
public:
    int Unk0x004d2270(const CUnkSpot& p_spot);

    int m_unk0x00;
    CUnkForcedBody* m_body;                         // 0x04
    CUnkGrownRow<CPhysicalActuatorForce*> m_forces; // 0x08
};

// The same for an object that is reached through a pointer.
// FUNCTION: KNIGHTRIDER 0x004d2270
int CUnkBodyForces::Unk0x004d2270(const CUnkSpot& p_spot)
{
    CUnkRouteTemplate parts;
    CUnkRouteAnchor anchor;
    CUnkVector3 place = *reinterpret_cast<const CUnkVector3*>(&p_spot);
    Unk0x004d0980(place);
    anchor.Unk0x0045b1b0(m_body->m_object, place.m_x, place.m_y, place.m_z);
    parts.m_from = &anchor;
    parts.m_to = &anchor;
    CPhysicalActuatorForce* force = new CPhysicalActuatorForce(m_body->Setup(), &parts);
    int index = m_forces.m_count;
    m_forces.Append(force);
    return index;
}
