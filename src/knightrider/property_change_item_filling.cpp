// Filling the item that changes the texture of a shape. CDaviPropertyChangeItem is the game's name (from its RTTI), and
// NiTexturingProperty is short for its NiTexturingProperty::Map (ni_texturing_property.h). The texts are the program's, the
// other names are ours. Much is forced in place here: the original has it so, and the compiler would call it.

#include "davi_array.h"
#include "davi_string.h"

// An object of the engine that counts its holders; its release does not mark the count.
class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: lets go of it
};

template <class T>
class CDaviRCPtr;
class CDaviGameState;
class CUnkFreedItem;

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    void* m_object; // 0x00
};

// A counted pointer with its functions in place.
class CUnkPlainPointer {
public:
    CUnkPlainPointer(CUnkPlainCounted* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    CUnkPlainPointer(const CUnkPlainPointer& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkPlainPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkPlainCounted* m_object; // 0x00
};

// The same with the copy and the release as calls.
template <class T>
class CUnkCalledPointer {
public:
    CUnkCalledPointer(T* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    CUnkCalledPointer(const CUnkCalledPointer<T>& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_other));
    }
    ~CUnkCalledPointer()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }
    void operator=(T* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }

    T* m_object; // 0x00
};

// The rows grow with the functions that the linker kept for other rows.
struct IniSection;

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10
};

template <>
class DaviArray<CDaviRCPtr<CUnkFreedItem> > {
public:
    void Reserve(int p_capacity); // 0x00490420
};

struct CUnkPointerRow {
    __forceinline void MakeRoom()
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkFreedItem> >*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
    }
    __forceinline void Add(const CUnkPlainPointer& p_item)
    {
        MakeRoom();
        new (m_items + m_count) CUnkPlainPointer(p_item);
        m_count++;
    }
    __forceinline void AddByCall(const CUnkCalledPointer<CUnkPlainCounted>& p_item)
    {
        MakeRoom();
        new (m_items + m_count) CUnkCalledPointer<CUnkPlainCounted>(p_item);
        m_count++;
    }

    CUnkPlainPointer* m_items; // 0x00
    int m_count;               // 0x04
    int m_capacity;            // 0x08
};

// One map of a property with pictures.
class NiTexturingProperty {
public:
    virtual ~NiTexturingProperty();

    char m_unk0x04[0x10 - 0x04];
    int m_set; // 0x10: which places in the texture it uses
};

template <class T>
class CUnkSlotArray {
public:
    virtual ~CUnkSlotArray();
    void SetAt(unsigned int p_index, const T& p_element); // counted_slot_arrays.cpp

    T* m_base;              // 0x04
    unsigned int m_maxSize; // 0x08
    unsigned int m_size;    // 0x0c
    unsigned int m_used;    // 0x10
    unsigned int m_growBy;  // 0x14
};

class CUnkPooledRow {
public:
    unsigned int Unk0x00517e50(unsigned int p_index, void* const& p_item); // pooled_row_setting.cpp: sets, and grows
};

class CUnkPictureProperty : public CUnkPlainCounted {
public:
    void Unk0x0059f970(NiTexturingProperty* p_map); // the engine's (own_texture_map.cpp)

    NiTexturingProperty* Map(unsigned int p_index) const
    {
        return reinterpret_cast<NiTexturingProperty*>(m_maps.m_base[p_index]);
    }
    unsigned int ExtraPlaces() const { return m_maps.m_size - 6; }
    __forceinline void SetExtra(unsigned int p_index, NiTexturingProperty* p_map)
    {
        unsigned int index = p_index + 6;
        if (index < m_maps.m_size) {
            NiTexturingProperty* old = Map(index);
            if (old) {
                m_extras--;
            }
            m_maps.SetAt(index, reinterpret_cast<const int&>(p_map));
            if (old) {
                delete old;
            }
        }
        else {
            reinterpret_cast<CUnkPooledRow&>(m_maps).Unk0x00517e50(index, reinterpret_cast<void* const&>(p_map));
            if (p_map) {
                m_extras++;
            }
        }
        Unk0x0059f970(p_map);
    }
    void ClearExtras()
    {
        if (m_extras) {
            for (unsigned int i = 0; i < ExtraPlaces(); i++) {
                SetExtra(i, 0);
            }
        }
    }

    char m_unk0x08[0x20 - 0x08];
    CUnkSlotArray<int> m_maps; // 0x20
    int m_extras;              // 0x38: how many maps there are after the first six
};

class CUnkLoadSource {
public:
    CUnkFreedItem* Unk0x0058be40(); // leaf_methods_three.cpp: a copy
};

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

class CUnkRtti;
extern CUnkRtti g_unk0x0065c948; // leaf_methods_three.cpp: the kind of a property with pictures

static inline CUnkPictureProperty* AsPictures(CUnkPlainCounted* p_property)
{
    return static_cast<CUnkPictureProperty*>(
        reinterpret_cast<CUnkWalker*>(p_property)->Unk0x0043abd0(reinterpret_cast<const CUnkWalked*>(&g_unk0x0065c948))
            ? p_property
            : 0);
}

struct CUnkJoinedPlace;

// The points of a shape, as in scene_shape_joining.cpp.
class CUnkJoinedData {
public:
    CUnkJoinedPlace* Unk0x0057c510(unsigned short p_set); // the engine's: the places in one set of a texture
    void Unk0x0057c540(const CUnkJoinedPlace* p_places);  // the engine's: adds a set

    char m_unk0x00[0x0a];
    unsigned short m_sets; // 0x0a: how many places in a texture a point has
};

// This empty body is not the engine's: it only gives the call a name.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0057c540
// CUnkJoinedData::Unk0x0057c540

