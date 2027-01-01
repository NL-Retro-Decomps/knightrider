// Deleting destructors of classes whose members release themselves. The class names are the game's (from its
// RTTI); the member names are ours and many types are not known. The constructors have no address: they are
// only here so that the compiler writes the virtual tables.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// What the pointers below release. name guessed
class CUnkCounted {
public:
    virtual ~CUnkCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00610ea4
class CDaviNiDeviceDesc : public CDaviRC {
public:
    CDaviNiDeviceDesc();
    virtual ~CDaviNiDeviceDesc() { m_unk0x08 = 0; }

    int m_unk0x08;
    DaviString m_unk0x0c;
};

CDaviNiDeviceDesc::CDaviNiDeviceDesc()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00485ef0
// CDaviNiDeviceDesc::`scalar deleting destructor'

// menu_sound_settings.cpp has the constructor.
class CUnkOpenedText {
public:
    CUnkOpenedText() {}
    CUnkOpenedText(const char* p_path);

    DaviString m_text; // 0x00
    int m_unk0x04;
    bool m_unk0x08;
};

// VTABLE: KNIGHTRIDER 0x00610f58
class CEnvMapModifier : public CDaviRC {
public:
    CEnvMapModifier();
    CEnvMapModifier(const char* p_path, CDaviRC* p_object, int p_unk0, bool p_unk1, bool p_unk2);

    CUnkOpenedText m_unk0x08;
    CDaviRCPtr<CUnkCounted> m_unk0x14;
    int m_unk0x18;
    bool m_unk0x1c;
    bool m_unk0x1d;
};

CEnvMapModifier::CEnvMapModifier()
{
}

// FUNCTION: KNIGHTRIDER 0x0048f1f0
CEnvMapModifier::CEnvMapModifier(const char* p_path, CDaviRC* p_object, int p_unk0, bool p_unk1, bool p_unk2)
    : m_unk0x08(p_path), m_unk0x14(reinterpret_cast<CUnkCounted*>(p_object)), m_unk0x18(p_unk0), m_unk0x1c(p_unk1),
      m_unk0x1d(p_unk2)
{
}

// SYNTHETIC: KNIGHTRIDER 0x0048f240
// CEnvMapModifier::`scalar deleting destructor'

struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkMatrix33 {
    float m_values[9];
};

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp
extern CUnkMatrix33 g_unk0x0065cee0; // defined in small_vectors.cpp

class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value) throw(); // table_lookups.cpp

    void* m_unk0x00;
};

class CVehicleType {
public:
    // VTABLE: KNIGHTRIDER 0x00615268
    class CCreateArgs : public CDaviObjectVirtual {
    public:
        CCreateArgs();

        int m_unk0x04;                      // 0x04: no count of references (0x0040f740 sets it from a table)
        int m_unk0x08;                      // 0x08
        DaviString m_unk0x0c;               // 0x0c
        int m_unk0x10;                      // 0x10
        int m_unk0x14;                      // 0x14
        CDaviRCPtr<CUnkCounted> m_unk0x18;  // 0x18
        CUnkTriple3 m_position;          // 0x1c
        CUnkMatrix33 m_turn;                // 0x28
        int m_unk0x4c;                      // 0x4c
        int m_unk0x50;                      // 0x50
        int m_unk0x54;                      // 0x54
        int m_unk0x58;                      // 0x58
        int m_unk0x5c;                      // 0x5c
        void* m_unk0x60;                    // 0x60
    };
};

// FUNCTION: KNIGHTRIDER 0x0050f4b0
CVehicleType::CCreateArgs::CCreateArgs()
    : m_unk0x04(0), m_unk0x08(0), m_unk0x10(0), m_unk0x14(0), m_position(g_unk0x0065ce60), m_turn(g_unk0x0065cee0),
      m_unk0x4c(-1), m_unk0x50(2), m_unk0x54(0), m_unk0x58(-1), m_unk0x5c(-1),
      m_unk0x60(CUnk0x004cbf90(0).m_unk0x00)
{
}

// SYNTHETIC: KNIGHTRIDER 0x0050f540
// CVehicleType::CCreateArgs::`scalar deleting destructor'

class CDaviGameLevelVizMgr {
public:
    class CEffectCone : public CDaviRC {
    public:
        CEffectCone();

        CDaviRCPtr<CUnkCounted> m_unk0x08;
    };
};

CDaviGameLevelVizMgr::CEffectCone::CEffectCone()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004b6e50
// CDaviGameLevelVizMgr::CEffectCone::`scalar deleting destructor'

class CAppTargetTracker {
public:
    // VTABLE: KNIGHTRIDER 0x0060ede8
    class CTarget : public CDaviRC {
    public:
        CTarget();
        CTarget(int p_unk0x08, int p_unk0x0c, int p_unk0x18, const DaviString& p_unk0x10,
                const DaviString& p_unk0x14, const DaviString& p_unk0x1c);

        int m_unk0x08;
        int m_unk0x0c;
        DaviString m_unk0x10;
        DaviString m_unk0x14;
        int m_unk0x18;
        DaviString m_unk0x1c;
        int m_unk0x20;
        bool m_unk0x24;
        bool m_unk0x25;
        bool m_unk0x26;
    };
};

CAppTargetTracker::CTarget::CTarget()
{
}

// FUNCTION: KNIGHTRIDER 0x0041dc30
CAppTargetTracker::CTarget::CTarget(int p_unk0x08, int p_unk0x0c, int p_unk0x18, const DaviString& p_unk0x10,
                                    const DaviString& p_unk0x14, const DaviString& p_unk0x1c)
    : m_unk0x08(p_unk0x08), m_unk0x0c(p_unk0x0c), m_unk0x10(p_unk0x10), m_unk0x14(p_unk0x14), m_unk0x18(p_unk0x18),
      m_unk0x1c(p_unk0x1c), m_unk0x20(0), m_unk0x25(false), m_unk0x26(true)
{
}

// SYNTHETIC: KNIGHTRIDER 0x0041dca0
// CAppTargetTracker::CTarget::`scalar deleting destructor'
