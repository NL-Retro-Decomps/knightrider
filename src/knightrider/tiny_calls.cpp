// Small functions that only pass on to other functions. All names are ours.

#include "camera_property_static_base.h"
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

int ComparePath(const char* p_a, const char* p_b);

class CDaviSettingList;

class CUnk0x004322b0 {
public:
    void Unk0x004322b0(CDaviSettingList* p_list);
    void Unk0x00432330(CDaviSettingList* p_list);
    void Unk0x00432300(CDaviSettingList* p_list);
};

class CUnk0x0040d690 {
public:
    bool Unk0x0040d690(int p_unk0, int p_unk1);
};

class CUnk0x004110f0 {
public:
    void Unk0x004110f0(int p_unused);
};

class CLeaf0x00481750 {
public:
    CLeaf0x00481750* Unk0x00481750();

    char m_unk0x00[0x10];
};

class CUnkHeld : public CDaviRC {};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held);
};

// FUNCTION: KNIGHTRIDER 0x00432300
void CUnk0x004322b0::Unk0x00432300(CDaviSettingList* p_list)
{
    Unk0x004322b0(p_list);
    Unk0x00432330(p_list);
}

class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();

    void Unk0x00403d90();

    int m_refCount; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x00403d90
void CUnkOwnCounted::Unk0x00403d90()
{
    if (--m_refCount == 0) {
        delete this;
    }
}

struct CUnkTwoSinks {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08(int p_value);
    virtual void Unk0x0c(int p_value);
};

class CUnkSplitter {
public:
    void Unk0x00404ac0(int p_value);

    char m_unk0x00[0x18];
    CUnkTwoSinks* m_second; // 0x18
    CUnkTwoSinks* m_first;  // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00404ac0
void CUnkSplitter::Unk0x00404ac0(int p_value)
{
    m_first->Unk0x08(p_value);
    m_second->Unk0x0c(p_value);
}

struct CUnkStage {
    char m_unk0x00[0x2ac];
    int m_stage; // 0x2ac
};

class CUnkStageUser {
public:
    void Unk0x0040e530(int p_value);

    char m_unk0x00[0x14];
    bool m_done; // 0x14
    char m_unk0x15[0x30 - 0x15];
    CUnkTwoSinks* m_sink; // 0x30
    CUnkStage* m_stage;   // 0x34
};

// FUNCTION: KNIGHTRIDER 0x0040e530
void CUnkStageUser::Unk0x0040e530(int p_value)
{
    if (m_sink) {
        m_sink->Unk0x0c(p_value);
    }
    if (m_stage->m_stage == 5) {
        m_done = true;
    }
}

struct CUnkSinkHolder {
    char m_unk0x00[0x14];
    CUnkTwoSinks* m_sink; // 0x14
};

class CUnkHolderUser {
public:
    void Unk0x00436420(int p_value);

    char m_unk0x00[0xc4];
    CUnkSinkHolder* m_holder; // 0xc4
};

// FUNCTION: KNIGHTRIDER 0x00436420
void CUnkHolderUser::Unk0x00436420(int p_value)
{
    if (m_holder) {
        m_holder->m_sink->Unk0x0c(p_value);
    }
}

class CUnkStarter {
public:
    void Unk0x004110b0(int p_unused);
    void Unk0x00415420();
    void Unk0x004110d0(int p_value);

    char m_unk0x00[0x14];
    bool m_busy; // 0x14
    char m_unk0x15[0x34 - 0x15];
    int m_elapsed; // 0x34
    char m_unk0x38[0x44 - 0x38];
    bool m_stopping; // 0x44
    bool m_running;  // 0x45
};

// FUNCTION: KNIGHTRIDER 0x004110b0
void CUnkStarter::Unk0x004110b0(int p_unused)
{
    m_stopping = true;
    m_running = false;
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(8, CDaviRCPtr<CUnkHeld>());
}

// FUNCTION: KNIGHTRIDER 0x004110d0
void CUnkStarter::Unk0x004110d0(int p_value)
{
    if (m_running) {
        reinterpret_cast<CUnk0x004110f0*>(this)->Unk0x004110f0(p_value);
    }
}

// FUNCTION: KNIGHTRIDER 0x00415420
void CUnkStarter::Unk0x00415420()
{
    m_busy = false;
    m_elapsed = 0;
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(1, CDaviRCPtr<CUnkHeld>());
}

struct CUnkStream {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Read(void* p_to, int p_size);
    virtual void Write(const void* p_from, int p_size);
};

// FUNCTION: KNIGHTRIDER 0x00439c80
void Unk0x00439c80(CUnkStream* p_stream, int p_value)
{
    p_stream->Write(&p_value, 4);
}

// FUNCTION: KNIGHTRIDER 0x00439ca0
int Unk0x00439ca0(CUnkStream* p_stream)
{
    int value;
    p_stream->Read(&value, 4);
    return value;
}

// FUNCTION: KNIGHTRIDER 0x00439cc0
float Unk0x00439cc0(CUnkStream* p_stream)
{
    float value;
    p_stream->Read(&value, 4);
    return value;
}

// FUNCTION: KNIGHTRIDER 0x0043ba00
void Unk0x0043ba00(DaviString* p_first, DaviString* p_last)
{
    for (; p_first != p_last; ++p_first) {
        p_first->~DaviString();
    }
}

struct CUnkIdText {
    CUnkIdText& Unk0x0043d280(const CUnkIdText& p_other);

