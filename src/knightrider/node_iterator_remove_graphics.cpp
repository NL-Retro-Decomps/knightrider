// Taking the graphics of a node from the scene when its settings ask for that. CDaviNiObjectIterator and
// CDaviNiObjectIteratorRemoveGraphics are the game's names (from its RTTI), the others are ours.

#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

// The run-time type of the scene graph's objects, a chain up to the root.
struct CUnkIteratedType {
    const char* m_name;             // 0x00
    const CUnkIteratedType* m_base; // 0x04
};

class CUnkSceneNode {
public:
    virtual ~CUnkSceneNode();
    virtual const CUnkIteratedType* GetType() const;

    bool IsType(const void* p_type) const
    {
        for (const CUnkIteratedType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp: updates the node and what is below it

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CUnkSceneNode* m_parent; // 0x18
};

extern int g_unk0x0065cdb0;  // the type of a group, of name_links.cpp
extern bool g_unk0x0065ad56; // these three are of node_iterators.cpp
extern bool g_unk0x0065ad57;
extern bool g_unk0x0063b0bd;

static inline CUnkSceneNode* CastNode(const void* p_type, CUnkSceneNode* p_node)
{
    return p_node->IsType(p_type) ? p_node : 0;
}

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node
DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp: the settings of the node

class CDaviGameState;

// The copy of a counted pointer that the linker kept for all of them (0x004b4340).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};

bool Unk0x0048deb0(CDaviRCPtr<CUnkSceneNode> p_scene, CDaviGameState* p_node); // start_position.cpp
typedef bool (*CUnkNodeDetach)(CDaviRCPtr<CDaviGameState> p_parent, CUnkSceneNode* p_node);

class CUnkOwnCounted;

// Only what this file needs. node_iterators.cpp has the whole class, with the destructor, 0x00489910, the row of
// nodes and a class in between (CUnkAskingBase), and also the constructor and the table.
class CDaviNiObjectIterator {
public:
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk) = 0;
};

class CDaviNiObjectIteratorRemoveGraphics : public CDaviNiObjectIterator {
public:
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk);
};

// Takes a group from its parent when RemoveGraphics is set in the section Physics of its settings; the default is what
// 0x004c01a0 was told. p_unk is the address of a bool that says whether the iterator goes on below this node
// (CONFIRMED: 0x00489910 sets it, passes its address and tests it before it goes to the children): it becomes false
// when the group was taken away, true otherwise. 0x0065ad56, which 0x004c01a0 gives back, becomes true only when that
// happens at the first node that is looked at.
// Quirk of the original: the parent is used without a test, so a group without a parent would go wrong here.
// FUNCTION: KNIGHTRIDER 0x004c0000
void CDaviNiObjectIteratorRemoveGraphics::Unk0x00(CUnkOwnCounted* p_node, int p_unk)
{
    bool* goOn = reinterpret_cast<bool*>(p_unk);
    DaviString standard;
    CUnkSceneNode* node = reinterpret_cast<CUnkSceneNode*>(p_node);
    if (node && node->IsType(&g_unk0x0065cdb0)) {
        CUnkSceneNode* group = CastNode(&g_unk0x0065cdb0, node);
        if (group) {
            bool remove;
            {
                DaviString name = Unk0x0048dda0(group);
                DaviString text = Unk0x0048df10(group);
                CDaviIniFakeFile file(name, text);
                if (g_unk0x0065ad57 == true) {
                    standard = "1";
                }
                else {
                    standard = "0";
                }
                remove = reinterpret_cast<CDaviSettingList*>(&file)
                             ->Unk0x004dc210("Physics")
                             ->Unk0x004dca10("RemoveGraphics", standard.Text())
                             ->Unk0x004dd850()
                             .ToBool();
                if (remove) {
                    if (g_unk0x0063b0bd) {
                        g_unk0x0065ad56 = true;
                    }
                    CDaviRCPtr<CUnkSceneNode> parent(group->m_parent);
                    reinterpret_cast<CUnkNodeDetach>(Unk0x0048deb0)(
                        reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(parent), group);
                    parent->Unk0x0056af70(0.0f, true);
                }
            }
            if (remove) {
                *goOn = false;
                g_unk0x0063b0bd = false;
                return;
            }
        }
    }
    *goOn = true;
    g_unk0x0063b0bd = false;
}
