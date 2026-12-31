// Taking the shadow out of the nodes of a graphical vehicle, and making the one that is drawn. All names are ours.

#include "davi_string.h"
#include "graphical_object_nodes.h"
#include "ini_file.h"

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of a node
DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp: the text a node carries

// One step more than the call itself: the argument is then taken as the original does.
inline DaviString TextOf(CUnkGraphicalNode* p_node)
{
    return Unk0x0048df10(p_node);
}

inline bool IsPlain(const CUnkGraphicalNode* p_node)
{
    return !p_node->m_unk0xfc && !p_node->m_unk0xf8;
}

class NiNode;

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // leaf_getters_100c.cpp
    CDaviRCPtr(const CDaviRCPtr<NiNode>& p_other);
    ~CDaviRCPtr();

    NiNode* m_object;
};

class CUnk0x00502af0 {
public:
    CUnk0x00502af0(); // leaf_methods_three.cpp

    char m_unk0x00[0x04];
    bool m_shadows; // 0x04
    char m_unk0x05[0x1c - 0x05];
};

extern CUnk0x00502af0* g_unk0x0065bcc8; // twin_copies.cpp

inline CUnk0x00502af0* Options()
{
    if (!g_unk0x0065bcc8) {
        g_unk0x0065bcc8 = new CUnk0x00502af0;
    }
    return g_unk0x0065bcc8;
}

class CUnkKindObject;

class CUnkPartFinder {
public:
    CUnkKindObject* Unk0x00504520(CUnkKindObject* p_object); // leaf_methods_three.cpp
};

struct CUnkShadowSetup {
    char m_unk0x00[0x54];
    bool m_shadow; // 0x54
    char m_unk0x55[0x58 - 0x55];
    bool m_plain; // 0x58
};

struct CUnkShadowPlace {
    char m_unk0x00[0x0c];
    int m_unk0x0c;
};

class CUnkShadowedObject {
public:
    void Unk0x00504840(CUnkShadowSetup* p_setup, CUnkShadowPlace* p_place);
    void Unk0x005045b0(CDaviRCPtr<NiNode> p_group, CUnkShadowSetup* p_setup, CDaviIniFile* p_file, int p_unk);

    CUnkGraphicalNode* Shadow(CUnkGraphicalNode* p_node)
    {
        return reinterpret_cast<CUnkGraphicalNode*>(
            reinterpret_cast<CUnkPartFinder*>(this)->Unk0x00504520(reinterpret_cast<CUnkKindObject*>(p_node)));
    }

    char m_unk0x00[0x174];
    CUnkGraphicalNode* m_node; // 0x174
};

// FUNCTION: KNIGHTRIDER 0x00504840
void CUnkShadowedObject::Unk0x00504840(CUnkShadowSetup* p_setup, CUnkShadowPlace* p_place)
{
    CUnkGraphicalNode* shadow = Shadow(m_node);
    if (shadow) {
        CUnkGraphicalNode* parent = shadow->m_parent;
        CDaviIniFakeFile file(Unk0x0048dda0(parent), TextOf(parent));
        parent->Detach(shadow);
        if (Options()->m_shadows && !p_setup->m_plain && p_setup->m_shadow) {
            CUnkGraphicalNode* group = 0;
            for (unsigned int i = 0; i < m_node->m_size; i++) {
                CUnkGraphicalNode* child = AsGraphicalGroup(m_node->m_children[i]);
                if (child && IsPlain(child)) {
                    group = child;
                    break;
                }
            }
            int place = p_place->m_unk0x0c;
            Unk0x005045b0(CDaviRCPtr<NiNode>(reinterpret_cast<NiNode*>(group)), p_setup, &file, place);
        }
    }
}