void CUnkJoinedData::Unk0x0057c540(const CUnkJoinedPlace* p_places)
{
}
#pragma auto_inline(on)

struct CUnkPropertyLink {
    CUnkPlainCounted* Property() const { return CUnkPlainPointer(m_property).m_object; }
    CUnkPlainCounted* PropertyByCall() const
    {
        return CUnkCalledPointer<CUnkPlainCounted>(
            reinterpret_cast<const CUnkCalledPointer<CUnkPlainCounted>&>(m_property)).m_object;
    }

    CUnkPlainCounted* m_property; // 0x00
    CUnkPropertyLink* m_next;     // 0x04
};

struct CUnkPlace {
    float m_x;
    float m_y;
    float m_z;
};

class CUnkShape : public CUnkPlainCounted {
public:
    __forceinline void AddPlaces(CUnkJoinedData* p_from, int p_set)
    {
        m_data->Unk0x0057c540(p_from->Unk0x0057c510(p_set));
    }

    char m_unk0x08[0x50 - 0x08];
    CUnkPlace m_place; // 0x50
    char m_unk0x5c[0xbc - 0x5c];
    CUnkPropertyLink m_properties; // 0xbc
    char m_unk0xc4[0xe8 - 0xc4];
    CUnkJoinedData* m_data; // 0xe8
};

struct CUnkChildren;
class CUnkNiObject;
CUnkNiObject* Unk0x004c5220(const CUnkChildren* p_node); // leaf_methods_eleven.cpp: the first child that is a shape

static inline CUnkShape* FirstShape(const void* p_node)
{
    return reinterpret_cast<CUnkShape*>(Unk0x004c5220(static_cast<const CUnkChildren*>(p_node)));
}

DaviString Unk0x0048e3d0(
    void* p_unk, const char* p_section, const char* p_key, const char* p_default); // scene_node_texts.cpp

struct CUnkChainOwner;
int Unk0x00502170(CUnkChainOwner* p_owner); // tiny_methods2.cpp: how many effects a node has

struct CUnkEffectOwner;
struct CUnkSceneRefList;
void Unk0x00502190(CUnkEffectOwner* p_owner, CUnkSceneRefList& p_list); // row_adds_of_records.cpp: lists the effects

class CUnk0x004820c0;

class CDaviPropertyChangeItem {
public:
    void Unk0x00501e10(CUnk0x004820c0* p_property, void* p_unk);

    // Copies the places that a map uses from the other shape to a new set of this one, which the map uses from then on. That
    // AddPlaces gets the points and the number of the set apart was found by trying.
    __forceinline void TakePlaces(CUnkShape* p_from, NiTexturingProperty* p_map)
    {
        if (p_map) {
            m_shape.m_object->AddPlaces(p_from->m_data, p_map->m_set);
            p_map->m_set = m_shape.m_object->m_data->m_sets - 1;
        }
    }

    char m_unk0x00[0x0c];
    float m_time;                         // 0x0c: "changeValue"
    CUnkPointerRow m_after;               // 0x10: the properties to change to: 0x00501d20 puts these on when 0x38 is set
    CUnkPointerRow m_before;              // 0x1c: those that the shape has now
    char m_effects[0x0c];                 // 0x28
    CUnkCalledPointer<CUnkShape> m_shape; // 0x34
    bool m_unk0x38;
    bool m_moreEffects; // 0x39
    char m_unk0x3a[2];
    CUnkPlace m_place; // 0x3c
};

// Both arguments are nodes: the first has the shape that changes, the second the shape with the properties to change to. A
// property with pictures is copied, loses the maps after its first six, and its first and third map get places of their own in
// the shape that changes. When the first node has more effects than the second, they are listed and the flag at 0x39 is set.
// The properties are held for a moment only: as in the original, the counted pointer is gone before the property is used.
// FUNCTION: KNIGHTRIDER 0x00501e10
void CDaviPropertyChangeItem::Unk0x00501e10(CUnk0x004820c0* p_property, void* p_unk)
{
    m_time = Unk0x0048e3d0(p_property, "TextureChange", "changeValue", "0.0").ToFloat();
    CUnkShape* other = FirstShape(p_unk);
    m_shape = FirstShape(p_property);
    m_place = reinterpret_cast<CUnkShape*>(p_property)->m_place;
    CUnkPropertyLink* link;
    for (link = &other->m_properties; link; link = link->m_next) {
        CUnkPlainCounted* property = link->PropertyByCall();
        if (property) {
            CUnkPictureProperty* pictures = AsPictures(property);
            if (pictures) {
                CUnkPictureProperty* copy = reinterpret_cast<CUnkPictureProperty*>(
                    reinterpret_cast<CUnkLoadSource*>(pictures)->Unk0x0058be40());
                NiTexturingProperty* first = copy->Map(0);
                TakePlaces(other, first);
                NiTexturingProperty* third = copy->Map(2);
                TakePlaces(other, third);
                copy->ClearExtras();
                m_after.Add(copy);
            }
            else {
                m_after.AddByCall(property);
            }
        }
    }
    for (link = &m_shape.m_object->m_properties; link; link = link->m_next) {
        CUnkPlainCounted* property = link->Property();
        if (property) {
            m_before.Add(property);
        }
    }
    int effects = Unk0x00502170(reinterpret_cast<CUnkChainOwner*>(p_property));
    if (Unk0x00502170(static_cast<CUnkChainOwner*>(p_unk)) < effects) {
        m_moreEffects = true;
        Unk0x00502190(reinterpret_cast<CUnkEffectOwner*>(p_property), reinterpret_cast<CUnkSceneRefList&>(m_effects));
    }
}
