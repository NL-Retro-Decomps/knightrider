#ifndef GRAPHICAL_OBJECT_NODES_H
#define GRAPHICAL_OBJECT_NODES_H

#include "davi_rc_ptr.h"

// The nodes of the engine's scene as the graphical game objects use them. All names are ours.

struct CUnkGraphicalKind {
    const char* m_name;              // 0x00
    const CUnkGraphicalKind* m_base; // 0x04
};

struct CUnkGraphicalTurn {
    float m_values[9];
};

struct CUnkGraphicalPlace {
    float m_x;
    float m_y;
    float m_z;
};

// Counts its own references: its release does not mark the count.
class CUnkGraphicalNode {
public:
    virtual ~CUnkGraphicalNode();
    virtual const CUnkGraphicalKind* GetKind() const; // vtable+0x04
    virtual void v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34(), v38(), v3c();
    virtual void v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c();
    virtual void Update(float p_time, int p_unk); // vtable+0x60
    virtual void v64(), v68(), v6c(), v70(), v74(), v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98();
    virtual void Attach(CUnkGraphicalNode* p_child, int p_unk);                // vtable+0x9c
    virtual CDaviRCPtr<CUnkGraphicalNode> Detach(CUnkGraphicalNode* p_child); // vtable+0xa0

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    bool IsKindOf(const void* p_kind) const
    {
        for (const CUnkGraphicalKind* kind = GetKind(); kind; kind = kind->m_base) {
            if (kind == p_kind) {
                return true;
            }
        }
        return false;
    }

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CUnkGraphicalNode* m_parent; // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CUnkGraphicalTurn m_turn;   // 0x2c
    CUnkGraphicalPlace m_place; // 0x50
    char m_unk0x5c[0xe4 - 0x5c];
    CUnkGraphicalNode** m_children; // 0xe4: of a group
    int m_unk0xe8;
    unsigned int m_size; // 0xec
    char m_unk0xf0[0xf8 - 0xf0];
    int m_unk0xf8;
    int m_unk0xfc;
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

// The nested choice makes the compiler test the result again, as the original does.
inline CUnkGraphicalNode* AsGraphicalGroup(CUnkGraphicalNode* p_node)
{
    return p_node ? (p_node->IsKindOf(&g_unk0x0065cdb0) ? p_node : 0) : 0;
}

#endif
