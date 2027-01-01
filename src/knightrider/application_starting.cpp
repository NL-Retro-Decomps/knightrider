// Starting the application, and choosing the display device it starts with. NiApplication, CDaviNiApplication,
// CDaviNiDeviceDesc and CDaviNiDeviceVendor are the program's names (from its RTTI); the other names are ours.

#define DAVI_RC_CALLS_BASE_CONSTRUCTOR

#include "frame_graph.h"
#include "ni_application.h"

class CDaviIniFile;

// As in application_emptying.cpp: ini_file.h describes the row of the fonts in another way.
class CDaviIniFileSystem {
public:
    static CDaviIniFile* OpenDefaultRaw(const DaviString& p_name); // ini_file_system.cpp
};

// The rows grow with the functions that the linker kept for the rows of an ini file.
struct IniEntry;
struct IniSection;

template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity); // 0x0043bd00
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10
};

class CUnkNamedRoot {
public:
    DaviString Unk0x00484060(); // leaf_methods_three.cpp: the path of the settings
};

class CUnkDeviceVendor {
public:
    void Unk0x00485f30(); // leaf_methods_three.cpp: takes the vendor out of the name of the adapter
};

class CUnkModeChoices {
public:
    void Unk0x00485f60(); // display_modes.cpp: notes the sizes and depths
};

class CUnkChoiceList {
public:
    void Unk0x004861e0(); // best_choice.cpp
};

struct CUnkAdapter;

struct CUnkAdapterNode {
    CUnkAdapter* m_adapter;  // 0x00
    CUnkAdapterNode* m_next; // 0x04
};

// The display adapters, as the engine lists them.
struct CUnkAdapterList {
    CUnkAdapter* Next(CUnkAdapterNode*& p_position) const
    {
        if (p_position == 0) {
            return 0;
        }
        CUnkAdapter* adapter = p_position->m_adapter;
        p_position = p_position->m_next;
        return adapter;
    }

    int m_unk0x00;
    CUnkAdapterNode* m_head; // 0x04
};

CUnkAdapterList* Unk0x005bcaa0(); // the engine's

// Its table is annotated in member_destructors_two.cpp.
class CDaviNiDeviceDesc : public CDaviRC {
public:
    CDaviNiDeviceDesc(CUnkAdapter* p_adapter) : m_adapter(p_adapter), m_vendor("Unknown")
    {
        reinterpret_cast<CUnkDeviceVendor*>(this)->Unk0x00485f30();
        reinterpret_cast<CUnkModeChoices*>(this)->Unk0x00485f60();
    }
    virtual ~CDaviNiDeviceDesc() { m_adapter = 0; }

    CUnkAdapter* m_adapter; // 0x08
    DaviString m_vendor;    // 0x0c
    bool m_has[12][2];      // 0x10: display_modes.cpp
};

struct CUnkDeviceRow {
    void Add(CDaviNiDeviceDesc* p_device)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviNiDeviceDesc*(p_device);
        m_count++;
    }

    int NextCapacity(int p_needed) const
    {
        int extra = p_needed - m_count;
        int capacity = m_count + (extra < m_count ? m_count : extra);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }

    CDaviNiDeviceDesc** m_items; // 0x00
    int m_count;                 // 0x04
    int m_capacity;              // 0x08
};

class CDaviNiDeviceVendor : public CDaviRC {
public:
    CDaviNiDeviceVendor(const DaviString& p_name); // counted_constructors_two.cpp
    virtual ~CDaviNiDeviceVendor();

    DaviString m_name;       // 0x08
    CUnkDeviceRow m_devices; // 0x0c
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
};

struct CUnkVendorRow {
    // Forced only for the match: the original has this in place, and the compiler would call it.
    __forceinline void Add(CDaviNiDeviceVendor* p_vendor)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviNiDeviceVendor*(p_vendor);
        m_count++;
    }

    CDaviNiDeviceVendor** m_items; // 0x00
    int m_count;                   // 0x04
    int m_capacity;                // 0x08
};

// The mode to start with. display_mode_change.cpp calls the two numbers a width and a height, but they are indexes:
// 0x00484a90 passes this object on to 0x00484eb0 (display_check.cpp), which looks the width, the height and the bits of
// a pixel up with them. The first flag is LIKELY for a device in hardware: without it 0x00484eb0 takes the vendor's
// "software device". The second is LIKELY for the full screen: without it 0x00484eb0 asks for a "windowed device" and
// 0x00484a90 makes the renderer in another way. display_check.cpp has the names of these two the other way round.
struct CUnkDisplayMode {
    DaviString m_device; // 0x00
    int m_resolution;    // 0x04: 5 is 640 by 480
    int m_depth;         // 0x08: 0 is 16 bits
    bool m_unk0x0c;
    bool m_unk0x0d;
    bool m_unk0x0e;
    bool m_unk0x0f;
};

class NiApplication {
public:
    // The engine's. It calls table+0x80, which makes the camera at 0x08, table+0x84, which starts the renderer
    // (application_renderer_start.cpp), and table+0x7c, which makes the object at 0x04; then it makes a display of the
    // rate (rate_display.cpp) at 0x40. It gives false when one of the three calls does.
    bool Unk0x0047f190();
};

