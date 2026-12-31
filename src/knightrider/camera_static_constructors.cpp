// Constructors of camera properties that do not move. The class names are the game's (from its RTTI); the member
// names are ours and most of their types are not known.

#include "camera_property_static_base.h"
#include "zeroed.h"

// The scene inside the property; its constructor is in counted_constructors_two.cpp.
class CDaviNiScene {
public:
    CDaviNiScene() throw();

    char m_unk0x00[0x30];
};

// Two shared objects the comparison is handed and lets go of; the first marks itself before it goes.
struct CUnkMarkedSubtitle {
    virtual ~CUnkMarkedSubtitle();
    int m_refs; // 0x04
};

struct CUnkPlainSubtitle {
    virtual ~CUnkPlainSubtitle();
    int m_refs; // 0x04
};

struct CUnkMarkedSubtitleRef {
    ~CUnkMarkedSubtitleRef()
    {
        if (m_object && --m_object->m_refs == 0) {
            m_object->m_refs = -1;
            delete m_object;
        }
    }

    CUnkMarkedSubtitle* m_object;
};

struct CUnkPlainSubtitleRef {
    ~CUnkPlainSubtitleRef()
    {
        if (m_object && --m_object->m_refs == 0) {
            delete m_object;
        }
    }

    CUnkPlainSubtitle* m_object;
};

// FUNCTION: KNIGHTRIDER 0x00409920
int Unk0x00409920(int p_time, CUnkMarkedSubtitleRef p_first, CUnkPlainSubtitleRef p_second, const int* p_start)
{
    if (*p_start > p_time) {
        return -1;
    }
    if (*p_start < p_time) {
        return 1;
    }
    return 0;
}

class CAppCameraPropertyStaticDebugInfo : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticDebugInfo();
    virtual ~CAppCameraPropertyStaticDebugInfo();

    CUnkZeroed<int> m_unk0x0c;
    int m_unk0x10;
    bool m_unk0x14;
};

// FUNCTION: KNIGHTRIDER 0x00404000
CAppCameraPropertyStaticDebugInfo::CAppCameraPropertyStaticDebugInfo()
    : CDaviCameraPropertyStatic(""), m_unk0x10(0), m_unk0x14(false)
{
}

class CAppCameraPropertyStaticKittInfo : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticKittInfo(int p_unk);
    virtual ~CAppCameraPropertyStaticKittInfo();

    bool m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    CUnkZeroed<int> m_unk0x18;
    int m_unk0x1c;
};

// FUNCTION: KNIGHTRIDER 0x00404400
CAppCameraPropertyStaticKittInfo::CAppCameraPropertyStaticKittInfo(int p_unk)
    : CDaviCameraPropertyStatic(""), m_unk0x0c(false), m_unk0x10(0), m_unk0x14(p_unk), m_unk0x1c(0)
{
}

// VTABLE: KNIGHTRIDER 0x0060e590
class CAppCameraPropertyStaticKnightVision : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticKnightVision();
    virtual ~CAppCameraPropertyStaticKnightVision();

    CUnkZeroed<int> m_unk0x0c;
    CUnkZeroed<int> m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
};

// FUNCTION: KNIGHTRIDER 0x00404b10
CAppCameraPropertyStaticKnightVision::CAppCameraPropertyStaticKnightVision()
    : CDaviCameraPropertyStatic(""), m_unk0x14(0), m_unk0x18(0), m_unk0x1c(0), m_unk0x20(0), m_unk0x24(0), m_unk0x28(0), m_unk0x2c(0)
{
}

class CAppCameraPropertyStaticTimeAndLapView : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticTimeAndLapView();
    virtual ~CAppCameraPropertyStaticTimeAndLapView();

    CUnkZeroed<int> m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    bool m_unk0x18;
};

// FUNCTION: KNIGHTRIDER 0x00434990
CAppCameraPropertyStaticTimeAndLapView::CAppCameraPropertyStaticTimeAndLapView()
    : CDaviCameraPropertyStatic(""), m_unk0x10(0), m_unk0x14(0), m_unk0x18(false)
{
}

// Two parts of the class below with constructors of their own. The names are ours.
struct CUnkSubtitleSettings {
    CUnkSubtitleSettings() : m_unk0x4c(0), m_unk0x50(false), m_unk0x51(false), m_unk0x54(0)
    {
        m_unk0x48 = 0.18f;
        m_unk0x58 = true;
    }

    float m_unk0x48;
    int m_unk0x4c;
    bool m_unk0x50;
    bool m_unk0x51;
    int m_unk0x54;
    bool m_unk0x58;
};

