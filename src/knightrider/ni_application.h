#ifndef NI_APPLICATION_H
#define NI_APPLICATION_H

// The application, as its constructor makes it (ni_application_start.cpp) and as it is emptied
// (application_emptying.cpp). The class names that start with CDavi are the game's (from its RTTI); the other names are
// ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// The row of the fonts shares its constructor with this one, which is called (ini_statistics.cpp).
struct IniUse;
template <>
class DaviArray<IniUse*> {
public:
    DaviArray();
    ~DaviArray();

    IniUse** m_items; // 0x00
    int m_count;      // 0x04
    int m_capacity;   // 0x08
};

class CDaviNiFontMgr : public CDaviRC {
public:
    CDaviNiFontMgr() {}
    virtual ~CDaviNiFontMgr();

    DaviArray<IniUse*> m_fonts; // 0x08
};

class CDaviNiFontTextMgr {
public:
    CDaviNiFontTextMgr(int p_unk); // counted_constructors_two.cpp
    virtual ~CDaviNiFontTextMgr();

    char m_unk0x04[0x54 - 0x04];
};

// CDaviNiGeometryCache in the program's RTTI.
class CUnkObject0x00488e60 : public CDaviRC {
public:
    CUnkObject0x00488e60(bool p_first, bool p_second) : m_unk0x14(p_first), m_unk0x15(p_second) {}
    virtual ~CUnkObject0x00488e60(); // geometry_cache_end.cpp

    DaviArray<int> m_cached; // 0x08
    bool m_unk0x14;
    bool m_unk0x15;
    DaviArray<int> m_records; // 0x18
};

class CUnkApplicationPart {
public:
    CUnkApplicationPart(); // rate_display.cpp

    char m_unk0x00[0x1f0];
};

struct CUnkBackColour {
    float m_red;
    float m_green;
    float m_blue;
};

// The base, named after its destructor.
class CUnkBase0x0047edd0 {
public:
    CUnkBase0x0047edd0(void* p_instance, const char* p_title, int p_unk0, int p_unk1, int p_unk2, int p_unk3,
        int p_unk4); // 0x0047d780
    virtual ~CUnkBase0x0047edd0();

    char m_unk0x04[0x30 - 0x04];
    // By value: found by searching.
    void SetBack(CUnkBackColour p_colour) { m_back = p_colour; }

    CUnkBackColour m_back; // 0x30
    char m_unk0x3c[0xd4 - 0x3c];
};

class CUnkEndHolder;
class CUnkEmptiedObject;
class CUnkPurged;

class CDaviNiApplication : public CUnkBase0x0047edd0 {
public:
    CDaviNiApplication(void* p_instance, const DaviString& p_title, const DaviString& p_folder, int p_unk0, int p_unk1);
    virtual ~CDaviNiApplication();
    void Unk0x00483a60(); // lets go of everything
    DaviString Unk0x004843a0(const DaviString& p_name, const DaviString& p_kind); // data_folder_paths.cpp

    DaviString m_title;  // 0xd4
    DaviString m_folder; // 0xd8
    char m_unk0xdc;
    bool m_unk0xdd;
    bool m_unk0xde;
    int m_unk0xe0;
    DaviArray<CUnkPurged*> m_purge;              // 0xe4
    CDaviNiFontMgr m_fonts;                      // 0xf0
    CDaviRCPtr<CDaviRC> m_first;                 // 0x104
    CDaviRCPtr<CUnkObject0x00488e60> m_geometry; // 0x108
    CDaviNiFontTextMgr m_texts;                  // 0x10c
    int m_unk0x160;
    int m_unk0x164;
    int m_unk0x168;
    int m_unk0x16c;
    int m_unk0x170;
    int m_unk0x174;
    int m_unk0x178;
    int m_unk0x17c;
    int m_unk0x180;
    CUnkEndHolder* m_holder;       // 0x184
    CDaviRCPtr<CDaviRC> m_counted; // 0x188
    int m_unk0x18c;                // the constructor does not set it
    CUnkApplicationPart m_part;    // 0x190
    DaviArray<CUnkEmptiedObject*> m_objects; // 0x380
    int m_unk0x38c;
    DaviString m_unk0x390;
    DaviString m_unk0x394;
};

#endif
