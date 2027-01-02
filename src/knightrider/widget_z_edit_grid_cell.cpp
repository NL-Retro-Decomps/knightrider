// A cell of the grid in which a text is edited. The class names are the game's (from its RTTI); members, functions
// and the other classes are ours. The file sorts late on purpose: the linker keeps the first copy of the shared
// functions, and those of the other files are the ones that match.

#include "davi_array.h"
#include "davi_string.h"

#include <ctype.h>

class CDaviObjectVirtualNoCopy {
public:
    CDaviObjectVirtualNoCopy(); // vehicle_of_cheap_traffic_state.cpp
    // The same, put in place where the original does so; the argument is not used.
    CDaviObjectVirtualNoCopy(int) {}
    virtual ~CDaviObjectVirtualNoCopy() {}
};

class CDaviRC : public CDaviObjectVirtualNoCopy {
public:
    __forceinline CDaviRC() : m_refs(0) {}
    __forceinline CDaviRC(int) : CDaviObjectVirtualNoCopy(0), m_refs(0) {}

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviMenuObject : public CDaviRC {
public:
    CDaviMenuObject(); // director_and_property_steps.cpp
    // The same, put in place where the original does so; the arguments are not used.
    CDaviMenuObject(bool) {}
    CDaviMenuObject(int) : CDaviRC(0) {}
};

class CDaviMenuAnimationManager;

class CDaviMenuAnimationRef : public CDaviMenuObject {
public:
    CDaviMenuAnimationRef() : CDaviMenuObject(false), m_animation(0), m_unk0x0c(false), m_unk0x0d(false), m_unk0x0e(false) {}
    // The one at 0x00491130, which the original calls here.
    CDaviMenuAnimationRef(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e); // member_only_constructors.cpp
    // The same, put in place; the last argument is not used.
    CDaviMenuAnimationRef(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e, int)
        : m_animation(0), m_unk0x0c(p_unk0x0c), m_unk0x0d(p_unk0x0d), m_unk0x0e(p_unk0x0e)
    {
    }

    CDaviMenuAnimationManager* m_animation; // 0x08
    bool m_unk0x0c;                         // 0x0c
    bool m_unk0x0d;                         // 0x0d
    bool m_unk0x0e;                         // 0x0e
};

class CDaviMenuAnimationNameRef : public CDaviMenuAnimationRef {
public:
    CDaviMenuAnimationNameRef(const DaviString& p_name) : m_name(p_name) {}
    // The one at 0x00491160, which the original calls in 0x00499340.
    CDaviMenuAnimationNameRef(const DaviString& p_name, bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e);
    // The same, put in place; the last argument is not used.
    CDaviMenuAnimationNameRef(
        const DaviString& p_name, bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e, char p_here)
        : CDaviMenuAnimationRef(p_unk0x0c, p_unk0x0d, p_unk0x0e), m_name(p_name)
    {
    }
    CDaviMenuAnimationNameRef(const DaviString& p_name, bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e, int p_placed)
        : CDaviMenuAnimationRef(p_unk0x0c, p_unk0x0d, p_unk0x0e, p_placed), m_name(p_name)
    {
    }

    DaviString m_name; // 0x10
};

// A static of another class, named where it is defined.
struct CUnkStatics0x00497820 {
    static DaviString s_unk0x0065aa48;
    static DaviString s_unk0x0065aaa8;
    static DaviString s_unk0x0065aa0c;
};

// VTABLE: KNIGHTRIDER 0x00611a18
class CDaviMenuAnimationEditGridRef : public CDaviMenuAnimationNameRef {
public:
    CDaviMenuAnimationEditGridRef(int p_unk0x14)
        : CDaviMenuAnimationNameRef(CUnkStatics0x00497820::s_unk0x0065aaa8), m_unk0x14(p_unk0x14)
    {
    }

