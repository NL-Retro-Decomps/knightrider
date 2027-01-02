// Finding a picture of the texture cache by its path, and loading it when it is not there yet. CDaviNiTextureCache is the
// game's name (from its RTTI); CUnkBitmaps is the same class, under the name that the callers use. The other names are
// ours.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

int ComparePath(const char* p_a, const char* p_b); // text_util.cpp

// The engine's picture, LIKELY a NiSourceTexture: it is made from the path of a file.
class CUnkHudPicture {
public:
    virtual ~CUnkHudPicture();

    void AddRef() { m_refs++; }
    int Drop() { return --m_refs; }
    void Release()
    {
        if (Drop() == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPictureWishes {
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
};

CUnkHudPicture* Unk0x00596dd0(const char* p_path, const CUnkPictureWishes& p_wishes); // hud_picture_making.cpp

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0059b180
// Unk0x0059b180

CUnkHudPicture* Unk0x0059b180(const char* p_path)
{
    return 0;
}

// LIBRARY: KNIGHTRIDER 0x0059b150
// Unk0x0059b150

void Unk0x0059b150(const char* p_path, CUnkHudPicture* p_picture)
{
}
#pragma auto_inline(on)

struct CUnkNamedPointer;

// leaf_methods_three.cpp: moves the entries to fresh room.
CUnkNamedPointer* Unk0x00490720(CUnkNamedPointer* p_from, CUnkNamedPointer* p_end, CUnkNamedPointer* p_to);

// The copy of an entry, which is a function of its own (tiny_calls.cpp).
class CUnkTextRef {
public:
    CUnkTextRef(const CUnkTextRef& p_other);

    void* m_unk0x00;
    void* m_unk0x04;
};

struct CUnkCachedPicture {
    DaviString m_path;                    // 0x00
    CDaviRCPtr<CUnkHudPicture> m_picture; // 0x04
};

// The row of davi_array.h, with its growth put in place.
class CUnkCachedPictures {
public:
    __forceinline int NextCapacity() const
    {
        int extra = m_count > 1 ? m_count : 1;
        int capacity = m_count + extra;
        if (capacity > 0xfffffff) {
            capacity = 0xfffffff;
        }
        return capacity;
    }
    __forceinline void Reserve(int p_capacity)
    {
        CUnkCachedPicture* items = (CUnkCachedPicture*) operator new(p_capacity * sizeof(CUnkCachedPicture));
        Unk0x00490720(reinterpret_cast<CUnkNamedPointer*>(m_items),
            reinterpret_cast<CUnkNamedPointer*>(m_items + m_count), reinterpret_cast<CUnkNamedPointer*>(items));
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }
    __forceinline void Add(const CUnkCachedPicture& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity());
        }
        new (m_items + m_count) CUnkTextRef(reinterpret_cast<const CUnkTextRef&>(p_item));
        m_count++;
    }

    CUnkCachedPicture* m_items; // 0x00
    int m_count;                // 0x04
    int m_capacity;             // 0x08
};

class CUnkBitmaps {
public:
    void* Unk0x0048cbf0(const DaviString& p_path);

    CUnkHudPicture* Find(const DaviString& p_path) const
    {
        for (int i = 0; i < m_pictures.m_count; i++) {
            if (ComparePath(m_pictures.m_items[i].m_path.Text(), p_path.Text()) == 0) {
                return m_pictures.m_items[i].m_picture.Get();
            }
        }
        return 0;
    }

    char m_unk0x00[0x08];
    CUnkCachedPictures m_pictures; // 0x08
};

static inline void Replace(DaviString& p_text, char p_from, char p_to)
{
    for (unsigned int i = 0; i < p_text.Length(); i++) {
        if (p_text.At(i) == p_from) {
            p_text.SetAt(i, p_to);
        }
    }
}

// Gives the picture of a file. The engine is asked first, for the path with slashes and then with backslashes; only when
// it has no such picture either, the file is loaded.
// FUNCTION: KNIGHTRIDER 0x0048cbf0
void* CUnkBitmaps::Unk0x0048cbf0(const DaviString& p_path)
{
    CUnkHudPicture* picture = Find(p_path);
    if (picture) {
        return picture;
    }
    DaviString path(p_path);
    path.MakeLower();
    Replace(path, '\\', '/');
    picture = Unk0x0059b180(path.Text());
    if (!picture) {
        {
            DaviString other(path);
            Replace(other, '/', '\\');
            picture = Unk0x0059b180(other.Text());
        }
        if (!picture) {
            CUnkPictureWishes wishes;
            wishes.m_unk0x00 = 5;
            wishes.m_unk0x08 = 3;
            wishes.m_unk0x04 = 0;
            picture = Unk0x00596dd0(path.Text(), wishes);
            Unk0x0059b150(path.Text(), picture);
        }
    }
    CUnkCachedPicture entry;
    entry.m_path = path;
    entry.m_picture = picture;
    m_pictures.Add(entry);
    return picture;
}
