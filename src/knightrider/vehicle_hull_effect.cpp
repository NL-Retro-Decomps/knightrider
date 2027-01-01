// Gives a vehicle the texture that lies over its hull. CDaviGameObject, CDaviObjectWithRefProp, CDaviObjectRefProp and
// NiTextureEffect are the game's and the engine's names, the others are ours.

#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

class CDaviGameState;

// The counted pointer whose copy is a call. The linker folded such copies into one, and CDaviGameState is the type that it
// has in our symbols (game_state_tree.cpp).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340
    ~CDaviRCPtr()
    {
        if (m_object) {
            reinterpret_cast<CDaviRC*>(m_object)->Release();
        }
    }

    CDaviGameState* m_object;
};

class CDaviObjectRefProp;
class CDaviGameObject;

template <class T>
class CDaviObjectPtr;

// What the look-up of the referred object gives.
template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr(); // 0x0043b680

    CDaviRCPtr<CDaviGameState>& Ref() { return reinterpret_cast<CDaviRCPtr<CDaviGameState>&>(m_ref); }

    void* m_ref; // 0x00
};

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

// 0x004da710 has another return type in object_ref_prop.cpp. Here 0x0043b680 releases the result.
typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*CUnkGetRef)();

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

// A weak pointer to an object: it holds what stands for the object.
struct CUnkObjectHold {
    void Hold(CUnkMarked* p_value) { reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(p_value); }
    void Set(CDaviObjectWithRefProp* p_object)
    {
        if (!p_object) {
            Hold(0);
        }
        else {
            CDaviRCPtr<CDaviGameState> found(
                (p_object->*reinterpret_cast<CUnkGetRef>(&CDaviObjectWithRefProp::Unk0x004da710))().Ref());
            Hold(reinterpret_cast<CUnkMarked*>(found.m_object));
        }
    }

    void* m_ref;
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: lets go of it
};

class CUnkPicture {
public:
    virtual ~CUnkPicture();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPicturePtr {
    void operator=(CUnkPicture* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkPicture* m_object;
};

class NiTextureEffect {
public:
    NiTextureEffect();     // chunk_system_sun.cpp
    void Unk0x0059e170();  // chunk_system_sun.cpp

    void AddRef() { m_refs++; }
    void SetKind(int p_kind) { m_unk0x168 = p_kind; }
    void Set0x16c(int p_value)
    {
        m_unk0x16c = p_value;
        Unk0x0059e170();
    }

    void* m_vtable; // 0x00
    int m_refs;     // 0x04
    char m_unk0x08[0xe0 - 0x08];
    bool m_unk0xe0;
    char m_unk0xe1[0x15c - 0xe1];
    CUnkPicturePtr m_picture; // 0x15c
    int m_unk0x160;
    int m_unk0x164;
    int m_unk0x168;
    int m_unk0x16c;
    char m_unk0x170[0x1a0 - 0x170];
};

struct CUnkEffectPtr {
    void operator=(NiTextureEffect* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }
    NiTextureEffect* operator->() const { return m_object; }

    NiTextureEffect* m_object;
};

class CUnkBitmaps {
public:
    void* Unk0x0048cbf0(const DaviString& p_path); // lighting_settings.cpp
};

struct CUnkHullScene {
    char m_unk0x00[0xb0];
    CUnkBitmaps* m_bitmaps; // 0xb0
};

struct CUnkHullContext {
    char m_unk0x00[0x0c];
    CUnkHullScene* m_scene; // 0x0c
};

int Unk0x0050e630(); // application_settings.cpp: the setting EffectHullType
int Unk0x00484500(); // trivial_methods.cpp: the application

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // hundred_byte_methods.cpp: the file of its settings
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: the path of a file
};

class CUnk0x004ffc80;

class CUnk0x0050e380 {
public:
    void Unk0x0050e4a0(CUnk0x004ffc80* p_unk, int p_value);

    char m_unk0x00[0x20];
    CUnkEffectPtr m_effect; // 0x20
    char m_unk0x24[0x30 - 0x24];
    CUnkObjectHold m_vehicle; // 0x30
};

// Only when the settings of the program ask for it (EffectHullType).
// FUNCTION: KNIGHTRIDER 0x0050e4a0
void CUnk0x0050e380::Unk0x0050e4a0(CUnk0x004ffc80* p_unk, int p_value)
{
    if (Unk0x0050e630() != 1) {
        return;
    }
    m_vehicle.Set(reinterpret_cast<CDaviObjectWithRefProp*>(p_unk));
    m_effect = new NiTextureEffect;
    m_effect->m_unk0xe0 = false;
    m_effect->SetKind(2);
    m_effect->Set0x16c(2);
    m_effect->m_unk0x160 = 1;
    CUnkBitmaps* bitmaps = reinterpret_cast<CUnkHullContext*>(p_value)->m_scene->m_bitmaps;
    DaviString name = reinterpret_cast<IniSection*>(
        reinterpret_cast<CUnk0x00483ec0*>(Unk0x00484500())->Unk0x00483ec0()->Unk0x004dc210("General"))
                          ->GetString("EffectHullBitmap", "e_bonus_repair.tga");
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(name, "bitmaps");
    CUnkPicture* picture = static_cast<CUnkPicture*>(bitmaps->Unk0x0048cbf0(path));
    m_effect->m_picture = picture;
}