    CDaviMenuAnimationEditGridRef(
        const DaviString& p_name, int p_unk0x14, bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e)
        : CDaviMenuAnimationNameRef(p_name, p_unk0x0c, p_unk0x0d, p_unk0x0e, 'h'), m_unk0x14(p_unk0x14)
    {
    }
    // The same with the constructor of the name called; the last argument is not used.
    CDaviMenuAnimationEditGridRef(
        const DaviString& p_name, int p_unk0x14, bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e, char p_called)
        : CDaviMenuAnimationNameRef(p_name, p_unk0x0c, p_unk0x0d, p_unk0x0e), m_unk0x14(p_unk0x14)
    {
    }
    CDaviMenuAnimationEditGridRef(
        const DaviString& p_name, int p_unk0x14, bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e, int p_placed)
        : CDaviMenuAnimationNameRef(p_name, p_unk0x0c, p_unk0x0d, p_unk0x0e, p_placed), m_unk0x14(p_unk0x14)
    {
    }

    int m_unk0x14; // 0x14
    int m_unk0x18; // 0x18
};

// The rows of pointers that the linker kept one copy of.
struct IniEntry;
struct IniSection;

template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity); // ini_file.cpp
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // ini_file.cpp
};

CDaviMenuAnimationRef** CopyPointers(CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end,
    CDaviMenuAnimationRef** p_to); // davi_menu_animation.cpp

// The row of references of an animation. The original grows it in two ways here.
class CUnkAnimationRefArray {
public:
    void Add(CDaviMenuAnimationRef* p_ref)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity(1));
        }
        new (m_items + m_count) CDaviMenuAnimationRef*(p_ref);
        m_count++;
    }

    void AddCopyingHere(CDaviMenuAnimationRef* p_ref)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = NextCapacity(1);
            CDaviMenuAnimationRef** items =
                (CDaviMenuAnimationRef**) operator new(capacity * sizeof(CDaviMenuAnimationRef*));
            CopyItems(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviMenuAnimationRef*(p_ref);
        m_count++;
    }

    void AddThroughRow(CDaviMenuAnimationRef* p_ref)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviMenuAnimationRef*(p_ref);
        m_count++;
    }

    int NextCapacity(int p_added) const
    {
        int capacity = m_count + (p_added < m_count ? m_count : p_added);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }

    void Reserve(int p_capacity)
    {
        CDaviMenuAnimationRef** items =
            (CDaviMenuAnimationRef**) operator new(p_capacity * sizeof(CDaviMenuAnimationRef*));
        CopyPointers(m_items, m_items + m_count, items);
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }

    CDaviMenuAnimationRef** m_items; // 0x00
    int m_count;                     // 0x04
    int m_capacity;                  // 0x08
};

class CDaviMenuAnimationManager : public CDaviRC {
public:
    CDaviMenuAnimationManager(); // animation_manager.cpp

    void Add(CDaviMenuAnimationRef* p_ref)
    {
        if (p_ref) {
            p_ref->m_animation = this;
            m_refsRow.Add(p_ref);
        }
    }
    void AddCopyingHere(CDaviMenuAnimationRef* p_ref)
    {
        if (p_ref) {
            p_ref->m_animation = this;
            m_refsRow.AddCopyingHere(p_ref);
        }
    }
    void AddThroughRow(CDaviMenuAnimationRef* p_ref)
    {
        if (p_ref) {
            p_ref->m_animation = this;
            m_refsRow.AddThroughRow(p_ref);
        }
    }

    char m_unk0x08[0x1c - 0x08];
    CUnkAnimationRefArray m_refsRow; // 0x1c
    char m_unk0x28[0x34 - 0x28];
};

class CUnkEngineObject {
public:
    virtual ~CUnkEngineObject();

    int m_refs; // 0x04
};

