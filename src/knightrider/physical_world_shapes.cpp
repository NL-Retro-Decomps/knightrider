// Making a named solid for the physics and keeping it in the row that is sorted by name. CPhysicalWorldManager is the
// game's name (from its RTTI), the other names are ours.

#include "davi_string.h"
#include "physics_sorted_row.h"

struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};

// The same three floats, by the name that 0x004d0a70 has in game_level_physics_loading.cpp.
struct CUnkPointXyz {
    float x;
    float y;
    float z;
};

// The same again, by the name of string_holders.cpp.
struct CUnkVector3 {
    float m_x;
    float m_y;
    float m_z;
};

// The solid, by the name of its constructor in leaf_constructors_sounds.cpp. physvehicle_solids.cpp has the whole class.
class CUnk0x004cb020 {
public:
    CUnk0x004cb020();

    DaviString m_name; // 0x00
    char m_unk0x04[0x18 - 0x04];
};

// The solid, by the name of string_holders.cpp.
class CUnkShapeHolder {
public:
    void Unk0x004cb0a0(int p_world, DaviString p_name, int p_type, CUnkVector3 p_size, CUnkVector3 p_first);
    void Unk0x004cb120(int p_world, DaviString p_name, int p_count, const CUnkVector3* p_corners);
};

class CUnkSurfaceOwner;

// The manager of the physics. That these functions are its own is CONFIRMED: the constructor of the level (0x004b45f0)
// makes one of 0x9c bytes with 0x004d02d0, which stores the table of this class (0x0061376c), and keeps it at 0x40 of the
// level, where 0x004b5f10 takes the object for 0x004d0a70. The destructor is slot 4 of that table; the other functions in
// it are not declared here. physical_destructors.cpp has the destructor and the members.
class CPhysicalWorldManager {
public:
    virtual ~CPhysicalWorldManager();

    CUnkSurfaceOwner* Unk0x004d0a70(const DaviString& p_name, int p_kind, CUnkPointXyz p_size, CUnkPointXyz p_first);
    int Unk0x004d0cc0(const DaviString& p_name, int p_count, const CUnkTriple3* p_points);

    char m_unk0x04[0x48 - 0x04];
    CUnkPhysicsRow<CUnk0x004cb020> m_shapes; // 0x48
};

// Makes a solid of a kind (0x004cb0a0 has the kinds) and gives it. When the row holds each name once (m_unique) and has
// this one already, the new solid does not go into the row, but it is given all the same.
// FUNCTION: KNIGHTRIDER 0x004d0a70
CUnkSurfaceOwner* CPhysicalWorldManager::Unk0x004d0a70(const DaviString& p_name, int p_kind, CUnkPointXyz p_size,
                                                       CUnkPointXyz p_first)
{
    CUnk0x004cb020* shape = new CUnk0x004cb020;
    reinterpret_cast<CUnkShapeHolder*>(shape)->Unk0x004cb0a0(reinterpret_cast<int>(this), p_name, p_kind,
                                                             reinterpret_cast<const CUnkVector3&>(p_size),
                                                             reinterpret_cast<const CUnkVector3&>(p_first));
    m_shapes.Add(shape, shape->m_name);
    return reinterpret_cast<CUnkSurfaceOwner*>(shape);
}

// The same for the solid around a number of points.
// FUNCTION: KNIGHTRIDER 0x004d0cc0
int CPhysicalWorldManager::Unk0x004d0cc0(const DaviString& p_name, int p_count, const CUnkTriple3* p_points)
{
    CUnk0x004cb020* shape = new CUnk0x004cb020;
    reinterpret_cast<CUnkShapeHolder*>(shape)->Unk0x004cb120(reinterpret_cast<int>(this), p_name, p_count,
                                                             reinterpret_cast<const CUnkVector3*>(p_points));
    m_shapes.Add(shape, shape->m_name);
    return reinterpret_cast<int>(shape);
}
