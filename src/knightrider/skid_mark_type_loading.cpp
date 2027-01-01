// What all skid marks share: the texture, the properties to draw them with and the node that holds them.
// CDaviGameObjectSkidMarkType and the Ni names are the game's (from its RTTI); CUnkPropertyA is its NiZBufferProperty
// (vtable 0x0060e468) and CUnkPropertyB its NiVertexColorProperty (vtable 0x0060e4d8). The others are ours.

#include "corona_and_bolt_nodes.h"
#include "davi_string.h"

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // the path of a file
};

class CUnkBitmaps {
public:
    void* Unk0x0048cbf0(const DaviString& p_path);
};

class CDaviNiTextureCache;

class CUnk0x00500290 {
public:
    CDaviNiTextureCache* Unk0x00500290(); // copy_methods.cpp
};

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp
};

class CUnkNamedParticles {
public:
    void Unk0x0058c460(const char* p_name); // the engine's: sets the name of a node
};

class CTriStrip;
CTriStrip* Unk0x005007e0(void* p_source); // strip_factory.cpp

class CUnkPropertyB : public NiProperty {
public:
    CUnkPropertyB()
    {
        m_unk0x18 = 0;
        m_unk0x1c = 1;
    }
    virtual ~CUnkPropertyB();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    int m_unk0x18; // 0x18
    int m_unk0x1c; // 0x1c
};

class NiAlphaProperty : public NiProperty {
public:
    NiAlphaProperty()
    {
        SetBit(false, 0);
        SetField(6, 0xf, 1);
        SetField(7, 0xf, 5);
        SetBit(false, 9);
        SetField(0, 7, 10);
        m_testReference = 0;
        m_unk0x1c = 1;
    }
    virtual ~NiAlphaProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};

// One map of the texturing property, under the name of ni_texturing_property.h. The RTTI calls it
// NiTexturingProperty::Map (vtable 0x0060e550).
class NiTexturingProperty {
public:
    NiTexturingProperty(); // leaf_getters.cpp
    virtual ~NiTexturingProperty();

    CUnk0x00517f80* Texture() { return reinterpret_cast<CUnk0x00517f80*>(&m_texture); }

    void* m_texture; // 0x04
    int m_unk0x08;   // 0x08
    int m_unk0x0c;   // 0x0c
    int m_unk0x10;   // 0x10
    short m_unk0x14; // 0x14
    short m_unk0x16; // 0x16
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

class CUnkPictureSlots : public CUnkSlotArray<int> {
public:
    NiTexturingProperty* At(unsigned int p_index) const
    {
        return reinterpret_cast<NiTexturingProperty*>(m_base[p_index]);
    }
    void Put(unsigned int p_index, NiTexturingProperty* const& p_picture)
    {
        SetAt(p_index, reinterpret_cast<const int&>(p_picture));
    }
};

// The texturing property itself, LIKELY the program's own NiTexturingProperty.
class CUnkPictureProperty : public NiProperty {
public:
    CUnkPictureProperty(); // 0x0059f4d0, the engine's
    virtual ~CUnkPictureProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    // Without __forceinline the compiler makes a call of it in 0x004ffe60, and the original has it in place.
    __forceinline NiTexturingProperty* Map()
    {
        NiTexturingProperty* map = m_maps.At(0);
        if (!map) {
            map = new NiTexturingProperty;
            m_maps.Put(0, map);
        }
        return map;
    }
    void SetClamping(int p_mode) { Map()->m_unk0x0c = p_mode; }
    void SetTexture(void* p_texture) { Map()->Texture()->Unk0x00517f80(static_cast<CUnkPlain*>(p_texture)); }

    int m_mode;              // 0x18
    bool m_unk0x1c;          // 0x1c
    CUnkPictureSlots m_maps; // 0x20
    int m_unk0x38;           // 0x38
};

class CUnkMarkerNode {
public:
    CUnkMarkerNode(); // 0x00580770, the engine's

    char m_unk0x00[0x110];
};

class NiNode;

// The counted pointer to a node, whose constructor is a call (leaf_getters_100c.cpp).
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050

    NiNode* m_object;
};

typedef void (CUnkCarriedSet::*CUnkAddProperty)(CDaviRCPtr<NiNode>);

class CUnkSkidNode {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void Unk0x60(float p_time, bool p_children); // 0x60

