// Gives the property of a shadow map its picture. CDaviNiDynamicShadowMap, NiTextureEffect and NiTexturingProperty are the
// game's and the engine's names, the others are ours.

class CUnkRtti {
public:
    const char* m_name;
    CUnkRtti* m_base; // 0x04
};

extern CUnkRtti g_unk0x0065c948; // leaf_methods_three.cpp: the kind of a property with pictures

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: lets go of it
};

class CUnkNiTexture {
public:
    virtual ~CUnkNiTexture();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkTexturePointer {
public:
    CUnkTexturePointer(CUnkNiTexture* p_object); // screen_polygon_item.cpp: 0x0047c9d0

    // The program has the assignment as a call and, twice, in place.
    void Set(CUnkNiTexture* p_object)
    {
        reinterpret_cast<CUnk0x00517f80*>(this)->Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_object));
    }
    void operator=(CUnkNiTexture* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }
    void Take(CUnkNiTexture* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkNiTexture* m_object; // 0x00
};

// One map of the property; ni_texturing_property.h says more of the name.
class NiTexturingProperty {
public:
    NiTexturingProperty() : m_texture(0)
    {
        m_texture.Set(0);
        m_unk0x08 = 3;
        m_unk0x0c = 0;
        m_unk0x10 = 0;
        m_unk0x14 = 0;
        m_unk0x16 = -75;
    }
    virtual ~NiTexturingProperty();

    CUnkTexturePointer m_texture; // 0x04
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    short m_unk0x14;
    short m_unk0x16;
};

template <class T>
class CUnkSlotArray {
public:
    virtual ~CUnkSlotArray();
    void SetAt(unsigned int p_index, const T& p_element); // counted_slot_arrays.cpp
    T GetAt(unsigned int p_index) const { return m_base[p_index]; }

    T* m_base; // 0x04
    unsigned int m_maxSize;
    unsigned int m_size;
    unsigned int m_used;
    unsigned int m_growBy;
};

class CUnkPictureProperty {
public:
    virtual ~CUnkPictureProperty();
    virtual const CUnkRtti* GetKind() const;

    void SetTexture(CUnkNiTexture* p_texture) { Map()->m_texture = p_texture; }

    // The first map, made when it is first asked for.
    NiTexturingProperty* Map()
    {
        NiTexturingProperty* map = reinterpret_cast<NiTexturingProperty*>(m_maps.GetAt(0));
        if (!map) {
            map = new NiTexturingProperty;
            m_maps.SetAt(0, reinterpret_cast<const int&>(map));
        }
        return map;
    }

    int m_unk0x04[7];
    CUnkSlotArray<int> m_maps; // 0x20
};

static inline bool IsKindIn(const CUnkPictureProperty* p_object, const void* p_kind)
{
    for (const CUnkRtti* kind = p_object->GetKind(); kind; kind = kind->m_base) {
        if (kind == p_kind) {
            return true;
        }
    }
    return false;
}

static inline CUnkPictureProperty* CastKind(const void* p_kind, CUnkPictureProperty* p_object)
{
    return p_object ? (IsKindIn(p_object, p_kind) ? p_object : 0) : 0;
}

struct CUnkWalkControl;
class CUnkWalkThing {
public:
    CUnkWalkControl* Unk0x0056ae80(int p_kind); // node_fading.cpp: the property of one kind
};

class NiTextureEffect {
public:
    void SetPicture(CUnkNiTexture* p_picture) { m_picture.Take(p_picture); }

    char m_unk0x00[0x15c];
    CUnkTexturePointer m_picture; // 0x15c
};

class CDaviNiDynamicShadowMap {
public:
    void Unk0x006027c0();

    char m_unk0x00[0x4c];
    NiTextureEffect* m_effect; // 0x4c
    int m_unk0x50;
    CUnkWalkThing* m_node;    // 0x54
    CUnkNiTexture* m_picture; // 0x58
};

// That it belongs to this class is LIKELY: the members lie where the destructor (0x006028e0) has them.
// FUNCTION: KNIGHTRIDER 0x006027c0
void CDaviNiDynamicShadowMap::Unk0x006027c0()
{
    CUnkPictureProperty* textures =
        CastKind(&g_unk0x0065c948, reinterpret_cast<CUnkPictureProperty*>(m_node->Unk0x0056ae80(8)));
    textures->SetTexture(m_picture);
    m_effect->SetPicture(m_picture);
}