    int m_id;
    DaviString m_text; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x0043ca80
void Unk0x0043ca80(CUnkIdText* p_first, CUnkIdText* p_last)
{
    for (; p_first != p_last; ++p_first) {
        p_first->~CUnkIdText();
    }
}

// FUNCTION: KNIGHTRIDER 0x0043d280
CUnkIdText& CUnkIdText::Unk0x0043d280(const CUnkIdText& p_other)
{
    m_id = p_other.m_id;
    m_text = p_other.m_text;
    return *this;
}

struct CUnkWalked {
    int m_unk0x00;
    CUnkWalked* m_next; // 0x04
};

class CUnkWalker {
public:
    virtual void Unk0x00();
    virtual CUnkWalked* Unk0x04();

    bool Unk0x0043abd0(const CUnkWalked* p_sought);
};

// FUNCTION: KNIGHTRIDER 0x0043abd0
bool CUnkWalker::Unk0x0043abd0(const CUnkWalked* p_sought)
{
    for (CUnkWalked* node = Unk0x04(); node; node = node->m_next) {
        if (node == p_sought) {
            return true;
        }
    }
    return false;
}

class CUnkSlot16List {
public:
    void Unk0x00481710(int p_index);

    CLeaf0x00481750* m_items;
};

// FUNCTION: KNIGHTRIDER 0x00481710
void CUnkSlot16List::Unk0x00481710(int p_index)
{
    CLeaf0x00481750* item = &m_items[p_index];
    if (item) {
        item->Unk0x00481750();
    }
}

class CUnkShownToggle {
public:
    bool Unk0x00483d40(int p_value, int p_shown);

    char m_unk0x00[0xde];
    char m_shown; // 0xde
};

// FUNCTION: KNIGHTRIDER 0x00483d40
bool CUnkShownToggle::Unk0x00483d40(int p_value, int p_shown)
{
    m_shown = static_cast<char>(p_shown);
    return reinterpret_cast<CUnk0x0040d690*>(this)->Unk0x0040d690(p_value, p_shown);
}

// FUNCTION: KNIGHTRIDER 0x0048fa30
int Unk0x0048fa30(int p_unused, const char* p_path, const char* const* p_other)
{
    return ComparePath(p_path, *p_other);
}

class CUnkTextRef {
public:
    CUnkTextRef(const CUnkTextRef& p_other);

    DaviString m_text;            // 0x00
    CDaviRCPtr<CDaviRC> m_object; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004902f0
CUnkTextRef::CUnkTextRef(const CUnkTextRef& p_other) : m_text(p_other.m_text), m_object(p_other.m_object)
{
}

// FUNCTION: KNIGHTRIDER 0x0041e3f0
CDaviCameraProperty::CDaviCameraProperty(const DaviString& p_name) : m_unk0x08(p_name)
{
}

class CUnkNameSource {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual DaviString Unk0x44(int p_kind);

    DaviString Unk0x00492090();
};

// FUNCTION: KNIGHTRIDER 0x00492090
DaviString CUnkNameSource::Unk0x00492090()
{
    DaviString name = Unk0x44(1);
    return name;
}

struct CUnkFlagNode {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
};

class CUnkVisible {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c(bool p_hidden);

    void Unk0x004922c0(int p_unused);
    void Unk0x004922f0(int p_unused);

    CUnkFlagNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x04[0x94 - 0x04];
    bool m_hasNode;       // 0x94
    CUnkFlagNode* m_node; // 0x98
    char m_unk0x9c[0x218 - 0x9c];
    bool m_hidden; // 0x218
};

class CDaviMenuControl;

template <class T>
class CUnkRefProxy : public CDaviRC {
public:
    T* m_object; // 0x08
};

template <class T>
class CUnkObjectPtr {
public:
    bool IsNull() const { return !m_proxy.Get() || !m_proxy->m_object; }
    T* operator->() const { return m_proxy->m_object; }

    CDaviRCPtr<CUnkRefProxy<T> > m_proxy; // 0x00
};

class CDaviMenuControl {
public:
    virtual ~CDaviMenuControl();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual int Unk0x7c(); // name guessed

    char m_unk0x04[0xd4 - 0x04];
    CUnkObjectPtr<CDaviMenuControl> m_parent; // 0xd4; name guessed
};

// FUNCTION: KNIGHTRIDER 0x004922a0
int CDaviMenuControl::Unk0x7c()
{
    if (!m_parent.IsNull()) {
        return m_parent->Unk0x7c();
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004922c0
void CUnkVisible::Unk0x004922c0(int p_unused)
{
    Node()->m_flags &= ~1;
    m_hidden = false;
    Unk0x4c(true);
}

// FUNCTION: KNIGHTRIDER 0x004922f0
void CUnkVisible::Unk0x004922f0(int p_unused)
{
    Node()->m_flags |= 1;
    m_hidden = true;
    Unk0x4c(false);
}

class CUnkDirtyControl {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94(int p_on);
    virtual void Unk0x98(int p_on);

    bool Unk0x00492b00(int p_a, int p_b, int p_c);

    char m_unk0x04[0x42d - 0x04];
    bool m_dirty; // 0x42d
};

// FUNCTION: KNIGHTRIDER 0x00492b00
bool CUnkDirtyControl::Unk0x00492b00(int p_a, int p_b, int p_c)
{
    m_dirty = true;
    Unk0x98(1);
    Unk0x94(1);
    return false;
}

struct CUnkIdTextLong { // name guessed
    int m_unk0x00[2];
    DaviString m_text; // 0x08
    int m_unk0x0c[4];
};

// FUNCTION: KNIGHTRIDER 0x00518ae0
void Unk0x00518ae0(CUnkIdTextLong* p_first, CUnkIdTextLong* p_last)
{
    for (; p_first != p_last; ++p_first) {
        p_first->~CUnkIdTextLong();
    }
}
