// The particle systems of a graphical vehicle: for collisions, for scratches and for the wheels. The names of the settings and of
// the files are the game's, the other names are ours.

#include "davi_array.h"
#include "davi_string.h"

struct IniSection;

// Of ini_file.h: that one would bring the bodies of the rows.
class CDaviIniFile {
public:
    IniSection* FindSection(const char* p_name) const;
};

class CDaviIniFileSystem {
public:
    CDaviIniFileSystem();

    CDaviIniFile* Open(const DaviString& p_name);
    CDaviIniFile* Open(const DaviString& p_name, bool p_create);

    static CDaviIniFileSystem* Default()
    {
        if (!s_default) {
            s_default = new CDaviIniFileSystem;
        }
        return s_default;
    }

private:
    static CDaviIniFileSystem* s_default;

    char m_unk0x00[0x2c];
};

struct IniEntry;
struct CUnkNamedValues;

// The functions that the linker kept for other rows. The classes are specialized as a whole, so that these stay calls.
template <>
class DaviArray<IniEntry*> {
public:
    void Clear(bool p_free); // 0x004b3c10
};

template <>
class DaviArray<CUnkNamedValues> {
public:
    void Reserve(int p_capacity); // 0x00518960
    void Clear(bool p_free);      // 0x00518a10
};

class CLeaf0x00518940 {
public:
    int Unk0x00518940(int p_unk); // leaf_getters_100b.cpp: the next capacity
};

// A particle system: the name of its settings and the wheels it is for.
class CUnkFlagged {
public:
    CUnkFlagged(const DaviString& p_name, bool p_prepared); // string_holders.cpp
    ~CUnkFlagged() { reinterpret_cast<DaviArray<IniEntry*>*>(&m_wheels)->Clear(true); }

    DaviString m_name; // 0x00
    int* m_wheels;     // 0x04
    int m_count;       // 0x08
    int m_capacity;    // 0x0c
};

// The same, copied by a call.
class CUnkNamedWords {
public:
    CUnkNamedWords(const CUnkNamedWords& p_other); // row_growth_and_walks.cpp

    char m_unk0x00[0x10];
};

void Unk0x004a9290();                              // trivial_methods.cpp
void Unk0x00518300(void* p_items, int p_capacity); // menu_progress_end.cpp

inline void DestroyNumbers(int* p_from, int* p_end)
{
    reinterpret_cast<void (*)(int*, int*)>(Unk0x004a9290)(p_from, p_end);
}

struct CUnkNumberRow {
    ~CUnkNumberRow()
    {
        DestroyNumbers(m_items, m_items + m_count);
        Unk0x00518300(m_items, m_capacity);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// The same, as a row ends it in place.
struct CUnkEndedSystem {
    DaviString m_name;
    CUnkNumberRow m_wheels; // 0x04
};

struct CUnkParticleRow {
    CUnkParticleRow() : m_items(0), m_count(0), m_capacity(0) {}

    void Add(const CUnkFlagged& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CUnkNamedValues>*>(this)->Reserve(
                reinterpret_cast<CLeaf0x00518940*>(this)->Unk0x00518940(m_count + 1));
        }
        new (m_items + m_count) CUnkNamedWords(reinterpret_cast<const CUnkNamedWords&>(p_item));
        m_count++;
    }
    int Count() const { return m_count; }
    const CUnkFlagged& operator[](int p_index) const { return m_items[p_index]; }

    CUnkFlagged* m_items; // 0x00
    int m_count;          // 0x04
    int m_capacity;       // 0x08
};

struct CUnkClearedRow : public CUnkParticleRow {
    ~CUnkClearedRow() { reinterpret_cast<DaviArray<CUnkNamedValues>*>(this)->Clear(true); }
};

// The last of the three rows is ended in place.
struct CUnkEndedRow : public CUnkParticleRow {
    ~CUnkEndedRow()
    {
        DestroyItems(reinterpret_cast<CUnkEndedSystem*>(m_items), reinterpret_cast<CUnkEndedSystem*>(m_items + m_count));
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }
};

struct CUnkVector3 {
    CUnkVector3() {}
    CUnkVector3(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    CUnkVector3 operator-(const CUnkVector3& p_other) const
    {
        return CUnkVector3(x - p_other.x, y - p_other.y, z - p_other.z);
    }

    float x;
    float y;
    float z;
};

// As in node_iterators.cpp, which has the annotation of the function.
class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();

    void Unk0x00403d90()
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    int m_refCount; // 0x04
};

// A node of the engine's tree.
class CUnkShownNode {
public:
    virtual ~CUnkShownNode();

    void AddRef() { m_refCount++; }

