// Takes the surfaces that the scene of a level brings along for the physics. NiDaviPhysicsStreamable and
// CPhysicalWorldManager are the program's names; the other names are ours.

#include "davi_string.h"

// An object of the engine, as far as it is counted.
class CUnkNiCounted {
public:
    virtual ~CUnkNiCounted();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkNiCountedPtr {
    CUnkNiCountedPtr() : m_object(0) {}
    ~CUnkNiCountedPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkNiCounted* m_object; // 0x00
};

class NiDaviPhysicsStreamable;

class CUnkPhysicsParent {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c(), V30(), V34();
    virtual void V38(), V3c(), V40(), V44(), V48(), V4c();
    virtual NiDaviPhysicsStreamable* V50(const char* p_name); // finds a node below this one
    virtual void V54(), V58(), V5c(), V60(), V64(), V68(), V6c(), V70(), V74(), V78(), V7c(), V80(), V84(), V88();
    virtual void V8c(), V90(), V94(), V98(), V9c();
    virtual CUnkNiCountedPtr Va0(NiDaviPhysicsStreamable* p_child); // takes a child out
};

struct CUnkKeyedText {
    void* Take()
    {
        void* surface = m_surface;
        m_surface = 0;
        return surface;
    }

    void* m_surface;   // 0x00
    DaviString m_name; // 0x04
};

struct CUnkKeyedTexts {
    CUnkKeyedText* m_items; // 0x00
    int m_count;            // 0x04
};

class NiDaviPhysicsStreamable {
public:
    CUnkKeyedText* Unk0x004d2020(int p_index) const; // small_passers.cpp
    int Count() const { return !m_texts ? 0 : m_texts->m_count; }

    char m_unk0x00[0x18];
    CUnkPhysicsParent* m_parent; // 0x18
    char m_unk0x1c[0xe0 - 0x1c];
    CUnkKeyedTexts* m_texts; // 0xe0
};

// As in leaf_methods_three.cpp and game_level_constructor.cpp.
struct CUnkPointXyz {
    CUnkPointXyz(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
};

class CUnkSurfaceOwner {
public:
    void Unk0x004cb160(void* p_surface); // engine_and_menu_constructors.cpp
};

// The manager of the physics, physical_world_shapes.cpp.
class CPhysicalWorldManager {
public:
    void* Unk0x004d09e0(const DaviString& p_name); // name_lookups.cpp: finds an item by its name
    CUnkSurfaceOwner* Unk0x004d0a70(const DaviString& p_name, int p_kind, CUnkPointXyz p_size, CUnkPointXyz p_first);
};

struct CUnkPhysicsView {
    int m_unk0x00[2];
    CUnkPhysicsParent* m_scene; // 0x08
};

// The same object as CDaviGameLevel in game_level_constructor.cpp.
struct CUnkPhysicsLevel {
    CPhysicalWorldManager* Physics() const { return m_physics; }

    char m_unk0x00[0x40];
    CPhysicalWorldManager* m_physics; // 0x40
    char m_unk0x44[0x60 - 0x44];
    CUnkPhysicsView* m_view; // 0x60
};

// Each surface that the physics does not know yet goes to the physics; then the node that brought them leaves the scene.
// FUNCTION: KNIGHTRIDER 0x004b5f10
void Unk0x004b5f10(CUnkPhysicsLevel* p_level)
{
    NiDaviPhysicsStreamable* root = p_level->m_view->m_scene->V50("PhysicsRoot");
    if (root) {
        if (p_level->m_physics) {
            for (int i = 0; i < root->Count(); i++) {
                CUnkKeyedText* text = root->Unk0x004d2020(i);
                if (!p_level->m_physics->Unk0x004d09e0(text->m_name)) {
                    CUnkSurfaceOwner* owner = p_level->Physics()->Unk0x004d0a70(
                        text->m_name, 4, CUnkPointXyz(1.0f, 1.0f, 1.0f), CUnkPointXyz(1.0f, 1.0f, 1.0f));
                    owner->Unk0x004cb160(text->Take());
                }
            }
        }
        root->m_parent->Va0(root);
    }
}
