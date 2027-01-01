// The lighting settings of an object, and the shadow that they ask for. CDaviGameObjectLightingProperty,
// CEffectParticleNiCache and the settings are the game's names; the other classes, the functions and the members are ours.

#include "davi_rc_ptr.h"
#include "davi_rc.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

int Unk0x00484500();

// GLOBAL: KNIGHTRIDER 0x0063b094
const char* g_unk0x0063b094 = "Lighting";
// GLOBAL: KNIGHTRIDER 0x0063b098
const char* g_unk0x0063b098 = "ShadowType";
// GLOBAL: KNIGHTRIDER 0x0063b09c
const char* g_unk0x0063b09c = "ShadowMode";
// GLOBAL: KNIGHTRIDER 0x0063b0a0
const char* g_unk0x0063b0a0 = "Quad";
// GLOBAL: KNIGHTRIDER 0x0063b0a4
const char* g_unk0x0063b0a4 = "Map";
// GLOBAL: KNIGHTRIDER 0x0063b0a8
const char* g_unk0x0063b0a8 = "Volume";

static inline bool IsWord(const DaviString& p_text, const char* p_word)
{
    return strcmpi(p_text.Text(), p_word) == 0;
}

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder);
};

class CUnkBitmaps {
public:
    void* Unk0x0048cbf0(const DaviString& p_path);
};

// The owner makes one of these when it is first asked for the bitmaps.
class CDaviNiTextureCache : public CDaviRC {
public:
    CDaviNiTextureCache() : CDaviRC(), m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0) {}
    virtual ~CDaviNiTextureCache();

    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
};

class CUnkShadowOwner {
public:
    CUnkBitmaps* Unk0x00605990();

    char m_unk0x000[0x258];
    CDaviRCPtr<CDaviNiTextureCache> m_cache; // 0x258
};

struct CUnkShadowDevice {
    char m_unk0x00[0x08];
    void* m_unk0x08; // 0x08
};

class CUnkShadow {
public:
    char m_unk0x00[0x4c];
    float m_width;  // 0x4c
    float m_height; // 0x50
};

class CUnkMapShadow : public CUnkShadow {
public:
    CUnkMapShadow(void* p_bitmap, void* p_device);

    char m_unk0x54[0xd8 - 0x54];
};

class CUnkVolumeShadow : public CUnkShadow {
public:
    CUnkVolumeShadow(const DaviString& p_nif, const DaviString& p_node, float p_minHeight, float p_maxHeight,
        void* p_bitmap, void* p_device);

    char m_unk0x54[0x2e8 - 0x54];
};

struct CUnkShadowSlot {
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
};

class CDaviGameObjectLightingProperty {
public:
    void Unk0x004ba160(CDaviIniFile* p_file);

    char m_unk0x00[0x0c];
    CUnkShadowOwner* m_unk0x0c; // 0x0c
    int m_unk0x10;              // 0x10
    int m_unk0x14;              // 0x14
    CUnkShadow* m_shadow;       // 0x18
    int m_shadowType;           // 0x1c
    int m_shadowMode;           // 0x20
    char m_unk0x24[0x34 - 0x24];
    bool m_receivesLighting;    // 0x34
    char m_unk0x35[0x3c - 0x35];
    CUnkShadowSlot m_slots[2];  // 0x3c
    char m_unk0x54[0x58 - 0x54];
    unsigned int m_maxShadows;  // 0x58
    CUnkShadowDevice* m_unk0x5c; // 0x5c
};

#define VALUE(key, value) category->Unk0x004dca10(key, value)->Unk0x004dd850()

