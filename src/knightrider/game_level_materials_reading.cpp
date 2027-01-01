// Reads the materials of a level from material.ini. CDaviGameLevelMaterialHandler and CPhysicalMaterial are the game's
// names (from its RTTI); the other names are ours.

#include "davi_string.h"
#include "ini_file.h"

class CPhysicalMaterial;

// GLOBAL: KNIGHTRIDER 0x0063b088
const char* g_unk0x0063b088 = "DefaultMaterial";

// The physics of a level, as far as it holds the materials.
class CUnkMaterialShelf {
public:
    CPhysicalMaterial* Unk0x004d1010(
        const DaviString& p_name, float p_friction, float p_elasticity); // batched_deleting_destructors.cpp
};

// The same class as CDaviGameLevelMaterialHandler below: material_reader.cpp names it so.
class CUnkMaterialReader {
public:
    void Unk0x004b5a70(CDaviIniFile* p_file); // material_reader.cpp
};

// The base is CDaviRC in the program (RTTI). With the one of davi_rc.h the compiler calls a base constructor that the
// original does not call here, so its shape is written out.
class CUnkHandlerBase {
public:
    CUnkHandlerBase() : m_refs(0) {}
    virtual ~CUnkHandlerBase();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00612ce0
class CDaviGameLevelMaterialHandler : public CUnkHandlerBase {
public:
    CDaviGameLevelMaterialHandler(CUnkMaterialShelf* p_shelf)
    {
        m_shelf = p_shelf;
        m_shelf->Unk0x004d1010(g_unk0x0063b088, 1.0f, 0.4f);
    }
    virtual CPhysicalMaterial* MakeMaterial(
        CDaviIniFile* p_file, const DaviString& p_name, float p_friction,
        float p_elasticity); // batched_deleting_destructors.cpp

    CUnkMaterialShelf* m_shelf; // 0x08
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // the path of a file
};

struct CUnkMaterialsEvent {
    int m_unk0x00[2];
    CUnk0x004844c0* m_application; // 0x08
};

// The same object as CDaviGameLevel in game_level_constructor.cpp.
class CUnkInitializer {
public:
    void Unk0x004b4bf0(void* p_unk);

    char m_unk0x00[0x40];
    CUnkMaterialShelf* m_physics;                         // 0x40
    CDaviRCPtr<CDaviGameLevelMaterialHandler> m_materials; // 0x44
};

// FUNCTION: KNIGHTRIDER 0x004b4bf0
void CUnkInitializer::Unk0x004b4bf0(void* p_unk)
{
    if (m_physics) {
        if (!m_materials.Get()) {
            m_materials = new CDaviGameLevelMaterialHandler(m_physics);
        }
        DaviString path = static_cast<CUnkMaterialsEvent*>(p_unk)->m_application->Unk0x004844c0("material.ini", "ini");
        CDaviRCPtr<CDaviIniFile> file = CDaviIniFileSystem::Default()->OpenCounted(path);
        reinterpret_cast<CUnkMaterialReader*>(m_materials.Get())->Unk0x004b5a70(file.Get());
    }
}