struct CUnkSubtitleOrder {
    CUnkSubtitleOrder(int (*p_call)(int, CUnkMarkedSubtitleRef, CUnkPlainSubtitleRef, const int*), bool p_on)
        : m_call(p_call), m_on(p_on)
    {
    }

    int (*m_call)(int, CUnkMarkedSubtitleRef, CUnkPlainSubtitleRef, const int*);
    bool m_on;
};

// VTABLE: KNIGHTRIDER 0x0060e658
class CAppCameraPropertyStaticSubtitles : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticSubtitles();
    virtual ~CAppCameraPropertyStaticSubtitles();

    bool m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
    int m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    CUnkSubtitleOrder m_unk0x40;
    CUnkSubtitleSettings m_unk0x48;
};

// FUNCTION: KNIGHTRIDER 0x00409750
CAppCameraPropertyStaticSubtitles::CAppCameraPropertyStaticSubtitles()
    : CDaviCameraPropertyStatic(""), m_unk0x0c(false), m_unk0x10(0), m_unk0x14(0), m_unk0x18(0), m_unk0x1c(0), m_unk0x20(0), m_unk0x24(0), m_unk0x28(0), m_unk0x2c(0), m_unk0x30(0), m_unk0x34(0), m_unk0x38(0), m_unk0x3c(0), m_unk0x40(Unk0x00409920, true)
{
}

// VTABLE: KNIGHTRIDER 0x0060e444
class CAppCameraPropertyStaticEventView : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticEventView();
    virtual ~CAppCameraPropertyStaticEventView();

    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    DaviString m_unk0x1c;
    char m_unk0x20[4];
    bool m_unk0x24;
};

// FUNCTION: KNIGHTRIDER 0x00403540
CAppCameraPropertyStaticEventView::CAppCameraPropertyStaticEventView()
    : CDaviCameraPropertyStatic(""), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0), m_unk0x18(0), m_unk0x24(false)
{
}

// VTABLE: KNIGHTRIDER 0x0060e5c8
class CAppCameraPropertyStaticTargetInspect : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticTargetInspect();
    virtual ~CAppCameraPropertyStaticTargetInspect();

    bool m_unk0x0c;
    int m_unk0x10;
    CDaviNiScene m_unk0x14;
    int m_unk0x44;
    int m_unk0x48;
    int m_unk0x4c;
    int m_unk0x50;
    int m_unk0x54;
    int m_unk0x58;
    int m_unk0x5c;
    int m_unk0x60;
    int m_unk0x64;
    int m_unk0x68;
    int m_unk0x6c;
    int m_unk0x70;
    int m_unk0x74;
};

// FUNCTION: KNIGHTRIDER 0x00405e60
CAppCameraPropertyStaticTargetInspect::CAppCameraPropertyStaticTargetInspect()
    : CDaviCameraPropertyStatic(""), m_unk0x0c(false), m_unk0x10(0), m_unk0x44(0), m_unk0x48(0), m_unk0x4c(0), m_unk0x50(0), m_unk0x54(0), m_unk0x58(0), m_unk0x5c(0), m_unk0x60(0), m_unk0x64(0), m_unk0x68(0), m_unk0x6c(0), m_unk0x70(0), m_unk0x74(-1)
{
}

// VTABLE: KNIGHTRIDER 0x0060f988
class CAppCameraPropertyStaticMiniMap : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticMiniMap();
    virtual ~CAppCameraPropertyStaticMiniMap();

    bool m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    CDaviNiScene m_unk0x18;
    int m_unk0x48;
    int m_unk0x4c;
    int m_unk0x50;
    int m_unk0x54;
    int m_unk0x58;
    int m_unk0x5c;
    float m_unk0x60;
    int m_unk0x64;
    int m_unk0x68;
    int m_unk0x6c;
    int m_unk0x70;
    int m_unk0x74;
    int m_unk0x78;
    int m_unk0x7c;
    int m_unk0x80;
    int m_unk0x84;
};

// FUNCTION: KNIGHTRIDER 0x00433630
CAppCameraPropertyStaticMiniMap::CAppCameraPropertyStaticMiniMap()
    : CDaviCameraPropertyStatic(""), m_unk0x0c(false), m_unk0x10(0), m_unk0x14(0), m_unk0x48(0), m_unk0x4c(0), m_unk0x50(0), m_unk0x54(0), m_unk0x58(0), m_unk0x5c(0), m_unk0x60(100.0f), m_unk0x64(0), m_unk0x68(0), m_unk0x6c(0), m_unk0x70(0), m_unk0x74(0), m_unk0x78(0), m_unk0x7c(0), m_unk0x80(0), m_unk0x84(0)
{
}
