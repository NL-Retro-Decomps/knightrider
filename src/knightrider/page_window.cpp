// The window a race menu state's page makes on first use. All the names here are ours.

#include "davi_array.h"
#include "zeroed.h"

// An object that is deleted without its count being marked first.
class CUnkPagePicture {
public:
    virtual ~CUnkPagePicture();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPicturePointer {
    CUnkPicturePointer() : m_object(0) {}
    CUnkPicturePointer(CUnkPagePicture* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }

    void operator=(CUnkPagePicture* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkPagePicture* m_object;
};

class CUnkPageItem {
public:
    CUnkPageItem() throw(); // 0x005ff590

    char m_unk0x00[0x27c];
};

void Unk0x00606860(int p_unk) throw();

class CUnkPageWindow {
public:
    CUnkPageWindow(int p_first, int p_second, int p_third) throw();

    int m_unk0x00;
    int m_kind; // 0x04
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    CUnkPreset<int> m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    CUnkPicturePointer m_pictures[8]; // 0x28
    int m_unk0x48;
    int m_unk0x4c;
    int m_unk0x50;
    int m_unk0x54;
    CUnkPageItem* m_items[32]; // 0x58
    char m_unk0xd8[0x258 - 0xd8];
    CUnkPicturePointer m_unk0x258; // 0x258
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00606860
void Unk0x00606860(int p_unk) throw()
{
}

// STUB: KNIGHTRIDER 0x005ff590
CUnkPageItem::CUnkPageItem() throw()
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x006057f0
CUnkPageWindow::CUnkPageWindow(int p_first, int p_second, int p_third) throw()
    : m_unk0x00(0), m_kind(p_second), m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0), m_unk0x18(0),
      m_unk0x1c(0), m_unk0x20(0), m_unk0x24(0), m_unk0x48(0), m_unk0x4c(0), m_unk0x50(0), m_unk0x54(0),
      m_unk0x258(reinterpret_cast<CUnkPagePicture*>(p_third))
{
    Unk0x00606860(p_first);
    for (int i = 0; i < 32; i++) {
        m_items[i] = new CUnkPageItem;
    }
    for (int j = 0; j < 8; j++) {
        m_pictures[j] = 0;
    }
}