    // The cast only changes the type of the argument, as in bolt_effect.h.
    void AddProperty(void* p_property)
    {
        (m_properties.*reinterpret_cast<CUnkAddProperty>(&CUnkCarriedSet::Unk0x0043b270))(
            static_cast<NiNode*>(p_property));
    }

    char m_unk0x04[0xbc - 0x04];
    CUnkCarriedSet m_properties; // 0xbc
};

// The assignment of all counted pointers here. Without __forceinline the compiler makes calls of it in 0x004ffe60, and the
// original has it in place.
template <class T>
__forceinline void Take(T*& p_place, T* p_object)
{
    if (p_object) {
        reinterpret_cast<CUnkOwnCounted*>(p_object)->m_refCount++;
    }
    if (p_place) {
        reinterpret_cast<CUnkOwnCounted*>(p_place)->Unk0x00403d90();
    }
    p_place = p_object;
}

// The pointer of target_settings.cpp: the linker kept one release for all such pointers.
class CUnkHullPartPtr {
public:
    CUnkHullPartPtr() : m_object(0) {}
    ~CUnkHullPartPtr(); // 0x00490a00

    void* m_object; // 0x00
};

template <class T>
class CUnkPropertyPtr : public CUnkHullPartPtr {
public:
    void operator=(T* p_object) { Take(reinterpret_cast<T*&>(m_object), p_object); }
    T* operator->() const { return static_cast<T*>(m_object); }
};

// A pointer to a texture; its release is the engine's.
class CUnkTexturePointer {
public:
    CUnkTexturePointer() : m_object(0) {}
    ~CUnkTexturePointer(); // 0x0047cc10

    void operator=(void* p_object) { Take(m_object, p_object); }

    void* m_object; // 0x00
};

template <class T>
struct CUnkMemberPtr {
    void operator=(T* p_object) { Take(m_object, p_object); }
    T* operator->() const { return m_object; }

    T* m_object; // 0x00
};

struct CUnkSkidEvent {
    CUnk0x004844c0* Application() const { return m_application; }

    char m_unk0x00[0x08];
    CUnk0x004844c0* m_application; // 0x08
};

class CDaviGameObjectSkidMarkType {
public:
    void Unk0x004ffe60(CUnkSkidEvent* p_event);

    char m_unk0x00[0x3c];
    CUnkMemberPtr<CUnkSkidNode> m_node; // 0x3c
    CUnkMemberPtr<CTriStrip> m_unk0x40; // 0x40
};

// FUNCTION: KNIGHTRIDER 0x004ffe60
void CDaviGameObjectSkidMarkType::Unk0x004ffe60(CUnkSkidEvent* p_event)
{
    CUnkPropertyPtr<CUnkPropertyB> shading;
    CUnkPropertyPtr<NiAlphaProperty> alpha;
    CUnkPropertyPtr<CUnkPictureProperty> picture;
    CUnkPropertyPtr<CUnkPropertyA> depth;
    CUnkTexturePointer texture;

    shading = new CUnkPropertyB;
    shading->m_unk0x1c = 0;
    shading->m_unk0x18 = 1;

    alpha = new NiAlphaProperty;
    alpha->SetBit(true, 0);
    alpha->SetField(6, 0xf, 1);
    alpha->SetField(7, 0xf, 5);
    alpha->SetBit(false, 13);
    alpha->m_unk0x1c = 0;

    texture = reinterpret_cast<CUnkBitmaps*>(reinterpret_cast<CUnk0x00500290*>(this)->Unk0x00500290())
                  ->Unk0x0048cbf0(p_event->Application()->Unk0x004844c0("skidtexture.tga", "bitmaps"));

    picture = new CUnkPictureProperty;
    picture->m_mode = 2;
    picture->SetClamping(1);
    picture->SetTexture(texture.m_object);

    depth = new CUnkPropertyA;
    depth->SetBit(true, 0);
    depth->SetBit(false, 1);

    m_node = reinterpret_cast<CUnkSkidNode*>(new CUnkMarkerNode);
    reinterpret_cast<CUnkNamedParticles*>(m_node.m_object)->Unk0x0058c460("SkidRoot");
    m_node->AddProperty(shading.m_object);
    m_node->AddProperty(alpha.m_object);
    m_node->AddProperty(picture.m_object);
    m_node->AddProperty(depth.m_object);
    reinterpret_cast<CUnkSceneNodeTimer*>(m_node.m_object)->Unk0x0056b1f0();
    m_node->Unk0x60(-1.0f, true);
    m_unk0x40 = Unk0x005007e0(0);
}