class CUnkEnginePointer {
public:
    CUnkEnginePointer(const CUnkEnginePointer& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    ~CUnkEnginePointer()
    {
        if (m_object && --m_object->m_refs == 0) {
            delete m_object;
        }
    }

    CUnkEngineObject* m_object; // 0x00
};

class CUnkPictureHolder {
public:
    void Unk0x00493920(CUnkEnginePointer p_picture); // cast_getters.cpp
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp
};

class CUnkManagerPointer {
public:
    CUnkManagerPointer() : m_object(0) {}
    ~CUnkManagerPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    void operator=(CDaviMenuAnimationManager* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CDaviMenuAnimationManager* m_object; // 0x00
};

template <class T>
class CDaviRCPtr;
class NiNode;

template <>
class CDaviRCPtr<NiNode> : public CUnkEnginePointer {
public:
    CDaviRCPtr(const CDaviRCPtr<NiNode>& p_other) : CUnkEnginePointer(p_other) {}
};

class CDaviMenuControlEditGridCell : public CDaviMenuObject {
public:
    CDaviMenuControlEditGridCell(CDaviRCPtr<NiNode> p_picture, int p_unk0x10, int p_unk0x14);
    virtual ~CDaviMenuControlEditGridCell() {}

    void Unk0x00497b70(int p_unk);
    void Unk0x00497cd0(int p_unk);

    CUnkManagerPointer m_manager; // 0x08
    CUnkEnginePointer m_picture;  // 0x0c
    int m_unk0x10;                // 0x10
    int m_unk0x14;                // 0x14
    bool m_unk0x18;               // 0x18
    bool m_unk0x19;               // 0x19
};

// FUNCTION: KNIGHTRIDER 0x00497a00
CDaviMenuControlEditGridCell::CDaviMenuControlEditGridCell(
    CDaviRCPtr<NiNode> p_picture, int p_unk0x10, int p_unk0x14)
    : CDaviMenuObject(0), m_picture(p_picture), m_unk0x10(p_unk0x10), m_unk0x14(p_unk0x14), m_unk0x18(false), m_unk0x19(false)
{
    m_manager = new CDaviMenuAnimationManager;
    reinterpret_cast<CUnkPictureHolder*>(reinterpret_cast<CUnk0x004a6b10*>(&m_manager)->Unk0x004a6b10())
        ->Unk0x00493920(m_picture);
}

// FUNCTION: KNIGHTRIDER 0x00497b70
void CDaviMenuControlEditGridCell::Unk0x00497b70(int p_unk)
{
    if (!m_unk0x19) {
        m_unk0x19 = true;
        m_manager.m_object->AddThroughRow(
            new CDaviMenuAnimationEditGridRef(CUnkStatics0x00497820::s_unk0x0065aa48, p_unk, false, false, false));
        m_manager.m_object->Add(
            new CDaviMenuAnimationEditGridRef(CUnkStatics0x00497820::s_unk0x0065aa0c, p_unk, true, true, false, 0));
    }
}

// FUNCTION: KNIGHTRIDER 0x00497cd0
void CDaviMenuControlEditGridCell::Unk0x00497cd0(int p_unk)
{
    if (m_unk0x19) {
        m_unk0x19 = false;
        m_manager.m_object->AddCopyingHere(new CDaviMenuAnimationEditGridRef(p_unk));
    }
}

class CUnkNames2c {
public:
    DaviString Unk0x004a7c90(int p_index) const; // tiny_calls2.cpp
};

// The adding that 0x00499340 calls (row_appends.cpp).
struct CUnkOwnedEntry;
class CUnkRowOwner {
public:
    void Unk0x00490d00(CUnkOwnedEntry* p_entry);
};

class CDaviIniFile;
template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item); // 0x00517fb0, row_appends.cpp
};

static __forceinline void AddByCall(CDaviMenuAnimationManager* p_manager, CDaviMenuAnimationRef* p_ref)
{
    reinterpret_cast<CUnkRowOwner*>(p_manager)->Unk0x00490d00(reinterpret_cast<CUnkOwnedEntry*>(p_ref));
}

static __forceinline void AddThroughCall(CDaviMenuAnimationManager* p_manager, CDaviMenuAnimationRef* p_ref)
{
    if (p_ref) {
        p_ref->m_animation = p_manager;
        reinterpret_cast<DaviArray<CDaviIniFile*>*>(&p_manager->m_refsRow)
            ->Add(reinterpret_cast<CDaviIniFile* const&>(p_ref));
    }
}

