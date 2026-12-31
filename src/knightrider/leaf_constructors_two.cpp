// Constructors that had no stub yet, and the volume of a sound. The class names without "Unk" are the game's
// (from its RTTI); member names are ours. The bases are declared only as far as needed here.

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "shared_bases.h"
#include "zeroed.h"

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type);
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4 - 4];
};

struct CUnkPlace3 {
    float x;
    float y;
    float z;
};

// VTABLE: KNIGHTRIDER 0x0060f294
class CGOSpawner : public CDaviGameObject {
public:
    virtual ~CGOSpawner();
    CGOSpawner(void* p_name, void* p_type, const CUnkPlace3& p_place, const DaviString& p_target);

    CUnkPlace3 m_place;  // 0xc4
    DaviString m_target; // 0xd0
    CUnkZeroed<int> m_unk0xd4;
    int m_unk0xd8;
    int m_unk0xdc;
    int m_unk0xe0;
};

// FUNCTION: KNIGHTRIDER 0x00425f30
CGOSpawner::CGOSpawner(void* p_name, void* p_type, const CUnkPlace3& p_place, const DaviString& p_target)
    : CDaviGameObject(p_name, p_type), m_unk0xd8(0), m_unk0xdc(0), m_unk0xe0(0)
{
    m_place = p_place;
    m_target = p_target;
}

// VTABLE: KNIGHTRIDER 0x00615fb0
class CAppGameObjectDedicatedType : public CRaceGameObjectEntityType {
public:
    CAppGameObjectDedicatedType(const DaviString& p_name, CDaviRCPtr<CDaviRC> p_data);

    int m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    bool m_unk0x40;
    CDaviRCPtr<CDaviRC> m_data; // 0x44
    int m_unk0x48;
    int m_unk0x4c;
    int m_unk0x50;
    CUnk0x0048f090 m_unk0x54;
    int m_unk0x6c;
    CUnkZeroed<int> m_unk0x70;
    CUnkZeroed<int> m_unk0x74;
};

// FUNCTION: KNIGHTRIDER 0x005291d0
CAppGameObjectDedicatedType::CAppGameObjectDedicatedType(const DaviString& p_name, CDaviRCPtr<CDaviRC> p_data)
    : CRaceGameObjectEntityType(p_name), m_unk0x34(0), m_unk0x38(0), m_unk0x3c(0), m_unk0x40(false),
      m_data(p_data), m_unk0x48(0), m_unk0x4c(0), m_unk0x50(0), m_unk0x6c(0)
{
}

// A counted pointer that writes nothing to the count before the object is deleted.
class CUnkCounted {
public:
    virtual ~CUnkCounted();

    int m_refs; // 0x04
};

class CUnkRef {
public:
    CUnkRef(const CUnkRef& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    ~CUnkRef()
    {
        if (m_object && --m_object->m_refs == 0) {
            delete m_object;
        }
    }

    CUnkCounted* m_object;
};

class CUnkTreeBase : public CDaviObjectVirtual {
public:
    CUnkTreeBase(CUnkRef p_parent, int p_first, int p_second, const DaviString& p_name)
        : m_parent(p_parent), m_first(p_first), m_second(p_second), m_name(p_name)
    {
    }
    CUnkRef m_parent;             // 0x04
    int m_first;                  // 0x08
    int m_second;                 // 0x0c
    DaviString m_name;            // 0x10
};

// VTABLE: KNIGHTRIDER 0x00612450
class CDaviMenuControlTreeNode : public CUnkTreeBase {
public:
    CDaviMenuControlTreeNode(int p_value, CUnkRef p_parent, int p_first, int p_second,
        DaviString p_name);

    int m_unk0x14;
    int m_value; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004a25b0
CDaviMenuControlTreeNode::CDaviMenuControlTreeNode(int p_value, CUnkRef p_parent, int p_first,
    int p_second, DaviString p_name)
    : CUnkTreeBase(p_parent, p_first, p_second, p_name), m_unk0x14(0), m_value(p_value)
{
}

struct CUnkShare {
    int m_unk0x00;
    int m_percent; // 0x04
};

class CUnkShares {
public:
    int Unk0x004d33b0(unsigned int p_mask);

    CUnkShare* m_items; // 0x00
    int m_count;        // 0x04
};

struct CUnkMixer {
    char m_unk0x00[0x10];
    CUnkShares m_shares; // 0x10
    char m_unk0x18[0x34 - 0x18];
    int m_volume; // 0x34
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // the sounds, of car_settings.cpp

class CSndSource {
public:
    int Unk0x004d35c0() const;

    char m_unk0x00[0x0c];
    unsigned int m_groups; // 0x0c
    char m_unk0x10[0x08];
    int m_volume; // 0x18
    char m_unk0x1c[0x1c];
    int m_fade; // 0x38
    char m_unk0x3c[0x08];
    int m_distance; // 0x44
};

// The volume in percent that the source has now.
// FUNCTION: KNIGHTRIDER 0x004d35c0
int CSndSource::Unk0x004d35c0() const
{
    CUnkMixer* mixer = reinterpret_cast<CUnkMixer*>(g_unk0x0065b5f4);
    int volume = m_fade * m_volume / 100 * m_distance / 100 * mixer->m_volume / 100;
    int groups = m_groups;
    return mixer->m_shares.Unk0x004d33b0(groups) * volume / 100;
}

inline void GiveBack(void* p_block, int p_size)
{
    DaviMemory::Get()->Free(p_block, p_size);
}

// A row of counted pointers that gives its memory back to the pool.
struct CUnkPooledRefs {
    void Unk0x004d8810();

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004d8810
void CUnkPooledRefs::Unk0x004d8810()
{
    DestroyItems(m_items, m_items + m_count);
    int capacity = m_capacity;
    GiveBack(m_items, capacity * sizeof(CDaviRCPtr<CDaviRC>));
    m_capacity = 0;
    m_count = 0;
    m_items = 0;
}
#pragma auto_inline(on)

class CVoiceManager {
public:
    virtual ~CVoiceManager(); // voice_manager_destructor.cpp

    char m_unk0x04[0x28];
};

// Sixty-four names, the voices and a row of counted pointers, taken apart by hand.
class CUnk0x004d6c80 {
public:
    ~CUnk0x004d6c80();

    char m_unk0x00[0x20];
    char m_names[64 * sizeof(DaviString)]; // 0x20: DaviString[64]
    char m_unk0x120[0x268 - 0x120];
    char m_voices[0x294 - 0x268]; // 0x268: CVoiceManager
    CUnkPooledRefs m_objects;     // 0x294
};

// FUNCTION: KNIGHTRIDER 0x004d6c80
CUnk0x004d6c80::~CUnk0x004d6c80()
{
    m_objects.Unk0x004d8810();
    reinterpret_cast<CVoiceManager*>(m_voices)->CVoiceManager::~CVoiceManager();
    DaviString* name = reinterpret_cast<DaviString*>(m_unk0x120);
    for (int i = 64; i > 0; i--) {
        (--name)->~DaviString();
    }
}