// The functions of the table of CDaviNiApplication (0x00610dbc) that are used here.
struct CUnkStartingSlots {
    // clang-format off
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40();
    // clang-format on
    virtual void Unk0xa4(CDaviNiFontMgr* p_fonts);      // vtable+0xa4
    virtual bool Unk0xa8();                             // vtable+0xa8
    virtual bool Unk0xac();                             // vtable+0xac
    virtual bool Unk0xb0(CDaviIniFile* p_settings);     // vtable+0xb0
    virtual void Unk0xb4();                             // vtable+0xb4
    virtual void Unk0xb8();                             // vtable+0xb8
    virtual void Unk0xbc(CUnkDisplayMode* p_mode);      // vtable+0xbc
    virtual void Unk0xc0();                             // vtable+0xc0
};

class CUnkStartingApplication : public CDaviNiApplication {
public:
    // What follows the class of ni_application.h: with its last member, 0x394, this is a CUnkDisplayMode. They are
    // members of their own only for the match: set through a CUnkDisplayMode, 0x004848a0 comes out different.
    int m_resolution; // 0x398
    int m_depth;      // 0x39c
    bool m_unk0x3a0;
    bool m_unk0x3a1;
    bool m_unk0x3a2;
    bool m_unk0x3a3;

    // An override: table+0x08 of CDaviNiApplication (0x00610dbc) and of CApplication (0x0060eae4). In that place the
    // table of NiApplication (0x00610c94) has 0x0047f190, which this one calls.
    bool Unk0x00483f30();
    void Unk0x004848a0();

    CUnkStartingSlots* Slots() { return reinterpret_cast<CUnkStartingSlots*>(this); }
    CUnkVendorRow& Vendors() { return reinterpret_cast<CUnkVendorRow&>(m_objects); }
    void SetStep(int p_step)
    {
        if (m_unk0xe0 != p_step) {
            m_unk0xe0 = p_step;
        }
    }

    // The vendor with this name, which is made if it is not there.
    CDaviNiDeviceVendor* VendorOf(const DaviString& p_name)
    {
        for (int i = 0; i < Vendors().m_count; i++) {
            if (Vendors().m_items[i]->m_name == p_name) {
                return Vendors().m_items[i];
            }
        }
        CDaviNiDeviceVendor* vendor = new CDaviNiDeviceVendor(p_name);
        Vendors().Add(vendor);
        return vendor;
    }
};

// Lists the display adapters by vendor, lets the application choose, and hands it the mode to start with.
// FUNCTION: KNIGHTRIDER 0x004848a0
void CUnkStartingApplication::Unk0x004848a0()
{
    CUnkAdapterNode* position = Unk0x005bcaa0()->m_head;
    while (position) {
        CUnkAdapter* adapter = Unk0x005bcaa0()->Next(position);
        CDaviNiDeviceDesc* device = new CDaviNiDeviceDesc(adapter);
        VendorOf(device->m_vendor)->m_devices.Add(device);
    }
    for (int i = 0; i < Vendors().m_count; i++) {
        reinterpret_cast<CUnkChoiceList*>(Vendors().m_items[i])->Unk0x004861e0();
    }
    Slots()->Unk0xc0();
    m_unk0x394 = reinterpret_cast<CDaviNiDeviceVendor*>(m_unk0x38c)->m_name;
    m_resolution = 5;
    m_depth = 0;
    m_unk0x3a0 = true;
    m_unk0x3a1 = true;
    m_unk0x3a2 = false;
    m_unk0x3a3 = false;
    Slots()->Unk0xbc(reinterpret_cast<CUnkDisplayMode*>(&m_unk0x394));
}

// Starts the application in four steps, and gives whether that succeeded. The number of the step is kept (0xe0).
// FUNCTION: KNIGHTRIDER 0x00483f30
bool CUnkStartingApplication::Unk0x00483f30()
{
    SetStep(1);
    Unk0x004848a0();
    CDaviIniFile* settings =
        CDaviIniFileSystem::OpenDefaultRaw(reinterpret_cast<CUnkNamedRoot*>(this)->Unk0x00484060());
    // Written with a variable because the original tests the first answer in another way; found by trying.
    bool read = Slots()->Unk0xb0(settings);
    if (read && !Slots()->Unk0xa8()) {
        read = false;
    }
    if (!read) {
        return false;
    }
    SetStep(2);
    if (!reinterpret_cast<NiApplication*>(this)->Unk0x0047f190()) {
        return false;
    }
    SetStep(3);
    Slots()->Unk0xa4(&m_fonts);
    // The object at 0x08 of the application, the camera (frame_graph.h); m_unk0x04 begins at 0x04.
    m_holder = new CUnkEndHolder(*reinterpret_cast<CUnkGraphOwner**>(m_unk0x04 + 4));
    if (!Slots()->Unk0xac()) {
        return false;
    }
    SetStep(4);
    return true;
}
