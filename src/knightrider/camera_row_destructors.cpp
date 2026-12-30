// A camera property that keeps a row of counted objects. The class names are the game's (from its RTTI and
// the names of its templates); the member and helper names are ours.

#include "davi_array.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

// CDaviRC, with its release only declared: the original calls it here instead of putting it in place.
class CDaviRC {
public:
    virtual ~CDaviRC();

    void AddRef() { m_refs++; }
    void Release();

    int m_refs; // 0x04
};

// A counted object without the -1 on its release.
class CUnkPlainCamera {
public:
    virtual ~CUnkPlainCamera();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkCameraCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkCameraUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkCameraCount* m_uses; // 0x04
};

class CUnkCameraUser : public CDaviRC {
public:
    CUnkCameraUsed* m_used; // 0x08
};

// A reference to a user of an object, which deletes that object when only it and one other still use it.
struct CUnkCameraRef {
    ~CUnkCameraRef()
    {
        if (m_user.Get() && m_user->m_used && m_user->m_used->m_uses && m_user->m_used->m_uses->m_count - 1 == 1) {
            m_user->m_used->Unk0x00(1);
        }
    }

    CDaviRCPtr<CUnkCameraUser> m_user;
};

class CDaviCameraPropertyStatic {
public:
    virtual ~CDaviCameraPropertyStatic();

    char m_unk0x04[8];
};

class CAppCameraPropertyStaticKnightVision : public CDaviCameraPropertyStatic {
public:
    virtual ~CAppCameraPropertyStaticKnightVision();

    CUnkCameraRef m_unk0x0c;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x10;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x14;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x18;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x1c;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x20;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x24;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x28;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x2c;
};

// FUNCTION: KNIGHTRIDER 0x00404b80
CAppCameraPropertyStaticKnightVision::~CAppCameraPropertyStaticKnightVision()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00404b60
// CAppCameraPropertyStaticKnightVision::`scalar deleting destructor'

class CFixedProperty;

// The release of one property is a call in the original: the destructor of this pointer is only declared.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    CFixedProperty* m_object;
};

// A counted object with the -1 on its release.
class CUnkHeldCamera {
public:
    virtual ~CUnkHeldCamera();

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

class CUnkViewUser : public CUnkHeldCamera {
public:
    CUnkCameraUsed* m_used; // 0x08
};

struct CUnkViewRef {
    ~CUnkViewRef()
    {
        if (m_user.Get() && m_user->m_used && m_user->m_used->m_uses && m_user->m_used->m_uses->m_count - 1 == 1) {
            m_user->m_used->Unk0x00(1);
        }
    }

    CDaviRCPtr<CUnkViewUser> m_user;
};

// A counted object of a subtitle line, released without the -1.
class CUnkSubtitleThing {
public:
    virtual ~CUnkSubtitleThing();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The other one of a line, released with the -1.
class CUnkSubtitleSound {
public:
    virtual ~CUnkSubtitleSound();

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

struct CUnkSubtitleLine {
    int m_unk0x00;
    CDaviRCPtr<CUnkSubtitleSound> m_unk0x04;
    CDaviRCPtr<CUnkSubtitleThing> m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x0043c7a0
void Unk0x0043c7a0(CUnkSubtitleLine* p_first, CUnkSubtitleLine* p_last)
{
    for (; p_first != p_last; ++p_first) {
        p_first->~CUnkSubtitleLine();
    }
}

struct CUnkSubtitleRow {
    ~CUnkSubtitleRow()
    {
        Unk0x0043c7a0(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkSubtitleLine* m_items;
    int m_count;
    int m_capacity;
};

class CAppCameraPropertyStaticSubtitles : public CDaviCameraPropertyStatic {
public:
    virtual ~CAppCameraPropertyStaticSubtitles();

    int m_unk0x0c;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x10;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x14;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x18;
    CDaviRCPtr<CUnkHeldCamera> m_unk0x1c;
    CDaviRCPtr<CUnkHeldCamera> m_unk0x20;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x24;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x28;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x2c;
    CUnkSubtitleRow m_unk0x30;
};

// FUNCTION: KNIGHTRIDER 0x004097f0
CAppCameraPropertyStaticSubtitles::~CAppCameraPropertyStaticSubtitles()
{
}

class CAppCameraPropertyStaticTargetView : public CDaviCameraPropertyStatic {
public:
    virtual ~CAppCameraPropertyStaticTargetView();

    CUnkViewRef m_unk0x0c;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x10;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x14;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x20;
    CDaviRCPtr<CUnkPlainCamera> m_unk0x24;
};

// FUNCTION: KNIGHTRIDER 0x00407560
CAppCameraPropertyStaticTargetView::~CAppCameraPropertyStaticTargetView()
{
}
