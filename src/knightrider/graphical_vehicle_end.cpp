// The destructor of CDaviGameObjectGraphicalVehicle. The class names with CDavi are the game's (from its RTTI);
// the other names are ours. CDaviRC is declared here without bodies, so that DeleteThis stays a call.

#pragma inline_depth(3)

#include "davi_array.h"
#include "davi_string.h"

class CDaviRC {
public:
    void DeleteThis();
    void Release();

    virtual ~CDaviRC();

    int Refs() const { return m_refs; }

    int m_refs; // 0x04
};

__forceinline void ReleaseCounted(CDaviRC* p_object)
{
    if (--p_object->m_refs == 0) {
        p_object->DeleteThis();
    }
}

__forceinline void DropCounted(CDaviRC* p_object)
{
    if (p_object) {
        ReleaseCounted(p_object);
    }
}

// Counted like CDaviRC, with the count marked before the object goes.
class CUnkVehicleMarked {
public:
    virtual ~CUnkVehicleMarked();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

// Counted the same way, without the mark.
class CUnkVehicleCounted {
public:
    virtual ~CUnkVehicleCounted();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkOwnCounted {
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

class CFixedProperty;
template <class T>
class CDaviRCPtr {
public:
    ~CDaviRCPtr();

    T* m_object;
};



struct CUnkMenuValue {
    ~CUnkMenuValue()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviRC* m_object;
};
struct CUnkSelfDeleting;

struct IniEntry;
template <>
class DaviArray<IniEntry*> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    IniEntry** m_items; // 0x00
    int m_count;        // 0x04
    int m_capacity;     // 0x08
};

template <>
class DaviArray<CDaviRCPtr<CUnkSelfDeleting> > {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    void* m_items;
    int m_count;
    int m_capacity;
};

template <>
class DaviArray<CUnkMenuValue> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    void* m_items;
    int m_count;
    int m_capacity;
};

void Unk0x004a8db0(CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last); // race_chunk_destructor.cpp

struct CUnkVehicleHeld {
    ~CUnkVehicleHeld()
    {
        Unk0x004a8db0(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

// As DaviArray<int>, written without it, so that the compiler writes the same deleting destructor as in
// row_growth_and_walks.cpp at this inline depth.
struct CUnkNumberRow {
    ~CUnkNumberRow()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnkValueRow : public CUnkNumberRow {
};

class CDaviVehicleLODInfo {
public:
    virtual ~CDaviVehicleLODInfo();

    char m_unk0x04[0x80 - 4];
};

// The object behind a proxy, and what stands between them.
class CUnkVehicleTarget {
public:
    virtual void Delete(int p_flags);

    CDaviRC* m_proxy; // 0x04
};

class CUnkVehicleProxy : public CDaviRC {
public:
    CUnkVehicleTarget* m_object; // 0x08
};

// A pointer that has its object deleted when only one other still keeps it.
struct CUnkVehicleTargetPointer {
    ~CUnkVehicleTargetPointer()
    {
        CUnkVehicleProxy* proxy = reinterpret_cast<CUnkVehicleProxy*>(m_proxy.m_object);
        if (proxy && proxy->m_object) {
            CUnkVehicleTarget* object = proxy->m_object;
            if (object->m_proxy && object->m_proxy->Refs() - 1 == 1) {
                object->Delete(1);
            }
        }
    }

    CDaviRCPtr<CFixedProperty> m_proxy; // 0x00
};

struct CUnkVehicleCountedPointer {
    ~CUnkVehicleCountedPointer()
    {
        if (m_object) {
            ReleaseCounted(m_object);
        }
    }

    void Set(CDaviRC* p_object)
    {
        DropCounted(m_object);
        m_object = p_object;
    }

    void Reset()
    {
        if (m_object) {
            Set(0);
        }
    }

    CDaviRC* m_object;
};

struct CUnkVehicleMarkedPointer {
    ~CUnkVehicleMarkedPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkVehicleMarked* m_object;
};

struct CUnkVehiclePlainPointer {
    ~CUnkVehiclePlainPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkVehicleCounted* m_object;
};

struct CUnkVehicleOwnPointer {
    ~CUnkVehicleOwnPointer()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object;
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xcc - 4];
};

// VTABLE: KNIGHTRIDER 0x00614de4
class CDaviGameObjectGraphicalVehicle : public CDaviGameObject {
public:
    virtual ~CDaviGameObjectGraphicalVehicle();

    DaviArray<CUnkValueRow> m_rows; // 0xcc
    char m_unk0xd8[0x4];
    CUnkVehicleOwnPointer m_own;    // 0xdc
    char m_unk0xe0[0x4];
    DaviArray<IniEntry*> m_entries; // 0xe4
    char m_unk0xf0[0x4];
    CDaviVehicleLODInfo m_lod;                              // 0xf4
    CUnkVehiclePlainPointer m_plain;                        // 0x174
    CUnkVehicleHeld m_counted;                              // 0x178
    char m_unk0x184[0x1a8 - 0x184];
    CUnkVehicleMarkedPointer m_marked;                      // 0x1a8
    DaviArray<CUnkMenuValue> m_values;                      // 0x1ac
    char m_unk0x1b8[0x200 - 0x1b8];
    DaviString m_name;                                      // 0x200
    DaviArray<CDaviRCPtr<CUnkSelfDeleting> > m_selfDeleting; // 0x204
    char m_unk0x210[0x268 - 0x210];
    CUnkVehicleTargetPointer m_target;    // 0x268
    CUnkVehicleCountedPointer m_first;    // 0x26c
    CUnkVehicleCountedPointer m_second;   // 0x270
};

// FUNCTION: KNIGHTRIDER 0x00503320
CDaviGameObjectGraphicalVehicle::~CDaviGameObjectGraphicalVehicle()
{
    if (m_first.m_object) {
        m_first.Set(0);
    }
}

// SYNTHETIC: KNIGHTRIDER 0x00503300
// CDaviGameObjectGraphicalVehicle::`scalar deleting destructor'