class CUnkListener {
public:
    int m_unk0x00;
    int m_refs;                              // 0x04
    void (CUnkListener::*m_method)(int);     // 0x08
    int m_offset;                            // 0x0c
    char* m_target;                          // 0x10
};

class CFixedProperty;
template <class T>
class CDaviRCPtr;

// The linker kept the release of this one for all counting pointers (ini_file_system.cpp).
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr() {}
    ~CDaviRCPtr();

    CUnkListener* m_object; // 0x00
};

// A listener that is held while it is called.
class CUnkHeldListener : public CDaviRCPtr<CFixedProperty> {
public:
    __forceinline CUnkHeldListener(CUnkListener* p_listener)
    {
        m_object = p_listener;
        if (p_listener) {
            p_listener->m_refs++;
        }
    }
    CUnkListener* Get() const { return m_object; }
};

// A property that is a number.
class CUnkNumberValue {
public:
    int Value() const { return m_value; }

    char m_unk0x00[0x34];
    int m_value; // 0x34
};

class CDaviMenuControlEditGrid {
public:
    void Unk0x00499340(char p_character); // makes the cell of a character the current one

    __forceinline int IndexOfItem(char p_character) const
    {
        DaviString items(m_items.Unk0x004a7c90(2));
        for (unsigned int i = 0; i < items.Length(); i++) {
            if (toupper(p_character) == toupper(items.At(i))) {
                return i;
            }
        }
        return -1;
    }
    __forceinline CDaviMenuControlEditGridCell* Cell() const { return m_cells[m_row * m_columns.Value() + m_column]; }

    char m_unk0x00[0x3fc];
    CUnkNames2c m_items; // 0x3fc: "Characters"
    char m_unk0x3fd[0x434 - 0x3fd];
    CUnkNumberValue m_columns; // 0x434: "ColCount"
    char m_unk0x46c[0x4a4 - 0x46c];
    int m_column; // 0x4a4
    int m_row;    // 0x4a8
    CDaviMenuControlEditGridCell** m_cells; // 0x4ac
    char m_unk0x4b0[0x504 - 0x4b0];
    CUnkListener** m_listeners; // 0x504
    int m_listenerCount;          // 0x508
};

// FUNCTION: KNIGHTRIDER 0x00499340
void CDaviMenuControlEditGrid::Unk0x00499340(char p_character)
{
    int index = IndexOfItem(p_character);
    if (index == -1) {
        return;
    }
    int grid = reinterpret_cast<int>(this);
    CDaviMenuControlEditGridCell* cell = Cell();
    if (cell->m_unk0x19) {
        cell->m_unk0x19 = false;
        AddByCall(cell->m_manager.m_object, new CDaviMenuAnimationEditGridRef(
            CUnkStatics0x00497820::s_unk0x0065aaa8, grid, false, false, false, 'c'));
    }
    m_column = index % m_columns.Value();
    m_row = index / m_columns.Value();
    cell = Cell();
    if (!cell->m_unk0x19) {
        cell->m_unk0x19 = true;
        AddThroughCall(cell->m_manager.m_object, new CDaviMenuAnimationEditGridRef(
            CUnkStatics0x00497820::s_unk0x0065aa48, grid, false, false, false, 'c'));
        AddByCall(cell->m_manager.m_object, new CDaviMenuAnimationEditGridRef(
            CUnkStatics0x00497820::s_unk0x0065aa0c, grid, true, true, false, 'c'));
    }
    for (int i = 0; i < m_listenerCount; i++) {
        CUnkHeldListener held(m_listeners[i]);
        CUnkListener* listener = held.Get();
        if (listener) {
            if (listener->m_target && listener->m_method) {
                (reinterpret_cast<CUnkListener*>(listener->m_target + listener->m_offset)->*listener->m_method)(
                    reinterpret_cast<int>(this));
            }
        }
    }
}
