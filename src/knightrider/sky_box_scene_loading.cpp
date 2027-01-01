// Loading the scene of a sky box. CDaviGameObjectSkyBoxType, CDaviNiScene, CDaviRC and CDaviRCPtr are the game's names
// (from its RTTI and its templates), the others are ours. CUnkPropertyA is NiZBufferProperty in the program's RTTI.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "object_types.h"

#include <string.h>

class NiNode;

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050
    CDaviRCPtr(const CDaviRCPtr<NiNode>& p_other);
    ~CDaviRCPtr();

    NiNode* m_object;
};

class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkNiBase {
public:
    CUnkNiBase(); // 0x0058c0f0
    virtual ~CUnkNiBase();

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
};

class CUnkNiProperty : public CUnkNiBase {
public:
    CUnkNiProperty() : m_flags(0) {}

    unsigned short m_flags; // 0x14
};

// As in lazy_properties.cpp, which has its table.
class CUnkPropertyA : public CUnkNiProperty {
public:
    CUnkPropertyA()
    {
        Unk0x004bf8f0(true, 0);
        Unk0x004bf8f0(true, 1);
        m_unk0x18 = 3;
    }
    virtual ~CUnkPropertyA();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void Unk0x004bf8f0(bool p_set, unsigned char p_bit);

    int m_unk0x18; // 0x18
};

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp: puts one in
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
};

struct CUnkSkyNode {
    void Carry(CUnkPropertyA* p_property)
    {
        m_carried.Unk0x0043b270(reinterpret_cast<CUnkPlainCounted*>(p_property));
    }

    char m_unk0x00[0xbc];
    CUnkCarriedSet m_carried; // 0xbc
};

class CDaviNiScene : public CDaviRC {
public:
    CDaviNiScene(); // counted_constructors_two.cpp
    virtual ~CDaviNiScene();

    bool Unk0x0048a290(const DaviString& p_path, DaviString& p_error, void* p_owner); // scene_file_loading.cpp

    CUnkSkyNode* m_scene; // 0x08
    char m_unk0x0c[0x30 - 0x0c];
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp: the object of a counted pointer
};

class CUnk0x00406bf0 {
public:
    int Unk0x00406bf0(); // trivial_methods.cpp: the node of a scene
};

int Unk0x00406c00(CDaviRCPtr<NiNode> p_node, int p_unk0, bool p_unk1); // node_iterators.cpp

int Unk0x00432ac0(int p_unk); // leaf_methods_three.cpp
void Unk0x00432b80();         // leaf_getters_100d.cpp

// LIKELY how the nodes of an object are loaded: 0x00432ac0 puts the value on a stack (0x006593a0) and 0x00432b80 takes it
// off again, around the loading. graphical_object_loading.cpp has it too.
struct CUnkLoadMode {
    CUnkLoadMode(int p_mode) { Unk0x00432ac0(p_mode); }
    ~CUnkLoadMode() { Unk0x00432b80(); }
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // the path of a file
};

struct CUnkTypeSource {
    char m_unk0x00[0x08];
    CUnk0x004844c0* m_paths; // 0x08
};

// The name of a file without its folders.
static inline const char* NameOnly(const char* p_path)
{
    const char* found = strrchr(p_path, '\\');
    if (found) {
        p_path = found + 1;
    }
    found = strrchr(p_path, '/');
    if (found) {
        p_path = found + 1;
    }
    found = strrchr(p_path, ':');
    if (found) {
        p_path = found + 1;
    }
    return p_path;
}

// game_object_types.cpp has the constructor.
class CDaviGameObjectSkyBoxType : public CDaviGameObjectType {
public:
    virtual void VUnk0x04(void* p_source); // vtable+0x04 of 0x00613144

    float m_degrees;                  // 0x34
    float m_height;                   // 0x38
    DaviString m_model;               // 0x3c
    CDaviRCPtr<CDaviNiScene> m_scene; // 0x40
};

// Loads the model of the sky box; when that fails there is no scene. The two lowest flags of its NiZBufferProperty are
// cleared (LIKELY: the sky is drawn without looking at the depth buffer and without changing it).
// Does not match yet: when the loading fails the original jumps to the end, here the end is put there once more.
// FUNCTION: KNIGHTRIDER 0x004bd0e0
void CDaviGameObjectSkyBoxType::VUnk0x04(void* p_source)
{
    DaviString error;
    m_scene = new CDaviNiScene;
    const char* name = NameOnly(m_model.Text());
    {
        DaviString path = static_cast<CUnkTypeSource*>(p_source)->m_paths->Unk0x004844c0(name, "nif");
        CUnkLoadMode mode(2);
        // The third argument is LIKELY a flag: menu_mouse_factory.cpp passes 0 on to the same place.
        if (!m_scene->Unk0x0048a290(path, error, reinterpret_cast<void*>(1))) {
            m_scene = 0;
            return;
        }
    }
    Unk0x00406c00(
        reinterpret_cast<NiNode*>(reinterpret_cast<CUnk0x00406bf0*>(
            reinterpret_cast<CUnk0x004a6b10*>(&m_scene)->Unk0x004a6b10())->Unk0x00406bf0()),
        11, true);
    // As in the original, the result of new is used without a test (0x004bd27d).
    CUnkPropertyA* depth = new CUnkPropertyA;
    depth->m_flags &= ~3;
    m_scene->m_scene->Carry(depth);
    reinterpret_cast<CUnkSceneNodeTimer*>(m_scene->m_scene)->Unk0x0056b1f0();
}
