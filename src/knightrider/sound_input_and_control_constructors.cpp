// Constructors of a sound in space, an input property, a menu property and a phantom object. The class names
// are the game's (from its RTTI); members are ours.

#include "davi_string.h"
#include "zeroed.h"

#pragma auto_inline(off)

class CSndSource {
public:
    CSndSource();
    virtual ~CSndSource();

    char m_unk0x04[0x44];
};

class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value);

    void* m_unk0x00;
};

struct CUnkSoundVector {
    CUnkSoundVector() : x(0.0f), y(0.0f), z(0.0f) {}

    float x;
    float y;
    float z;
};

class CSndSource3d : public CSndSource {
public:
    CSndSource3d(bool p_unk);
    virtual ~CSndSource3d();

    CUnkSoundVector m_unk0x48;
    float m_unk0x54;
    float m_unk0x58;
    float m_unk0x5c;
    CUnkSoundVector m_unk0x60;
    CUnkSoundVector m_unk0x6c;
    int m_unk0x78;
    CUnk0x004cbf90 m_unk0x7c;
    bool m_unk0x80;
};

// FUNCTION: KNIGHTRIDER 0x004d3a00
CSndSource3d::CSndSource3d(bool p_unk)
    : m_unk0x54(0.0f), m_unk0x58(0.0f), m_unk0x5c(1.0f), m_unk0x78(0), m_unk0x7c(0), m_unk0x80(p_unk)
{
}

class CLeaf0x004c7860 {
public:
    CLeaf0x004c7860* Unk0x004c7860(int p_unk1, int p_unk2);
};

struct CUnkAxisRange {
    float m_low;
    float m_high;
};

// GLOBAL: KNIGHTRIDER 0x00613404
CUnkAxisRange g_unk0x00613404 = {1.0f, 1.0f};
// GLOBAL: KNIGHTRIDER 0x00613410
CUnkAxisRange g_unk0x00613410 = {0.6f, 0.2f};

class __declspec(novtable) CDaviInputPropertyBase {
public:
    CDaviInputPropertyBase(int p_unk1, int p_unk2)
    {
        reinterpret_cast<CLeaf0x004c7860*>(this)->Unk0x004c7860(p_unk1, p_unk2);
    }
    virtual ~CDaviInputPropertyBase();

    char m_unk0x04[0xc];
};

// VTABLE: KNIGHTRIDER 0x00613498
class CDaviInputProperty : public CDaviInputPropertyBase {
public:
    CDaviInputProperty(int p_unk1, int p_unk2);
    virtual ~CDaviInputProperty();

    int m_unk0x10;
    int m_unk0x14;
    CUnkAxisRange m_unk0x18;
    bool m_unk0x20;
    CUnkAxisRange m_unk0x24;
    bool m_unk0x2c;
    char m_unk0x30[0xb];
    bool m_unk0x38;
};

// FUNCTION: KNIGHTRIDER 0x004c75b0
CDaviInputProperty::CDaviInputProperty(int p_unk1, int p_unk2)
    : CDaviInputPropertyBase(p_unk1, p_unk2), m_unk0x10(0), m_unk0x14(0), m_unk0x18(g_unk0x00613404),
      m_unk0x20(false), m_unk0x24(g_unk0x00613410), m_unk0x2c(false), m_unk0x38(false)
{
}

class CDaviMenuObject {
public:
    CDaviMenuObject() : m_refs(0) {}
    virtual ~CDaviMenuObject();

    int m_refs; // 0x04
};

// The two classes of the game between these (CDaviMenuProperty<T> and CDaviMenuPropertyBase, from its RTTI) are left out. 0x14 to
// 0x2b are two rows, as in menu_value_objects.cpp.
// VTABLE: KNIGHTRIDER 0x00611bcc
class CDaviMenuPropertyControl : public CDaviMenuObject {
public:
    CDaviMenuPropertyControl(const DaviString& p_name, bool p_unk);
    virtual ~CDaviMenuPropertyControl();

    int m_unk0x08;
    DaviString m_name; // 0x0c
    bool m_unk0x10;
    bool m_unk0x11;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
    int m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x00499c90
CDaviMenuPropertyControl::CDaviMenuPropertyControl(const DaviString& p_name, bool p_unk)
    : m_unk0x08(0), m_name(p_name), m_unk0x10(p_unk), m_unk0x11(false), m_unk0x14(0), m_unk0x18(0), m_unk0x1c(0), m_unk0x20(0),
      m_unk0x24(0), m_unk0x28(0), m_unk0x2c(0), m_unk0x30(0), m_unk0x34(0)
{
}

class CDaviGameObjectPhantom {
public:
    CDaviGameObjectPhantom(void* p_unk, void* p_type);
    virtual ~CDaviGameObjectPhantom();

    char m_unk0x04[0xe8 - 4];
};

// VTABLE: KNIGHTRIDER 0x00615168
class CVehicleDetectionPhantomObject : public CDaviGameObjectPhantom {
public:
    CVehicleDetectionPhantomObject(void* p_unk, void* p_type, int p_owner, DaviString p_name);
    virtual ~CVehicleDetectionPhantomObject();

    bool m_unk0xe8;
    int m_unk0xec;
    DaviString m_unk0xf0; // 0xf0
    int m_unk0xf4;
    int m_unk0xf8;
    CUnkZeroed<int> m_unk0xfc;
};

// FUNCTION: KNIGHTRIDER 0x0050d3b0
CVehicleDetectionPhantomObject::CVehicleDetectionPhantomObject(void* p_unk, void* p_type, int p_owner,
                                                               DaviString p_name)
    : CDaviGameObjectPhantom(p_unk, p_type), m_unk0xe8(false), m_unk0xec(p_owner), m_unk0xf0(p_name), m_unk0xf4(0),
      m_unk0xf8(0)
{
}