// FUNCTION: KNIGHTRIDER 0x004ba160
void CDaviGameObjectLightingProperty::Unk0x004ba160(CDaviIniFile* p_file)
{
    CDaviSettingCategory* category =
        reinterpret_cast<CDaviSettingCategory*>(p_file->FindSection(g_unk0x0063b094));
    if (category) {
        m_maxShadows = VALUE("MaxNumShadows", "0").ToInt();
        m_receivesLighting = VALUE("ReceiveRuntimeNetImmerseLighting", "0").ToInt() == 1;
        DaviString mode = VALUE(g_unk0x0063b09c, "DynamicTexture");
        if (strcmpi(mode.Text(), "DynamicTexture") == 0) {
            m_shadowMode = 0;
        } else if (strcmpi(mode.Text(), "Quad") == 0) {
            m_shadowMode = 1;
        }
        DaviString type = VALUE(g_unk0x0063b098, g_unk0x0063b0a8);
        if (IsWord(type, g_unk0x0063b0a8)) {
            m_shadowType = 3;
        } else if (IsWord(type, g_unk0x0063b0a4)) {
            m_shadowType = 1;
        } else if (IsWord(type, g_unk0x0063b0a0)) {
            m_shadowType = 2;
        }
    }
    DaviString nif("");
    DaviString node("");
    float minHeight = 0.0f;
    float maxHeight = 0.0f;
    DaviString url("");
    float width = 25.0f;
    float height = 53.0f;
    if (category) {
        VALUE("FakeShadowMapCasterAxis.X", "0").ToFloat();
        VALUE("FakeShadowMapCasterAxis.Y", "1").ToFloat();
        VALUE("FakeShadowMapCasterAxis.Z", "0").ToFloat();
        VALUE("FakeShadowMapCastAxis.X", "0").ToFloat();
        VALUE("FakeShadowMapCastAxis.Y", "0").ToFloat();
        VALUE("FakeShadowMapCastAxis.Z", "-1").ToFloat();
        width = VALUE("FakeShadowMapCasterWidth", "25").ToFloat();
        height = VALUE("FakeShadowMapCasterHeight", "53").ToFloat();
        url = VALUE("FakeShadowMapURL", "");
        nif = VALUE("ShadowNif", "shadow.nif");
        node = VALUE("ShadowNodeName", "ShadowNode");
        minHeight = VALUE("ShadowMinHeight", "40").ToFloat();
        maxHeight = VALUE("ShadowMaxHeight", "100").ToFloat();
    }
    if (m_maxShadows > 2) {
        m_maxShadows = 2;
    }
    m_unk0x14 = m_unk0x10;
    for (int i = 0; i < 2; i++) {
        m_slots[i].m_unk0x00 = 0;
        m_slots[i].m_unk0x04 = 0;
        m_slots[i].m_unk0x08 = 0;
    }
    if (m_shadowType == 2) {
        void* bitmap = 0;
        if (url.Length() != 0) {
            DaviString path =
                reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(url, "Bitmaps");
            bitmap = m_unk0x0c->Unk0x00605990()->Unk0x0048cbf0(path);
        }
        CUnkShadow* shadow = new CUnkMapShadow(bitmap, !m_unk0x5c ? 0 : m_unk0x5c->m_unk0x08);
        shadow->m_width = width;
        shadow->m_height = height;
        m_shadow = shadow;
    } else if (m_shadowType == 3) {
        void* bitmap = 0;
        if (url.Length() != 0) {
            DaviString path =
                reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(url, "Bitmaps");
            bitmap = m_unk0x0c->Unk0x00605990()->Unk0x0048cbf0(path);
        }
        CUnkShadow* shadow = new CUnkVolumeShadow(
            nif, node, minHeight, maxHeight, bitmap, !m_unk0x5c ? 0 : m_unk0x5c->m_unk0x08);
        shadow->m_width = width;
        shadow->m_height = height;
        m_shadow = shadow;
    }
}

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0048cbf0
void* CUnkBitmaps::Unk0x0048cbf0(const DaviString& p_path)
{
    return reinterpret_cast<void*>(0x48cbf0);
}

// FUNCTION: KNIGHTRIDER 0x00605990
CUnkBitmaps* CUnkShadowOwner::Unk0x00605990()
{
    if (!m_cache.Get()) {
        m_cache = new CDaviNiTextureCache;
    }
    return reinterpret_cast<CUnkBitmaps*>(m_cache.Get());
}

// STUB: KNIGHTRIDER 0x006003a0
CUnkMapShadow::CUnkMapShadow(void* p_bitmap, void* p_device)
{
}

// STUB: KNIGHTRIDER 0x00607be0
CUnkVolumeShadow::CUnkVolumeShadow(const DaviString& p_nif, const DaviString& p_node, float p_minHeight,
    float p_maxHeight, void* p_bitmap, void* p_device)
{
}
#pragma auto_inline(on)

// A counted bitmap; letting go of it does not mark it.
class CUnkCountedBitmap {
public:
    virtual void Destroy(int p_free);

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            Destroy(1);
        }
    }

    int m_refs; // 0x04
};

class CUnkHullPart;

class CEffectParticleNiCache {
public:
    CUnkHullPart* Unk0x004f21a0(const DaviString& p_name);
    CUnkHullPart* Unk0x004f2290(CUnkHullPart* p_picture); // particle_picture_properties.cpp

    char m_unk0x00[0x08];
    CUnkBitmaps* m_textures; // 0x08: the CDaviNiTextureCache of object_factories3.cpp (0x004f1fd0)
};

// A name without a folder is looked for among the bitmaps.
// FUNCTION: KNIGHTRIDER 0x004f21a0
CUnkHullPart* CEffectParticleNiCache::Unk0x004f21a0(const DaviString& p_name)
{
    DaviString path(p_name);
    if (!strchr(p_name.Text(), '\\') && !strchr(p_name.Text(), '/') && !strchr(p_name.Text(), ':')) {
        path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(p_name, "bitmaps");
    }
    else {
        path = p_name;
    }
    CDaviRCPtr<CUnkCountedBitmap> bitmap(static_cast<CUnkCountedBitmap*>(m_textures->Unk0x0048cbf0(path)));
    return Unk0x004f2290(reinterpret_cast<CUnkHullPart*>(bitmap.Get()));
}
