// Functions that read the settings of effects and of the vehicle's forces. The setting names are the
// program's texts; the names of the classes, functions and members are ours.

#include "davi_setting.h"
#include "ini_file.h"

#include <string.h>

DaviString Unk0x004f11b0(int p_shape);
int __cdecl Unk0x004f11d0(const DaviString& p_name);

extern DaviString g_unk0x006591e0;
extern DaviString g_unk0x00659378;
extern DaviString g_unk0x00659154;
extern DaviString g_unk0x006591bc;
extern DaviString g_unk0x0065929c;

static inline float ToDegrees(float p_angle)
{
    return p_angle * (180.0f / 3.1415927f);
}

static inline float ToRadians(float p_angle)
{
    return p_angle * (3.1415927f / 180.0f);
}

class CUnk0x004f1220 {
public:
    void Unk0x004f1220(IniSection* p_section);

    char m_unk0x00[8];
    int m_shape;       // 0x08
    float m_minZ;      // 0x0c
    float m_maxZ;      // 0x10
    float m_minY;      // 0x14
    float m_maxY;      // 0x18
    float m_minRadius; // 0x1c
    float m_maxRadius; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004f1220
void CUnk0x004f1220::Unk0x004f1220(IniSection* p_section)
{
    m_shape = Unk0x004f11d0(p_section->ReadString("LaunchShape", Unk0x004f11b0(m_shape)));
    m_minZ = ToRadians(p_section->GetFloat("LaunchAngleFromZMin", ToDegrees(m_minZ)));
    m_maxZ = ToRadians(p_section->GetFloat("LaunchAngleFromZMax", ToDegrees(m_maxZ)));
    m_minY = ToRadians(p_section->GetFloat("LaunchAngleFromYMin", ToDegrees(m_minY)));
    m_maxY = ToRadians(p_section->GetFloat("LaunchAngleFromYMax", ToDegrees(m_maxY)));
    m_minRadius = p_section->GetFloat("LaunchShapeRadiusMin", m_minRadius);
    m_maxRadius = p_section->GetFloat("LaunchShapeRadiusMax", m_maxRadius);
}

class CUnk0x00427270 {
public:
    void Unk0x00427270(CDaviSettingCategory* p_category);

    char m_unk0x00[0x1c];
    float m_unk0x1c; // 0x1c
    float m_unk0x20; // 0x20
    float m_unk0x24; // 0x24
    float m_unk0x28; // 0x28
    float m_unk0x2c; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x00427270
void CUnk0x00427270::Unk0x00427270(CDaviSettingCategory* p_category)
{
    m_unk0x1c = p_category->Unk0x004dca10(g_unk0x006591e0.Text(), "20.0")->Unk0x004dd850().ToFloat();
    m_unk0x20 = p_category->Unk0x004dca10(g_unk0x00659378.Text(), "5.0")->Unk0x004dd850().ToFloat();
    m_unk0x24 = p_category->Unk0x004dca10(g_unk0x00659154.Text(), "5.0")->Unk0x004dd850().ToFloat();
    m_unk0x28 = p_category->Unk0x004dca10(g_unk0x006591bc.Text(), "30.0")->Unk0x004dd850().ToFloat();
    m_unk0x2c = p_category->Unk0x004dca10(g_unk0x0065929c.Text(), "5.0")->Unk0x004dd850().ToFloat();
}

// An object that the next function makes and does not use.
class CUnk0x004ec160 {
public:
    CUnk0x004ec160();

