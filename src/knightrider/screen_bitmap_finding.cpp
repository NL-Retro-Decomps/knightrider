// Finds or makes a bitmap on the screen by the path of its file. All names are ours, except CDaviNiScreenPolyBitmap.

#include "davi_array.h"
#include "screen_bitmap.h"

#include <string.h>

// The height of a line of text of size one. It is here and not in screen_bitmap_form.cpp, which uses it, because the
// compiler would then put the number itself in the sum, in another order.
// GLOBAL: KNIGHTRIDER 0x00610d80
extern const float g_unk0x00610d80 = 0.0333f;

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: the release
};

// A pointer whose release is a call.
struct CUnkRendererPointer {
    void operator=(CUnkEngineObject* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }

    CUnkEngineObject* m_object;
};

class CUnkViewCamera : public CUnkEngineObject {
public:
    CUnkViewCamera(); // 0x0056f120, the engine's

    char m_unk0x08[0x1b0 - 0x08];
    CUnkRendererPointer m_renderer; // 0x1b0
    char m_unk0x1b4[0x250 - 0x1b4];
};

// That what it holds is the renderer is SPECULATIVE.
struct CUnkApplication {
    char m_unk0x00[0x0c];
    CUnkEngineObject* m_renderer; // 0x0c
};

extern int g_unk0x0065a51c; // trivial_methods.cpp: the application

class CUnkPictureMaker {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual CUnkPicture* Unk0x08(const char* p_path, int p_unk);
};

CUnkPictureMaker* Unk0x0057d800(); // file_stream_steps.cpp

// The linker kept one copy of these for all rows of pointers (ini_file.cpp).
struct IniSection;
struct IniEntry;

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const;
};

template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity);
};

inline int CUnkBitmapRow::Find(const DaviString& p_path) const
{
    for (int i = 0; i < m_count; i++) {
        if (m_items[i]->Name().CompareNoCase(p_path) == 0) {
            return i;
        }
    }
    return -1;
}

inline void CUnkBitmapRow::Add(CDaviNiScreenPolyBitmap* p_item)
{
    if (m_count + 1 > m_capacity) {
        reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
            reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
    }
    new (m_items + m_count) CDaviNiScreenPolyBitmap*(p_item);
    m_count++;
}

// A bitmap that is there already keeps its own place and colour.
// FUNCTION: KNIGHTRIDER 0x0048b6a0
CDaviRCPtr<CDaviNiScreenPolyBitmap> CUnkBitmapRow::Unk0x0048b6a0(const DaviString& p_path,
                                                                 const CUnkScreenRect& p_rect, CUnkColour p_colour)
{
    CDaviRCPtr<CDaviNiScreenPolyBitmap> bitmap;
    int index = Find(p_path);
    if (index == -1) {
        CDaviRCPtr<CUnkPicture> picture = Unk0x0057d800()->Unk0x08(p_path.Text(), 0);
        CDaviRCPtr<CUnkViewCamera> camera = new CUnkViewCamera;
        camera->m_renderer = reinterpret_cast<CUnkApplication*>(g_unk0x0065a51c)->m_renderer;
        bitmap = new CDaviNiScreenPolyBitmap(p_path, picture, p_colour, camera.Get(), p_rect, this);
        Add(bitmap.Get());
    }
    else {
        bitmap = m_items[index];
    }
    return bitmap;
}
