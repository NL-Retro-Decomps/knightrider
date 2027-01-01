// Making the sky box of a level. CDaviGameObject, CDaviGameObjectSkyBox, its type, CDaviNiScene and CDaviNiCamera are the
// game's names (from its RTTI), the others are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_sorted_array.h"
#include "davi_string.h"

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type); // game_object_constructor.cpp
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4 - 0x04];
};

class CUnkChained {
public:
    void Unk0x004b7c10(bool p_linked); // small_lists.cpp
};

// The releases of the scene and the camera, and the destructor below, only serve the match: they give the release that is
// put in place as a whole for the two assignments, and the one that calls DeleteThis for the end of the result.
class CDaviNiScene : public CDaviRC {
public:
    // Release, put in place as a whole.
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
};

class CDaviNiCamera : public CDaviRC {
public:
    // As that of the scene.
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
};

// The end of a pointer calls DeleteThis here.
template <>
inline CDaviRCPtr<CDaviNiCamera>::~CDaviRCPtr()
{
    if (m_object) {
        m_object->CDaviRC::Release();
    }
}

// sky_box_camera_taking.cpp and sky_box_scene_loading.cpp describe more of it.
class CDaviGameObjectSkyBoxType {
public:
    CDaviRCPtr<CDaviNiCamera> Unk0x004bd2e0(); // sky_box_camera_taking.cpp: a camera for one box

    char m_unk0x00[0x0c];
    int Number() const { return m_number; }

    int m_number; // 0x0c
    char m_unk0x10[0x40 - 0x10];
    CDaviRCPtr<CDaviNiScene> m_scene; // 0x40
};

class CDaviGameObjectSkyBox : public CDaviGameObject {
public:
    CDaviGameObjectSkyBox(const DaviString& p_name, CDaviGameObjectSkyBoxType* p_type)
        : CDaviGameObject(const_cast<DaviString*>(&p_name), p_type)
    {
        reinterpret_cast<CUnkChained*>(this)->Unk0x004b7c10(true);
    }
    virtual ~CDaviGameObjectSkyBox();

    CDaviRCPtr<CDaviNiScene> m_scene;   // 0xc4
    CDaviRCPtr<CDaviNiCamera> m_camera; // 0xc8
};

class CUnkNamedItem;

// The level: CDaviGameLevel of game_level_constructor.cpp, where the row is m_types.
class CUnkLevelObjects {
public:
    // The type with this name, or none.
    CDaviGameObjectSkyBoxType* Find(const DaviString& p_name)
    {
        int index = m_types.IndexOf(p_name);
        if (index < 0) {
            return 0;
        }
        return reinterpret_cast<CDaviGameObjectSkyBoxType*>(m_types[index]);
    }

    char m_unk0x00[0x18];
    DaviSortedArray<CUnkNamedItem*, DaviString> m_types; // 0x18
};

inline CDaviGameObjectSkyBoxType* FindSkyBox(CUnkLevelObjects* p_level)
{
    DaviString name("SkyBox");
    return p_level->Find(name);
}

// What a camera is given in each frame, as in camera_sky_box_keeping.cpp.
struct CUnkSkySource {
    char m_unk0x00[0x0c];
    CUnkLevelObjects* m_level; // 0x0c
};

// Found by trying: that this is an inline function of its own gives the camera the same place on the stack as in the original.
// As in the original, p_type is read without a test, although the search gives 0 for a type that is not there (0x004bd7b1).
static inline CDaviGameObjectSkyBox* MakeSkyBox(CDaviGameObjectSkyBoxType* p_type)
{
    CDaviGameObjectSkyBox* box = new CDaviGameObjectSkyBox(DaviString::Format("Skybox%d", p_type->Number()), p_type);
    if (p_type->m_scene.Get()) {
        box->m_scene = p_type->m_scene;
        box->m_camera = p_type->Unk0x004bd2e0();
    }
    return box;
}

// FUNCTION: KNIGHTRIDER 0x004bd770
CDaviGameObjectSkyBox* Unk0x004bd770(CUnkSkySource* p_source)
{
    return MakeSkyBox(FindSkyBox(p_source->m_level));
}
