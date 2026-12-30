// The destructor of CDaviNiApplication. The class name is the game's (from its RTTI); the other names are ours.
// The settings file of the program is saved first.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "ini_file.h"

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

struct CUnkMenuValue;
template <>
class DaviArray<CUnkMenuValue> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    void* m_items;
    int m_count;
    int m_capacity;
};

struct CUnkPurgeResult {
    int m_freed;
    int m_kept;
};

class CUnkPurgeList {
public:
    ~CUnkPurgeList() { Unk0x0048b830(); }

    CUnkPurgeResult Unk0x0048b830(); // leaf_methods_three.cpp

    DaviArray<IniEntry*> m_items; // 0x00
};

// Counted like CDaviRC, with the count marked before the object goes.
class CUnkApplicationMarked {
public:
    virtual ~CUnkApplicationMarked();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkApplicationMarkedPointer {
    ~CUnkApplicationMarkedPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkApplicationMarked* m_object;
};

// Counted the same way, without the mark.
class CUnkApplicationCounted {
public:
    virtual ~CUnkApplicationCounted();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkApplicationCountedPointer {
    ~CUnkApplicationCountedPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkApplicationCounted* m_object;
};

struct CUnkApplicationPointer {
    ~CUnkApplicationPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviRC* m_object;
};

class CUnkApplicationValues {
public:
    virtual ~CUnkApplicationValues() {}

    char m_unk0x04[0x4];
    DaviArray<CUnkMenuValue> m_values; // 0x08
};

class CUnkApplicationMoreValues {
public:
    virtual ~CUnkApplicationMoreValues() {}

    DaviArray<CUnkMenuValue> m_values; // 0x04
    char m_unk0x10[0x4];
    CUnkApplicationPointer m_held; // 0x14
};

struct CUnkApplicationNumbers {
    ~CUnkApplicationNumbers()
    {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    int* m_items;
    int m_count;
    int m_capacity;
};

class CUnkApplicationPart {
public:
    ~CUnkApplicationPart(); // at 0x0047fe90

    char m_unk0x00[0x1f0];
};

// The base, named after its destructor.
class CUnkBase0x0047edd0 {
public:
    virtual ~CUnkBase0x0047edd0(); // at 0x0047edd0

    char m_unk0x04[0xd4 - 4];
};

// VTABLE: KNIGHTRIDER 0x00610dbc
class CDaviNiApplication : public CUnkBase0x0047edd0 {
public:
    virtual ~CDaviNiApplication();

    void Unk0x00483a60();

    DaviString m_unk0xd4;                      // 0xd4
    DaviString m_folder;                       // 0xd8
    char m_unk0xdc[0xe4 - 0xdc];
    CUnkPurgeList m_purge;                     // 0xe4
    CUnkApplicationValues m_values;            // 0xf0
    CUnkApplicationMarkedPointer m_first;      // 0x104
    CUnkApplicationMarkedPointer m_second;     // 0x108
    CUnkApplicationMoreValues m_more;          // 0x10c
    char m_unk0x124[0x188 - 0x10c - sizeof(CUnkApplicationMoreValues)];
    CUnkApplicationCountedPointer m_counted;   // 0x188
    char m_unk0x18c[0x4];
    CUnkApplicationPart m_part;                // 0x190
    DaviArray<int> m_numbers;                  // 0x380
    char m_unk0x38c[0x4];
    DaviString m_unk0x390;                     // 0x390
    DaviString m_unk0x394;                     // 0x394
};

#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x0047fe90
CUnkApplicationPart::~CUnkApplicationPart()
{
}

// STUB: KNIGHTRIDER 0x0047edd0
CUnkBase0x0047edd0::~CUnkBase0x0047edd0()
{
}

// FUNCTION: KNIGHTRIDER 0x004838c0
CDaviNiApplication::~CDaviNiApplication()
{
    CDaviIniDiskFile* file;
    {
        const DaviString& path = reinterpret_cast<CUnk0x004844c0*>(this)->Unk0x004844c0(m_folder, "root");
        file = static_cast<CDaviIniDiskFile*>(CDaviIniFileSystem::OpenDefaultRaw(path));
    }
    file->Save();
    Unk0x00483a60();
}

#pragma auto_inline(on)

// SYNTHETIC: KNIGHTRIDER 0x004838a0
// CDaviNiApplication::`scalar deleting destructor'
