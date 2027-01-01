// Gives a part of a vehicle the adapters that its settings ask for: coronas, sirens and particle systems.
// CVehicleAbstractSFXAdapter is the game's name (from its RTTI), the others are ours.

#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_setting.h"
#include "davi_string.h"

#include <string.h>

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

struct CUnkNodeKind {
    const char* m_name;
    const CUnkNodeKind* m_base;
};

// A node of the engine's tree.
class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();
    virtual const CUnkNodeKind* GetType() const; // vtable+0x04
    virtual void v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34(), v38();
    virtual void v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c();
    virtual void Update(float p_time, int p_unk); // vtable+0x60
    virtual void v64(), v68(), v6c(), v70(), v74(), v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98();
    virtual void Attach(CUnkOwnCounted* p_child, int p_unk); // vtable+0x9c

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkNodeKind* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    void AddRef() { m_refCount++; }
    // The release, as in node_iterators.cpp.
    void Unk0x00403d90()
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    CUnkOwnCounted* Child(unsigned int p_index) const { return m_children[p_index]; }
    unsigned int ChildCount() const { return m_count; }
    const char* Name() { return reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(this)->Unk0x004820c0()); }

    int m_refCount; // 0x04
    char m_unk0x08[0xe4 - 0x08];
    CUnkOwnCounted** m_children; // 0xe4: of a group
    int m_unk0xe8;
    unsigned int m_count; // 0xec
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

static inline CUnkOwnCounted* CastGroup(CUnkOwnCounted* p_node)
{
    return p_node ? (p_node->IsKindOf(&g_unk0x0065cdb0) ? p_node : 0) : 0;
}

template <class T>
class CDaviRCPtr;

class CDaviGameState;

// A counted pointer to a node. The linker kept one copy constructor for all such pointers (0x004b4340).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* Get() const { return m_object; }
    CUnkOwnCounted* operator->() const { return m_object; }

    CUnkOwnCounted* m_object;
};

typedef CDaviRCPtr<CDaviGameState> CUnkNodePtr;