    float m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
    int m_unk0x10;
    bool m_unk0x14;
    bool m_unk0x15;
    bool m_unk0x16;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    float m_unk0x28;
};

void __cdecl Unk0x004ec430(CDaviIniFile* p_file);

class CUnk0x004ebda0 {
public:
    void Unk0x004ebda0(CDaviIniFile* p_file);
};

// FUNCTION: KNIGHTRIDER 0x004ebda0
void CUnk0x004ebda0::Unk0x004ebda0(CDaviIniFile* p_file)
{
    CUnk0x004ec160 unused;
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("Effect");
    {
        DaviString help(
            "The EffectName setting is the ID for (effect-related)nodes in general. It is used to reference 'targets' and 'materials'");
        category->Unk0x004dca10("EffectName", "")->Unk0x004b9a60(help);
    }
    {
        DaviString help(
            "The TargetName identifies a 'target' whose 'effectname' setting equals this value. In case of a bolt, the 'target' is the endpoint of the bolt.");
        category->Unk0x004dca10("TargetName", "")->Unk0x004b9a60(help);
    }
    {
        DaviString help(
            "The SourceName identifies a 'source' whose 'effectname' setting equals this value. In case of a bolt, the 'source' is the startpoint of the bolt.");
        category->Unk0x004dca10("SourceName", "")->Unk0x004b9a60(help);
    }
    Unk0x004ec430(p_file);
}

// An object that counts its users as NetImmerse does (see settings_loaders.cpp).
class CUnkRefObject {
public:
    virtual ~CUnkRefObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A counted pointer that takes a plain pointer.
template <class T>
class CUnkPointer {
public:
    void operator=(T* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    T* m_object;
};

class CUnk0x004bcb50 {
public:
    void Unk0x004bcb50(CUnkRefObject* p_object, CDaviIniFile* p_file, CDaviIniFile* p_geometry);

    bool m_copyTransform;               // 0x00
    bool m_childrenOnly;                // 0x01
    DaviString m_type;                  // 0x04
    DaviString m_fileName;              // 0x08
    DaviString m_objectName;            // 0x0c
    CUnkPointer<CUnkRefObject> m_object; // 0x10
    CUnkPointer<CUnkRefObject> m_unk0x14; // 0x14
    CUnkPointer<CDaviIniFile> m_geometry; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004bcb50
void CUnk0x004bcb50::Unk0x004bcb50(CUnkRefObject* p_object, CDaviIniFile* p_file, CDaviIniFile* p_geometry)
{
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("Replace");
    bool share = category->Unk0x004dca10("ShareGeometry", "1")->Unk0x004dd850().ToBool(true);
    m_type = category->Unk0x004dca10("Type", "")->Unk0x004dd850();
    m_fileName = category->Unk0x004dca10("FileName", "")->Unk0x004dd850();
    m_objectName = category->Unk0x004dca10("ObjectName", "")->Unk0x004dd850();
    m_object = p_object;
    m_unk0x14 = 0;
    m_geometry = share ? p_geometry : 0;
    IniSection* section = reinterpret_cast<IniSection*>(category);
    m_copyTransform = section->GetBoolOrAdd("CopyTransform", m_copyTransform);
    m_childrenOnly = section->GetBoolOrAdd("ReplaceChildrenOnly", m_childrenOnly);
}

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004f11d0
int __cdecl Unk0x004f11d0(const DaviString& p_name)
{
    for (int i = 0; i < 1; i++) {
        int order = _strcmpi(p_name.Text(), Unk0x004f11b0(i).Text());
        if (order == 0) {
            return i;
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004ec160
CUnk0x004ec160::CUnk0x004ec160()
{
    m_unk0x00 = 1.0f;
    m_unk0x04 = 0.5f;
    m_unk0x08 = 1.0f;
    m_unk0x0c = 20.0f;
    m_unk0x10 = 10;
    m_unk0x14 = true;
    m_unk0x15 = false;
    m_unk0x16 = false;
    m_unk0x18 = 1;
    m_unk0x1c = 0;
    m_unk0x20 = 0;
    m_unk0x24 = 0;
    m_unk0x28 = 1.0f;
}

// STUB: KNIGHTRIDER 0x004ec430
void __cdecl Unk0x004ec430(CDaviIniFile* p_file)
{
}
