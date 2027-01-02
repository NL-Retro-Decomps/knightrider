// Letting go of everything a menu window holds. The names are ours.

// A counted object, of which this file calls the release out of line.
class CDaviRC {
public:
    virtual ~CDaviRC();
    void Release();

    int m_refs; // 0x04
};

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp

    void* m_object;
};

template <class T>
class DaviArray;

struct CUnkAttachedPtr;

// Declared whole, so that the clear stays a call.
template <>
class DaviArray<CUnkAttachedPtr> {
public:
    void Clear(bool p_free); // row_growth_and_walks.cpp

    CUnk0x004c5b50* m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

class CUnkRows0x00485bf0 {
public:
    void Unk0x00485bf0(); // row_clearers.cpp

    char m_unk0x00[0x08];
};

class CDaviGameObject {
public:
    void Unk0x004b7330(); // davi_menu_node.cpp
};

class CUnkCountedPicture {
public:
    virtual ~CUnkCountedPicture();
    void Drop()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPictureRef {
    void Reset()
    {
        if (m_object) {
            m_object->Drop();
        }
        m_object = 0;
    }

    CUnkCountedPicture* m_object;
};

template <class T>
inline void DestroyItems(T* p_from, T* p_end)
{
    for (; p_from != p_end; p_from++) {
        p_from->~T();
    }
}

struct CUnkMarkRow {
    void Clear()
    {
        for (int i = 0; i < m_count; i++) {
            m_items[i] = 0;
        }
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    void** m_items; // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

struct CUnkShownPicture {
    char m_unk0x00[0x17c];
    CUnkPictureRef m_picture; // 0x17c
};

struct CUnkControlEntry {
    char m_unk0x00[0x08];
    CUnkShownPicture* m_shown; // 0x08
};

struct CUnkHeldRef {
    void Empty()
    {
        if (m_object) {
            m_object->Release();
        }
        m_object = 0;
    }

    CDaviRC* m_object;
};

class CUnkMenuWindow {
public:
    void Unk0x004a5910();

    char m_unk0x000[0xc4];
    CUnkHeldRef m_unk0x0c4;                  // 0xc4
    DaviArray<CUnkAttachedPtr> m_attached;   // 0xc8
    CUnk0x004c5b50 m_focus;                  // 0xd4
    int m_unk0x0d8;                          // 0xd8
    char m_unk0x0dc[0x21c - 0xdc];
    CUnkMarkRow m_marks; // 0x21c
    char m_unk0x228[0x260 - 0x228];
    CUnkHeldRef m_unk0x260;             // 0x260
    CUnkRows0x00485bf0 m_rows;          // 0x264
    CUnkControlEntry** m_controls;      // 0x26c
    int m_controlCount;                 // 0x270
};

// FUNCTION: KNIGHTRIDER 0x004a5910
void CUnkMenuWindow::Unk0x004a5910()
{
    m_marks.Clear();
    m_unk0x260.Empty();
    for (int j = 0; j < m_controlCount; j++) {
        CUnkShownPicture* shown = m_controls[j]->m_shown;
        shown->m_picture.Reset();
    }
    m_rows.Unk0x00485bf0();
    m_focus.Unk0x004c5b50(0);
    m_unk0x0d8 = 0;
    for (int k = 0; k < m_attached.m_count; k++) {
        m_attached.m_items[k].Unk0x004c5b50(0);
    }
    m_attached.Clear(false);
    m_unk0x0c4.Empty();
    reinterpret_cast<CDaviGameObject*>(this)->Unk0x004b7330();
}
