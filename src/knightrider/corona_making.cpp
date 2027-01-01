// What makes a corona for a node of the scene. CDaviGameObjectCoronaType is the game's name (from its RTTI); members,
// functions and the other names are ours.

#include "corona_object.h"

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node

extern CUnkRtti g_unk0x0065ce40; // scene_collect.cpp: the type of a light

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

struct CUnkTextureNode {
    void Unk0x00578d40(); // texture_change_check.cpp
};

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

class CUnkNamedParticles {
public:
    void Unk0x0058c460(const char* p_name); // the engine's: sets the name of a node
};

struct CUnkCoronaLevel {
    char m_unk0x00[0x5c];
    CUnkShadowOwner* m_unk0x5c; // 0x5c
};

class CDaviGameObjectCoronaType {
public:
    void* Unk0x004b8ac0(CDaviRCPtr<CDaviGameState> p_passed, int p_first, int p_second, int p_third, bool p_fourth);
    CDaviIniFile* Unk0x004b9510(CDaviIniFile* p_file); // vehicle_file_readers.cpp

    int Number() const { return m_number; }

    char m_unk0x00[0x0c];
    int m_number; // 0x0c
};

inline CUnkCoronaGroup* AsGroup(CDaviGameState* p_node)
{
    return static_cast<CUnkCoronaGroup*>(p_node);
}

// Gives the corona the place, the name and the parent of a node, and takes that node out of the scene. That this is a
// function of its own was found by trying: it gives the order of the last instructions of 0x004b8ac0.
inline void TakePlace(CDaviGameObjectCorona* p_corona, CDaviGameState* p_state)
{
    p_corona->m_node->m_own = p_state->m_own * p_corona->m_node->m_own;
    reinterpret_cast<CUnkNamedParticles*>(p_corona->m_node)
        ->Unk0x0058c460(
            reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(p_state)->Unk0x004820c0()));
    CDaviGameState* parent = p_state->m_parent;
    parent->Detach(p_state);
    parent->Attach(p_corona->m_node, true);
}

inline CUnkCoronaLightNode* AsLight(CDaviGameState* p_node)
{
    return static_cast<CUnkCoronaLightNode*>(
        reinterpret_cast<CUnkWalker*>(p_node)->Unk0x0043abd0(reinterpret_cast<const CUnkWalked*>(&g_unk0x0065ce40))
            ? p_node
            : 0
    );
}

// Makes the corona of a node and gives it the settings of the file and the first light below the node, if that is there.
// The light goes out of the scene when the node has nothing else below it, or when the setting RemoveChildren is on. The
// corona takes the place of the node itself with that setting, or when there is nothing else and p_fourth is true.
// A quirk of the original: the search stops at the first node that is no light, so a light after it is not found. A second
// light ends it too, and counts as something else below the node.
// FUNCTION: KNIGHTRIDER 0x004b8ac0
void* CDaviGameObjectCoronaType::Unk0x004b8ac0(
    CDaviRCPtr<CDaviGameState> p_passed, int p_first, int p_second, int p_third, bool p_fourth)
{
    DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_passed.Get()).Text(), Number());
    CDaviIniFile* file = Unk0x004b9510(reinterpret_cast<CDaviIniFile*>(p_first));
    IniSection* section = file->FindSection("CORONA");
    DaviString texture = section->ReadString("Texture", "corona.tga");
    CDaviRCPtr<CUnkCoronaLightNode> light;
    bool single = true;
    for (unsigned int i = 0; i < AsGroup(p_passed.Get())->m_size; i++) {
        CDaviGameState* child = AsGroup(p_passed.Get())->m_children[i];
        if (child) {
            CUnkCoronaLightNode* found = AsLight(child);
            if (found && !light.Get()) {
                light = found;
            }
            else {
                single = false;
                break;
            }
        }
    }
    CDaviGameObjectCorona* corona = new CDaviGameObjectCorona(
        &name, this, p_passed.Get(), texture, reinterpret_cast<CUnkCoronaLevel*>(p_second)->m_unk0x5c);
    bool removeChildren = false;
    corona->Unk0x004b8eb0(file, light.Get(), &removeChildren);
    if (single || removeChildren) {
        if (light.Get()) {
            // Empties the light's row at 0xf0 and takes the light out of the row at 0xf8 of each node in it: STRONGLY
            // SUPPORTED (0x00578d40), it no longer lights any node.
            reinterpret_cast<CUnkTextureNode*>(light.Get())->Unk0x00578d40();
            light->m_parent->Detach(light.Get());
        }
        if (removeChildren || (single && p_fourth)) {
            TakePlace(corona, p_passed.Get());
        }
    }
    return corona;
}
