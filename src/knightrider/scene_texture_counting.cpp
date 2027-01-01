// Handing the textures of the engine to its renderers. NiSourceTexture is the engine's name (0x00596d90), the others
// are ours.

#include "davi_array.h"

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

class CUnkListedTexture {
public:
    virtual ~CUnkListedTexture();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    // The engine's: gives the texture to the renderers in turn (vtable+0x104), until one answers false. Then it gives
    // false too.
    bool Unk0x00597060();

    int m_refs; // 0x04
    char m_unk0x08[0x20 - 0x08];
    void* m_pixels; // 0x20: LIKELY, a texture that has them does not come from a file
};

class CUnkListedTexturePtr {
public:
    CUnkListedTexturePtr() : m_object(0) {}
    ~CUnkListedTexturePtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    void Unk0x0047d710(const CUnkListedTexturePtr& p_other); // the engine's: takes another pointer

    CUnkListedTexture* m_object; // 0x00
};

struct CUnkTextureLink {
    const char* m_name;             // 0x00
    CUnkListedTexturePtr m_texture; // 0x04
    CUnkTextureLink* m_next;        // 0x08
};

// The engine's table of names and textures.
class CUnkTextureTable {
public:
    virtual void Unk0x00();
    virtual unsigned int Place(const char* p_name) const; // vtable+0x04

    CUnkTextureLink* First() const
    {
        for (unsigned int i = 0; i < m_size; i++) {
            if (m_places[i]) {
                return m_places[i];
            }
        }
        return 0;
    }
    void Next(CUnkTextureLink*& p_link, const char*& p_name, CUnkListedTexturePtr& p_texture) const
    {
        CUnkTextureLink* link = p_link;
        p_name = link->m_name;
        p_texture.Unk0x0047d710(link->m_texture);
        if (link->m_next) {
            p_link = link->m_next;
            return;
        }
        unsigned int i = Place(link->m_name);
        for (i++; i < m_size; i++) {
            CUnkTextureLink* next = m_places[i];
            if (next) {
                p_link = next;
                return;
            }
        }
        p_link = 0;
    }

    int m_unk0x04;
    unsigned int m_size;        // 0x08
    CUnkTextureLink** m_places; // 0x0c
};

CUnkTextureTable* Unk0x0059b0d0(); // the engine's: the table, made when it is asked for the first time

struct CUnkPair32 {
    CUnkPair32(int p_first, int p_second) : m_unk0x00(p_first), m_unk0x04(p_second) {}

    int m_unk0x00;
    int m_unk0x04;
};

// Only what is called here (row_growth_and_walks.cpp).
template <>
class DaviArray<CUnkPair32> {
public:
    void Insert(CUnkPair32* p_where, int p_count, const CUnkPair32& p_item);
};

class CUnkSortedPairs {
public:
    int Unk0x004904a0(int p_key, bool* p_found) const; // sorted_pairs.cpp: finds the place of a name
};

int Unk0x0048fa30(int p_unused, const char* p_path, const char* const* p_other); // tiny_calls.cpp: compares the names

// Textures in the order of their names, as the rows of cameras in camera_controller_adding.cpp.
class CUnkTextureRow {
public:
    typedef int (*Compare)(int, const char*, const char* const*);

    CUnkTextureRow(Compare p_compare)
        : m_items(0), m_count(0), m_capacity(0), m_descending(0), m_compare(p_compare), m_unique(false)
    {
    }
    ~CUnkTextureRow() { operator delete(m_items); }

    int Search(const char* const& p_key, bool& p_found) const
    {
        return reinterpret_cast<const CUnkSortedPairs*>(this)->Unk0x004904a0(reinterpret_cast<int>(&p_key), &p_found);
    }
    int Add(CUnkListedTexture* p_texture, const char* p_key)
    {
        CUnkPair32 item(reinterpret_cast<int>(p_texture), reinterpret_cast<int>(p_key));
        bool found;
        int index = Search(p_key, found);
        if (m_unique && found) {
            return -1;
        }
        reinterpret_cast<DaviArray<CUnkPair32>*>(this)->Insert(m_items + index, 1, item);
        return index;
    }

    CUnkPair32* m_items; // 0x00
    int m_count;         // 0x04
    int m_capacity;      // 0x08
    int m_descending;    // 0x0c
    Compare m_compare;   // 0x10
    bool m_unique;       // 0x14
};

// CONFIRMED: the type of NiSourceTexture, whose name is stored here at 0x00596d90.
// GLOBAL: KNIGHTRIDER 0x0065d060
int g_unk0x0065d060;

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0047d710
// CUnkListedTexturePtr::Unk0x0047d710
void CUnkListedTexturePtr::Unk0x0047d710(const CUnkListedTexturePtr& p_other)
{
}

// LIBRARY: KNIGHTRIDER 0x00597060
// CUnkListedTexture::Unk0x00597060
bool CUnkListedTexture::Unk0x00597060()
{
    return false;
}

// LIBRARY: KNIGHTRIDER 0x0059b0d0
// Unk0x0059b0d0
CUnkTextureTable* Unk0x0059b0d0()
{
    return 0;
}
#pragma auto_inline(on)

inline CUnkListedTexture* Cast(const void* p_type, CUnkListedTexture* p_object)
{
    return p_object ? (reinterpret_cast<CUnkWalker*>(p_object)->Unk0x0043abd0(static_cast<const CUnkWalked*>(p_type))
                              ? p_object
                              : 0)
                    : 0;
}

// Goes through the textures without pixels in the order of their names, and counts for how many of them a renderer
// answered false. The only caller (0x0059a563, in 0x0059a450) does not use the count, so that giving the textures to
// the renderers may be the real purpose (SPECULATIVE).
// FUNCTION: KNIGHTRIDER 0x0048f8a0
int Unk0x0048f8a0()
{
    int count = 0;
    CUnkTextureTable* table = Unk0x0059b0d0();
    CUnkTextureLink* link = table->First();
    CUnkTextureRow textures(Unk0x0048fa30);
    while (link) {
        const char* name;
        CUnkListedTexturePtr pointer;
        table->Next(link, name, pointer);
        CUnkListedTexture* texture = Cast(&g_unk0x0065d060, pointer.m_object);
        if (texture && !texture->m_pixels) {
            textures.Add(texture, name);
        }
    }
    for (int i = 0; i < textures.m_count; i++) {
        if (!reinterpret_cast<CUnkListedTexture*>(textures.m_items[i].m_unk0x00)->Unk0x00597060()) {
            count++;
        }
    }
    return count;
}