// The end of an item of a row of nodes, which davi_array_adds.cpp has under this name.
class CUnkAddItemC {
public:
    virtual ~CUnkAddItemC();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

template <>
class CDaviRCPtr<CUnkAddItemC> {
public:
    CDaviRCPtr(CUnkAddItemC* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    CDaviRCPtr(const CDaviRCPtr<CUnkAddItemC>& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkAddItemC* Get() const { return m_object; }

    CUnkAddItemC* m_object;
};

typedef CDaviRCPtr<CUnkAddItemC> CUnkChildPtr;

class CUnkFreedItem;
struct IniSection;

// The functions that the linker kept for other rows. The classes are specialized as a whole, so that these stay calls.
template <class T>
class DaviArray;

template <>
class DaviArray<CDaviRCPtr<CUnkFreedItem> > {
public:
    void Reserve(int p_capacity); // 0x00490420
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10
};

class CLeaf0x004a6a80 {
public:
    int* Unk0x004a6a80(int p_index); // leaf_getters_50.cpp: the item of a row
};

template <class T>
inline void DestroyItem(T* p_item)
{
    p_item->~T();
}

template <class T>
inline void DestroyItems(T* p_from, T* p_end)
{
    for (; p_from != p_end; p_from++) {
        DestroyItem(p_from);
    }
}

class CUnkChildRow {
public:
    CUnkChildRow() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkChildRow()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    void Add(const CUnkChildPtr& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkFreedItem> >*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CUnkChildPtr(p_item);
        m_count++;
    }
    int Count() const { return m_count; }

    CUnkChildPtr* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

struct CUnkAdapterPair;
class CUnkLevelObjects;

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp
};

// The file as ini_file.h has it: that one would bring the bodies of the rows.
class CDaviIniFile : public CDaviRC {
public:
    virtual ~CDaviIniFile();

    IniSection* FindSection(const char* p_name) const;
    bool GetBool(IniSection* p_section, const char* p_key, bool p_default) const;
    DaviString ReadString(IniSection* p_section, const char* p_key, const char* p_default) const;
};

class CDaviIniFakeFile : public CDaviIniFile {
public:
    CDaviIniFakeFile(const DaviString& p_name, const DaviString& p_text);

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    char m_unk0x08[0x28 - 0x08];
};

DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default); // scene_node_texts.cpp
DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of a node
DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp: the text of a node
bool Unk0x00514990(void* p_object, CDaviSettingList* p_file, DaviString& p_type); // sound_and_pad_settings.cpp
void* Unk0x0050ac60(
    const DaviString& p_type, const DaviString& p_name, const CUnkAdapterPair& p_pair); // vehicle_adapter_factory.cpp

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
    void Unk0x0056b5b0(); // leaf_methods_three.cpp
};

// What 0x0050ac60 makes: an adapter of a corona, a siren or a particle system. CONFIRMED: in the RTTI this is the base of all
// three, and their vtables (0x0061510c, 0x00615340, 0x0061530c) have the same six slots.
class CVehicleAbstractSFXAdapter : public CDaviRC {
public:
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void Attach(CUnkNodePtr p_node, CDaviIniFile* p_file, CUnkLevelObjects* p_level, int p_application); // vtable+0x14
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp: the object of a counted pointer
};

struct CUnkAdapterPtr {
    CUnkAdapterPtr(CVehicleAbstractSFXAdapter* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    CUnkAdapterPtr(const CUnkAdapterPtr& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkAdapterPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CVehicleAbstractSFXAdapter* m_object;
};

// The row of adapters of a vehicle, at 0x178 of what is shown of it (0x00505c04, a call of 0x00514320). The name
// is that of state_row_add.cpp, which calls the items game states; here they are adapters.
class CUnkStateRow {
public:
    void Unk0x005148b0(CUnkNodePtr p_state); // state_row_add.cpp
    void Unk0x005140f0(
        CUnkNodePtr p_parent, CUnkNodePtr p_node, const CUnkAdapterPair& p_pair, CUnkLevelObjects* p_level, int p_application);
    void Unk0x00514320(CUnkNodePtr p_parent, CUnkNodePtr p_node, CDaviIniFile* p_file, const CUnkAdapterPair& p_pair,
        CUnkLevelObjects* p_level, int p_application);
};
typedef void (CUnkStateRow::*CUnkAddAdapter)(CUnkAdapterPtr p_adapter);

// Found by trying: without this call the compiler releases the parameters in place on the early way out too.
static inline CUnkAddItemC* AsItem(CUnkOwnCounted* p_node) { return reinterpret_cast<CUnkAddItemC*>(p_node); }

// Goes through the groups below a node, but not when the node is "Bip01" or "Bip02". The first is the figure of the driver
// (STRONGLY SUPPORTED: 0x00516c60 looks for "driver" below it), the second that of a passenger (SPECULATIVE).
// That the child is kept in a counted pointer was found by trying, as were the calls for the name, the child and the counts.
// FUNCTION: KNIGHTRIDER 0x005140f0
void CUnkStateRow::Unk0x005140f0(
    CUnkNodePtr p_parent, CUnkNodePtr p_node, const CUnkAdapterPair& p_pair, CUnkLevelObjects* p_level, int p_application)
{
    DaviString name(p_node->Name());
    if (!_strcmpi(name.Text(), "Bip01") || !_strcmpi(name.Text(), "Bip02")) {
        return;
    }
    CUnkChildRow children;
    for (unsigned int i = 0; i < p_node->ChildCount(); i++) {
        CUnkChildPtr child(AsItem(CastGroup(p_node->Child(i))));
        if (child.Get()) {
            children.Add(child);
        }
    }
    for (int j = 0; j < children.Count(); j++) {
        Unk0x00514320(p_parent,
            reinterpret_cast<CUnkNodePtr&>(*reinterpret_cast<CLeaf0x004a6a80*>(&children)->Unk0x004a6a80(j)), 0, p_pair,
            p_level, p_application);
    }
}

// Found by trying: only with this call for the text, and not for the name, the order is that of the original.
static inline DaviString TextOf(const CUnkNodePtr& p_node) { return Unk0x0048df10(p_node.Get()); }

// Makes the adapter for a node when its settings ask for one. Nothing is made unless the level knows the type (0x004b5270)
// and "isSFX" is true. Without p_file the settings are those in the text of the node. With "processChilds" the groups below
// it are done too; a node without a type always has them done.
// FUNCTION: KNIGHTRIDER 0x00514320
void CUnkStateRow::Unk0x00514320(CUnkNodePtr p_parent, CUnkNodePtr p_node, CDaviIniFile* p_file,
    const CUnkAdapterPair& p_pair, CUnkLevelObjects* p_level, int p_application)
{
    DaviString type;
    if (!Unk0x00514990(p_node.Get(), reinterpret_cast<CDaviSettingList*>(p_file), type)) {
        Unk0x005140f0(p_parent, p_node, p_pair, p_level, p_application);
    }
    else {
        bool children;
        if (!p_file) {
            children = Unk0x0048e3d0(p_node.Get(), "general", "processChilds", "false").ToBool();
        }
        else {
            children = reinterpret_cast<CDaviSettingList*>(p_file)
                           ->Unk0x004dc210("general")
                           ->Unk0x004dca10("processChilds", "false")
                           ->Unk0x004dd850()
                           .ToBool();
        }
        if (!reinterpret_cast<CUnk0x004b5270*>(p_level)->Unk0x004b5270(type)) {
            if (children) {
                Unk0x005140f0(p_parent, p_node, p_pair, p_level, p_application);
            }
            return;
        }
        bool effect;
        if (!p_file) {
            effect = Unk0x0048e3d0(p_node.Get(), "general", "isSFX", "false").ToBool();
        }
        else {
            effect = reinterpret_cast<CDaviSettingList*>(p_file)
                         ->Unk0x004dc210("general")
                         ->Unk0x004dca10("isSFX", "false")
                         ->Unk0x004dd850()
                         .ToBool();
        }
        if (!effect) {
            if (children) {
                Unk0x005140f0(p_parent, p_node, p_pair, p_level, p_application);
            }
            return;
        }
        CDaviIniFile* made = 0;
        if (!p_file) {
            made = new CDaviIniFakeFile(Unk0x0048dda0(p_node.Get()), TextOf(p_node));
            p_file = made;
        }
        IniSection* section = p_file->FindSection("general");
        DaviString name = p_file->ReadString(section, "sfxname", "");
        bool moves = p_file->GetBool(section, "movetoroot", true);
        CUnkAdapterPtr adapter(static_cast<CVehicleAbstractSFXAdapter*>(Unk0x0050ac60(type, name, p_pair)));
        if (!adapter.m_object) {
            delete made;
            if (children) {
                Unk0x005140f0(p_parent, p_node, p_pair, p_level, p_application);
            }
            return;
        }
        if (moves) {
            p_parent->Attach(p_node.Get(), 1);
            reinterpret_cast<CUnkSceneNodeTimer*>(p_node.Get())->Unk0x0056b5b0();
            reinterpret_cast<CUnkSceneNodeTimer*>(p_node.Get())->Unk0x0056b1f0();
            p_node->Update(-1.0f, 1);
        }
        reinterpret_cast<CVehicleAbstractSFXAdapter*>(reinterpret_cast<CUnk0x004a6b10*>(&adapter)->Unk0x004a6b10())
            ->Attach(p_node, p_file, p_level, p_application);
        (this->*reinterpret_cast<CUnkAddAdapter>(&CUnkStateRow::Unk0x005148b0))(adapter);
        delete made;
        if (children) {
            Unk0x005140f0(p_parent, p_node, p_pair, p_level, p_application);
        }
    }
}

// For the destructor of the row, which the compiler puts in place at the end of the file: with this depth the end of an item
// stays a call of its deleting destructor, as in the original. The depth was found by trying.
#pragma inline_depth(3)