    int m_refCount; // 0x04
    char m_unk0x08[0x28 - 0x08];
    float m_radius; // 0x28
    char m_unk0x2c[0x50 - 0x2c];
    CUnkVector3 m_place; // 0x50
};

class CUnkMarkerNode : public CUnkShownNode {
public:
    CUnkMarkerNode(); // maker_factory_methods.cpp

    char m_unk0x5c[0x110 - 0x5c];
};

template <class T>
class CDaviRCPtr;

class CDaviGameState;

// A counted pointer to a node. The linker kept one copy constructor for all such pointers (0x004b4340).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
    ~CDaviRCPtr();

    CUnkShownNode* m_object;
};

typedef CDaviRCPtr<CDaviGameState> CUnkNodePtr;

// The node that is made here.
struct CUnkMadeNode {
    CUnkMadeNode(CUnkShownNode* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkMadeNode()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }

    CUnkShownNode* Get() const { return m_object; }
    CUnkShownNode* operator->() const { return m_object; }

    CUnkShownNode* m_object;
};

// The same, for the systems for collisions, where the original releases by a call. Found by trying: with the local copy of the
// pointer the loop over the wheels reads its items in the order of the original.
struct CUnkReleasedNode {
    CUnkReleasedNode(CUnkShownNode* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkReleasedNode()
    {
        CUnkOwnCounted* object = reinterpret_cast<CUnkOwnCounted*>(m_object);
        if (object) {
            object->Unk0x00403d90();
        }
    }

    CUnkShownNode* m_object;
};

class CUnkNamedParticles {
public:
    void Unk0x0058c460(const char* p_name); // the engine's: sets the name of a node
};

struct CUnkAdapterPair {
    CUnkAdapterPair(int p_first, int p_second) : m_first(p_first), m_second(p_second) {}

    int m_first;
    int m_second;
};

struct CUnkMarkPair;
extern CUnkMarkPair g_unk0x0065bc58; // zeroed_globals_split.cpp

class CUnkLevelObjects;

// The row of adapters of a vehicle.
class CUnkStateRow {
public:
    void Unk0x00514320(CUnkNodePtr p_parent, CUnkNodePtr p_node, CDaviIniFile* p_file, const CUnkAdapterPair& p_pair,
        CUnkLevelObjects* p_level, int p_application); // vehicle_adapter_attaching.cpp

    char m_unk0x00[0x0c];
};

class CUnk0x00502af0 {
public:
    CUnk0x00502af0(); // leaf_methods_three.cpp

    char m_unk0x00[0x0c];
    int m_scratchCount;      // 0x0c
    DaviString m_scratchIni; // 0x10
    char m_unk0x14[0x1c - 0x14];
};

extern CUnk0x00502af0* g_unk0x0065bcc8; // name_table_lookups.cpp

static inline CUnk0x00502af0* Options()
{
    if (!g_unk0x0065bcc8) {
        g_unk0x0065bcc8 = new CUnk0x00502af0;
    }
    return g_unk0x0065bcc8;
}

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: a path
};

// What a vehicle is loaded with, LIKELY CUnkMakeContext of vehicle_alternative_shapes.cpp: both have the application at 0x08 and
// the level at 0x0c. Here the application is a number, as 0x00514320 takes it. That the two are read by calls was found by trying: it gives the order in which the original reads
// them.
struct CUnkLoadContext {
    __forceinline int Application() const { return m_value; }
    __forceinline CUnkLevelObjects* Level() const { return m_level; }

    char m_unk0x00[0x08];
    int m_value;               // 0x08: LIKELY the application, which makes the paths
    CUnkLevelObjects* m_level; // 0x0c
};

// graphical_particle_systems.cpp
void Unk0x005055e0(CDaviIniFile* p_file, IniSection* p_section, CUnkParticleRow* p_systems, bool p_wheels);
DaviString Unk0x00507230(int p_wheel); // driver_and_wheel_methods.cpp: the name of a wheel

// A wheel, as graphical_object_wheels.cpp finds them.
struct CUnkShownWheel {
    CUnkShownNode* m_part; // 0x00
    int m_wheel;           // 0x04: which one
    char m_unk0x08[0x60 - 0x08];
};

class CUnkGraphicalObject {
public:
    void Unk0x005057f0(CDaviIniFile* p_file, CUnkLoadContext* p_context);

    char m_unk0x00[0x100];
    CUnkShownWheel* m_wheels; // 0x100
    int m_wheelCount;         // 0x104
    char m_unk0x108[0x174 - 0x108];
    CUnkNodePtr m_node;      // 0x174
    CUnkStateRow m_adapters; // 0x178
};

