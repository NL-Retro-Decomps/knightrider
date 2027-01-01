#ifndef PARTICLE_GEOMETRY_H
#define PARTICLE_GEOMETRY_H

// The geometry that particle systems are drawn with, as the functions that fill it (0x004e6250, 0x004e75f0, 0x004e2ba0)
// show it; particle_geometry_pool.cpp makes it. CNiDirectedTriangles is the game's name (from its RTTI); the others are
// ours.

#include "particle_system.h"

// The data of a geometry.
class CUnkGeometryData {
public:
    virtual ~CUnkGeometryData();
    virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28();
    virtual void SetActiveVertices(unsigned short p_count); // vtable+0x2c
    virtual unsigned short ActiveVertices();                // vtable+0x30

    char m_unk0x04[0x08 - 0x04];
    unsigned short m_vertices; // 0x08
    unsigned short m_unk0x0a;  // 0x0a
    char m_unk0x0c[0x1c - 0x0c];
    CUnkTriple3* m_placesOfCorners; // 0x1c
    char m_unk0x20[0x24 - 0x20];
    CUnkVector4* m_colors;        // 0x24
    CUnkPicturePlace* m_pictures; // 0x28
    char m_unk0x2c[0x2e - 0x2c];
    unsigned short m_unk0x2e; // 0x2e
};

class CUnkTriangleGroup {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34();
    virtual void SetActiveTriangles(unsigned short p_count); // vtable+0x38
    virtual unsigned short ActiveTriangles();                // vtable+0x3c
};

class NiNode;

// The counted pointer to a node; the linker kept one copy of equal constructors, under the name of this one.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050, leaf_getters_100c.cpp

    NiNode* m_object; // 0x00
};

// The properties of a node of the engine.
class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp: puts one in

    int m_unk0x00;
};

class CUnkPooledChain {
public:
    void Unk0x004a6a90(); // sibling_shapes.cpp: takes everything out
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
    void Unk0x0056b5b0(); // leaf_methods_three.cpp
};

struct CUnkDirectedEdge;
struct CUnkVector3;

// The node above a geometry.
struct CUnkTurnedParent {
    char m_unk0x00[0x60];
    CUnkMatrix33 m_worldTurn; // 0x60
};

class CNiDirectedTriangles {
public:
    virtual ~CNiDirectedTriangles();
    virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9c();
    virtual void Va0(); virtual void Va4(); virtual void Va8(); virtual void Vac();
    virtual CUnkTriangleGroup* Triangles(); // vtable+0xb0

    // directed_edges.cpp: the two ends of a stretched particle, and the way from the bottom to the top
    void Unk0x004e2a70(
        const CUnkDirectedEdge* p_edge, CUnkVector3* p_top, CUnkVector3* p_bottom, CUnkVector3* p_way);
    void Unk0x004e2ba0(const CUnkMatrix33& p_turn); // particle_corner_placing.cpp

    char m_unk0x04[0x14 - 0x04];
    unsigned short m_flags;     // 0x14: the first bit hides it
    CUnkTurnedParent* m_parent; // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CUnkMatrix33 m_turn; // 0x2c
    char m_unk0x50[0xbc - 0x50];
    CUnkCarriedSet m_properties; // 0xbc
    char m_unk0xc0[0xe8 - 0xc0];
    CUnkGeometryData* m_data; // 0xe8
};

#endif
