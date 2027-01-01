#ifndef VERTEX_PAINT_ITERATOR_H
#define VERTEX_PAINT_ITERATOR_H

// The iterator that changes the colours of a scene, in the materials or in the vertices. CDaviNiVertexPaintIterator and
// CDaviNiObjectIterator are the game's names (from the RTTI), the others are ours.
// CUnkScaler of constructors_with_steps.cpp and shape_steps.cpp is the same class.
// node_iterators.cpp and scene_effect_changing.cpp describe CDaviNiObjectIterator without the bool at 0x10, which they
// have in the classes below it. Here it is in the base, STRONGLY SUPPORTED by 0x0048d960: that stores 0x10 before the
// table of the base (0x0060e5e0).

#include "davi_array.h"

struct IniUse;
struct IniEntry;

// The linker kept one copy of equal functions for all rows: the constructor under the name of the first of these
// classes (ini_statistics.cpp), and Clear for items without a destructor under that of the second (ini_file.cpp). The
// classes are specialized as a whole, so that both stay calls.
template <>
class DaviArray<IniUse*> {
public:
    DaviArray(); // 0x004a8570

    IniUse** m_items; // 0x00
    int m_count;      // 0x04
    int m_capacity;   // 0x08
};

template <>
class DaviArray<IniEntry*> {
public:
    void Clear(bool p_free); // 0x004b3c10
};

// The destructors of the rows are in the .cpp files: what the compiler puts in place and what it calls differs from
// function to function.
struct CUnkFoundObjects : public DaviArray<IniUse*> {
    ~CUnkFoundObjects();
};

// Rows of scales, each of three numbers, for red, green and blue. These are two classes only because the compiler
// treats their destructors differently.
struct CUnkPreviousScaleRow : public DaviArray<IniUse*> {
    ~CUnkPreviousScaleRow();
};

struct CUnkScaleRow : public DaviArray<IniUse*> {
    ~CUnkScaleRow();
};

class CUnkOwnCounted;

class CDaviNiObjectIterator {
public:
    CDaviNiObjectIterator(bool p_unk0x10) : m_unk0x10(p_unk0x10) {}
    // The second argument is really a bool*, as scene_effect_changing.cpp tells at 0x00489b50.
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk) = 0;
    virtual ~CDaviNiObjectIterator() {}
    virtual void Unk0x00489910(void* p_node); // node_iterators.cpp: goes through a node and what is below it

    CUnkFoundObjects m_found; // 0x04
    bool m_unk0x10;           // 0x10
};

class CDaviNiVertexPaintIterator : public CDaviNiObjectIterator {
public:
    enum Mode {
        Mode_Grey,  // red, green and blue become their average
        Mode_Scaled // they are multiplied by the numbers of a row
    };
    enum Kind {
        Kind_Materials = 1,
        Kind_Vertices = 2
    };

    CDaviNiVertexPaintIterator(); // vertex_iterator_destructor.cpp
    CDaviNiVertexPaintIterator(bool p_unk0x10, int p_mode, int p_kind)
        : CDaviNiObjectIterator(p_unk0x10), m_mode(p_mode), m_kind(p_kind), m_hasPreviousScales(false), m_changes(0)
    {
    }
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk); // vertex_painting.cpp
    virtual ~CDaviNiVertexPaintIterator() {}

    int m_mode; // 0x14
    // 0x18: the scales of the time before. 0x0048d780 divides the colours of the vertices by them, before 0x0048d890
    // multiplies by the new ones. 0x0048d460, for materials, does not look at them.
    CUnkPreviousScaleRow m_previousScales;
    CUnkScaleRow m_scales;    // 0x24
    int m_kind;               // 0x30
    bool m_hasPreviousScales; // 0x34
    int m_changes;            // 0x38: how many objects were changed
};

#endif