// Makes the particle systems of a vehicle, each with a node of its own that gets an adapter. The settings name them in three
// sections. Without the first there is "collision_particles.ini". Without the second, and only when there are systems for
// collisions, the options of the vehicles say which one there is for scratches, and how many; a file of these that cannot be opened
// is passed over. Without the third there are "skid_smoke.ini" and "water_splash.ini" for the wheels 2 and 3 (0x00505500). Those
// get a node for each wheel they are for, at the place of the wheel with its radius plus 2 taken off y (m_radius is LIKELY that)
// and 2 off z.
// Found by trying: one i for the first and the last loop over the systems.
// Does not match yet: the original calls 0x00403d90 for the node of a system for collisions, here it is put in place.
// Two reads of the row of wheels also add their registers in the other order.
// FUNCTION: KNIGHTRIDER 0x005057f0
void CUnkGraphicalObject::Unk0x005057f0(CDaviIniFile* p_file, CUnkLoadContext* p_context)
{
    int made = 0;
    int i;
    {
        CUnkClearedRow systems;
        IniSection* section = p_file->FindSection("collisionparticlesystems");
        if (section) {
            Unk0x005055e0(p_file, section, &systems, false);
        }
        else {
            DaviString name("collision_particles.ini");
            systems.Add(CUnkFlagged(name, false));
        }
        for (i = 0; i < systems.Count(); i++) {
            DaviString path =
                reinterpret_cast<CUnk0x004844c0*>(p_context->Application())->Unk0x004844c0(systems[i].m_name, "vehicle");
            CDaviIniFile* file = CDaviIniFileSystem::Default()->Open(path);
            CUnkReleasedNode node(new CUnkMarkerNode);
            m_adapters.Unk0x00514320(m_node, reinterpret_cast<const CUnkNodePtr&>(node), file,
                reinterpret_cast<const CUnkAdapterPair&>(g_unk0x0065bc58), p_context->Level(), p_context->Application());
            made++;
        }
    }
    {
        CUnkClearedRow systems;
        IniSection* section = p_file->FindSection("ScratchParticleSystems");
        if (section) {
            Unk0x005055e0(p_file, section, &systems, false);
        }
        else if (Options()->m_scratchCount > 0 && made > 0) {
            DaviString name(Options()->m_scratchIni);
            int count = Options()->m_scratchCount;
            for (int i = 0; i < count; i++) {
                systems.Add(CUnkFlagged(name, false));
            }
        }
        if (systems.Count() > 0) {
            for (int i = 0; i < systems.Count(); i++) {
                DaviString path =
                    reinterpret_cast<CUnk0x004844c0*>(p_context->Application())->Unk0x004844c0(systems[i].m_name, "vehicle");
                CDaviIniFile* file = CDaviIniFileSystem::Default()->Open(path, false);
                if (file) {
                    CUnkMadeNode node(new CUnkMarkerNode);
                    m_adapters.Unk0x00514320(m_node, reinterpret_cast<const CUnkNodePtr&>(node), file,
                        reinterpret_cast<const CUnkAdapterPair&>(g_unk0x0065bc58), p_context->Level(), p_context->Application());
                }
            }
        }
    }
    {
        CUnkEndedRow systems;
        IniSection* section = p_file->FindSection("wheelparticlesystems");
        if (section) {
            Unk0x005055e0(p_file, section, &systems, true);
        }
        else {
            {
                DaviString name("skid_smoke.ini");
                systems.Add(CUnkFlagged(name, true));
            }
            {
                DaviString name("water_splash.ini");
                systems.Add(CUnkFlagged(name, true));
            }
        }
        for (i = 0; i < systems.Count(); i++) {
            for (int j = 0; j < m_wheelCount; j++) {
                int wheel = m_wheels[j].m_wheel;
                for (int k = 0; k < systems[i].m_count; k++) {
                    if (systems[i].m_wheels[k] == wheel) {
                        DaviString path = reinterpret_cast<CUnk0x004844c0*>(p_context->Application())
                                              ->Unk0x004844c0(systems[i].m_name, "vehicle");
                        CDaviIniFile* file = CDaviIniFileSystem::Default()->Open(path);
                        CUnkMadeNode node(new CUnkMarkerNode);
                        DaviString name =
                            DaviString::Format("PARTSYS %s %s", Unk0x00507230(wheel).Text(), systems[i].m_name.Text());
                        reinterpret_cast<CUnkNamedParticles*>(node.Get())->Unk0x0058c460(name.Text());
                        CUnkShownNode* part = m_wheels[j].m_part;
                        node->m_place = part->m_place - CUnkVector3(0.0f, part->m_radius + 2.0f, 2.0f);
                        m_adapters.Unk0x00514320(m_node, reinterpret_cast<const CUnkNodePtr&>(node), file,
                            CUnkAdapterPair(j, wheel), p_context->Level(), p_context->Application());
                    }
                }
            }
        }
    }
}
