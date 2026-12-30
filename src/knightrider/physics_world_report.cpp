// Writing what the physics world holds to the log. The names are ours.

#include "davi_string.h"

#include <stdlib.h>

void Unk0x004d0290(const char* p_format, ...); // frame_steps_and_comparisons.cpp

extern float g_unk0x0063d6f4; // the scale of the input units

struct CUnkWorldVector {
    float x, y, z;
};

struct CUnkPhysicsCore {
    char m_unk0x00[0xb4];
    CUnkWorldVector m_gravity; // 0xb4
};

struct CUnkPhysicsShape {
    char m_unk0x00[0x14];
    const char* m_name;   // 0x14
    char m_unk0x18[0x84 - 0x18];
    char m_group[0x20];   // 0x84
};

struct CUnkPhysicsEntry {
    char m_unk0x00[0x08];
    DaviString* m_geometry;    // 0x08
    CUnkPhysicsShape* m_shape; // 0x0c
};

struct CUnkPhysicsMaterial {
    char m_unk0x00[0x1c];
    DaviString m_name; // 0x1c
};

class CUnkPhysicsWorld {
public:
    void Unk0x004d14a0();

    char m_unk0x00[0x14];
    CUnkPhysicsCore* m_core;       // 0x14
    CUnkPhysicsEntry** m_objects;  // 0x18
    int m_objectCount;             // 0x1c
    char m_unk0x20[0x48 - 0x20];
    DaviString** m_geometries;     // 0x48
    int m_geometryCount;           // 0x4c
    char m_unk0x50[0x60 - 0x50];
    CUnkPhysicsMaterial** m_materials; // 0x60
    int m_materialCount;           // 0x64
    char m_unk0x68[0x84 - 0x68];
    float m_time;                  // 0x84
    float m_step;                  // 0x88
};

// FUNCTION: KNIGHTRIDER 0x004d14a0
void CUnkPhysicsWorld::Unk0x004d14a0()
{
    char bits[0x38];
    CUnkWorldVector* gravity = &m_core->m_gravity;
    Unk0x004d0290("================================================");
    Unk0x004d0290("=========Physics WorldManager Report============");
    Unk0x004d0290("================================================");
    Unk0x004d0290("== Simulation Time\t\t=%f sec\t\t==", m_time);
    Unk0x004d0290("== Last DeltaT\t\t\t=%f sec\t\t==", m_step);
    Unk0x004d0290("== Input Units Scale\t=%f\t\t\t==", g_unk0x0063d6f4);
    Unk0x004d0290("== Gravity\t\t\t\t=%f:%f:%f\t\t==", gravity->x, gravity->y, gravity->z);
    Unk0x004d0290("================================================");
    int count = m_objectCount;
    Unk0x004d0290("== Object List Count\t=\t\t%d\t\t==", count);
    for (int i = 0; i < count; i++) {
        CUnkPhysicsShape* shape = m_objects[i]->m_shape;
        DaviString* geometry = m_objects[i]->m_geometry;
        const char* name = shape->m_name;
        const char* group = shape->m_group;
        if (geometry) {
            Unk0x004d0290("== Object [%d] = %s uses geometry: %s in nocoll group %s:%s", i, name, geometry->Text(),
                group, _itoa(atoi(group), bits, 2));
        }
        else {
            Unk0x004d0290("== Object [%d] = %s uses geometry: NULL in nocoll group %s:%s", i, name, group,
                _itoa(atoi(group), bits, 2));
        }
    }
    Unk0x004d0290("================================================");
    int geometries = m_geometryCount;
    Unk0x004d0290("== Geometry List Count\t=\t\t%d\t\t==", geometries);
    for (int j = 0; j < geometries; j++) {
        Unk0x004d0290("== Geometry [%d]\t\t=\t%s", j, m_geometries[j]->Text());
    }
    Unk0x004d0290("================================================");
    int materials = m_materialCount;
    Unk0x004d0290("== Material List Count\t=\t\t%d\t\t==", materials);
    for (int k = 0; k < materials; k++) {
        Unk0x004d0290("== Material [%d]\t\t=\t%s", k, m_materials[k]->m_name.Text());
    }
}
