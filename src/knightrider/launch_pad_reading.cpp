// Adding the launch pad of a section of the settings to the particle system. The class names of the launch pads are
// the game's (from its RTTI); CUnkLaunchPads, members and functions are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// A section of the settings, of ini_file.cpp.
struct IniSection {
    DaviString ReadString(const char* p_key, const char* p_default) const;
};

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

struct CUnkShapeType;
extern CUnkShapeType g_unk0x0065ca88; // the type of a shape, of shape_triangles.cpp

// The nested choice makes the compiler test the result again, as the original does.
inline CUnkWalker* Cast(const void* p_type, CUnkWalker* p_object)
{
    return p_object ? (p_object->Unk0x0043abd0(static_cast<const CUnkWalked*>(p_type)) ? p_object : 0) : 0;
}

class CUnkEffectMesh : public CDaviRC {
public:
    // The first child that is a shape.
    __forceinline CDaviRC* FirstShape()
    {
        for (unsigned int i = 0; i < m_childCount; i++) {
            CUnkWalker* shape = Cast(&g_unk0x0065ca88, m_children[i]);
            if (shape) {
                return reinterpret_cast<CDaviRC*>(shape);
            }
        }
        return 0;
    }

    char m_unk0x08[0xe4 - 0x08];
    CUnkWalker** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_childCount; // 0xec
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: release
};

class CUnkOwnPointer {
public:
    ~CUnkOwnPointer()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object; // 0x00
};

struct CUnkModelNode {
    CUnkEffectMesh* Unk0x004f9860(); // maker_factory_methods.cpp

    DaviString m_name;     // 0x00
    CUnkOwnPointer m_node; // 0x04
};

CUnkModelNode Unk0x004f96a0(void* p_state, const DaviString& p_name);

class CUnk0x004f1220;
CUnk0x004f1220* Unk0x004f1030(IniSection* p_section); // leaf_methods_three.cpp: makes it and reads it

class CUnkObject0x004f1000 {
public:
    CUnkObject0x004f1000(); // leaf_methods_three.cpp

    char m_unk0x00[0x24];
};

// The game has no such class here: the counted pointer to a pad ends with the function that the linker kept for all of
// them, and that one has the name of this type (0x0043b940, ini_file_system.cpp).
class CFixedProperty : public CDaviRC {};

class CEffectParticleLaunchPad : public CFixedProperty {
public:
    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    char m_unk0x08[0x88 - 0x08];
};

class CEffectParticleLaunchPadNode : public CEffectParticleLaunchPad {
public:
    CEffectParticleLaunchPadNode(CDaviRC* p_node, CDaviRC* p_unk); // launch_pad_nodes.cpp

    CDaviRC* m_node; // 0x88
};

class CEffectParticleLaunchPadGeometry : public CEffectParticleLaunchPad {
public:
    CEffectParticleLaunchPadGeometry(CDaviRC* p_geometry, CDaviRC* p_unk); // launch_pad_nodes.cpp

    CDaviRC* m_geometry; // 0x88
};

class CUnkRowObject : public CDaviRC {};

// The linker kept one copy of equal functions: the growth of the ini sections, the reserving of
// row_growth_and_walks.cpp and the copy of game_state_tree.cpp.
class CDaviGameState;

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    void* m_object;
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const;
};

template <>
class DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    void Reserve(int p_capacity);
    void Grow() { m_count++; }
    __forceinline void MakeRoom(int p_count)
    {
        if (m_count + p_count > m_capacity) {
            Reserve(reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + p_count));
        }
    }
    void Add(const CDaviRCPtr<CFixedProperty>& p_item)
    {
        const int added = 1;
        MakeRoom(added);
        new (m_items + m_count) CDaviRCPtr<CDaviGameState>(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        Grow();
    }

    CDaviRCPtr<CUnkRowObject>* m_items; // 0x00
    int m_count;                        // 0x04
    int m_capacity;                     // 0x08
};

class CUnkLaunchPads {
public:
    void Unk0x004f6590(void* p_node, IniSection* p_section);

    char m_unk0x00[0xa4];
    DaviArray<CDaviRCPtr<CUnkRowObject> > m_pads; // 0xa4
};

// The section can name a part of the node. The pad is then at the first shape of that part, or at the part itself
// when it has none; without such a part it is at the whole node.
// Which helpers are forced in place was found by trying: the original has three releases in place, then two calls.
// FUNCTION: KNIGHTRIDER 0x004f6590
void CUnkLaunchPads::Unk0x004f6590(void* p_node, IniSection* p_section)
{
    if (p_section) {
        DaviString name = p_section->ReadString("LaunchPad", "");
        if (name.Length() != 0) {
            CUnkModelNode model = Unk0x004f96a0(p_node, name);
            CUnkEffectMesh* part = model.Unk0x004f9860();
            if (part) {
                CDaviRC* shape = part->FirstShape();
                if (shape) {
                    m_pads.Add(new CEffectParticleLaunchPadGeometry(
                        shape, reinterpret_cast<CDaviRC*>(Unk0x004f1030(p_section))));
                }
                else {
                    m_pads.Add(new CEffectParticleLaunchPadNode(
                        part, reinterpret_cast<CDaviRC*>(Unk0x004f1030(p_section))));
                }
            }
            else {
                m_pads.Add(new CEffectParticleLaunchPadNode(
                    static_cast<CDaviRC*>(p_node), reinterpret_cast<CDaviRC*>(Unk0x004f1030(p_section))));
            }
        }
        else {
            m_pads.Add(new CEffectParticleLaunchPadNode(
                static_cast<CDaviRC*>(p_node), reinterpret_cast<CDaviRC*>(Unk0x004f1030(p_section))));
        }
    }
    else {
        m_pads.Add(new CEffectParticleLaunchPadNode(
            static_cast<CDaviRC*>(p_node), reinterpret_cast<CDaviRC*>(new CUnkObject0x004f1000)));
    }
}
