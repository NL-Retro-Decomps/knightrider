// The growth of a row of records that hold a counted object and a placement. The record is the CUnkPlacedRecord of
// leaf_methods_three.cpp; here its copy is put in place, so it has a name of its own. The names are ours.

#include "davi_array.h"

// Counts its own references: its release does not mark the count.
class CUnkPlacedCounted {
public:
    virtual ~CUnkPlacedCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPlacedHandle {
    CUnkPlacedHandle(const CUnkPlacedHandle& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }

    ~CUnkPlacedHandle()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkPlacedCounted* m_object;
};

// An empty base class is copied as one byte by this compiler.
struct CUnkPlacedNoMembers {};

struct CUnkPlacedMatrix {
    int m_values[13];
};

struct CUnkPlacedPoint {
    int m_x;
    int m_y;
    int m_z;
};

struct CUnkPlacedEntry : public CUnkPlacedNoMembers {
    CUnkPlacedHandle m_object; // 0x00
    int m_unk0x04;
    CUnkPlacedMatrix m_matrix; // 0x08
    bool m_unk0x3c;
    bool m_unk0x3d;
    int m_unk0x40;
    int m_unk0x44;
    int m_unk0x48;
    int m_unk0x4c;
    int m_unk0x50;
    CUnkPlacedPoint m_point; // 0x54
};

// TEMPLATE: KNIGHTRIDER 0x00518720
// DaviArray<CUnkPlacedEntry>::Reserve
template class DaviArray<CUnkPlacedEntry>;
