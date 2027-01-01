// Readies what the application draws with. NiRefObject, the three applications and the two accumulators have the game's
// names (from its RTTI); the other names are ours. The device is Direct3D's, as far as used here.

#include <string.h>

extern int g_unk0x0065d218; // release_destructors.cpp: the number of objects

class NiRefObject {
public:
    NiRefObject()
    {
        m_refs = 0;
        g_unk0x0065d218++;
    }
    virtual ~NiRefObject() { g_unk0x0065d218--; }

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// NiAccumulator and NiObject, which lie between these two in the RTTI, are left out: nothing here shows them.
class NiClusterAccumulator : public NiRefObject {
public:
    NiClusterAccumulator(int p_unk); // the engine's, at 0x00572340
    virtual ~NiClusterAccumulator(); // the engine's, at 0x00572560

    char m_unk0x08[0xfc - 0x08];
};

// Only the first function of its table is declared. Two of the others are in address_getters.cpp (0x00419ff0) and
// application_alpha_sorting.cpp (0x0041a030).
// VTABLE: KNIGHTRIDER 0x0060ebbc
class NiAlphaAccumulator : public NiClusterAccumulator {
public:
    NiAlphaAccumulator() : NiClusterAccumulator(0) { m_unk0xfc = true; }
    virtual ~NiAlphaAccumulator() {}

    bool m_unk0xfc; // 0xfc: application_alpha_sorting.cpp
};

// SYNTHETIC: KNIGHTRIDER 0x0041a000
// NiAlphaAccumulator::`scalar deleting destructor'

struct CUnkSorterPointer {
    void operator=(NiRefObject* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    NiRefObject* m_object; // 0x00
};

struct CUnkDeviceCaps {
    char m_unk0x00[0xec];
};

struct CUnkDevice {
    virtual long __stdcall V00() = 0;
    virtual long __stdcall V04() = 0;
    virtual long __stdcall V08() = 0;
    virtual long __stdcall GetCaps(CUnkDeviceCaps* p_caps) = 0; // vtable+0x0c
};

// The engine's object that draws with Direct3D (camera_director_type_constructor.cpp).
class CUnkPixelTexture {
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
    virtual void Unk0x94(int p_unk); // vtable+0x94

    void Unk0x005c2f40(bool p_unk); // the engine's
    CUnkDevice* Unk0x005c27b0();    // the engine's

    void SetSorter(NiRefObject* p_sorter) { m_sorter = p_sorter; }

    char m_unk0x04[0x08 - 0x04];
    CUnkSorterPointer m_sorter; // 0x08
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00572340
// NiClusterAccumulator::NiClusterAccumulator

NiClusterAccumulator::NiClusterAccumulator(int p_unk)
{
}

// LIBRARY: KNIGHTRIDER 0x005c2f40
// CUnkPixelTexture::Unk0x005c2f40

void CUnkPixelTexture::Unk0x005c2f40(bool p_unk)
{
}

// LIBRARY: KNIGHTRIDER 0x005c27b0
// CUnkPixelTexture::Unk0x005c27b0

CUnkDevice* CUnkPixelTexture::Unk0x005c27b0()
{
    return 0;
}
#pragma auto_inline(on)

class CDaviObjectNoCopy {
public:
    virtual ~CDaviObjectNoCopy(); // deleting_destructors.cpp
};

// How the picture is shown; display_mode_change.cpp has its members.
struct CUnkDisplayMode {
    char m_unk0x00[0x10];
};

class CUnkDisplay {
public:
    int Unk0x00484a90(const CUnkDisplayMode& p_mode); // display_mode_change.cpp
};

// The three applications, as far as used here; more of CDaviNiApplication is in ni_application.h, where the base is
// called CUnkBase0x0047edd0. The three functions are one virtual function (slot 33 of the tables 0x00610c94, 0x00610dbc
// and 0x0060eae4). It is not declared virtual here: the one of CApplication calls the two others directly.
class NiApplication {
public:
    bool Unk0x0047d830(); // the engine's
};

class CDaviNiApplication : public NiApplication {
public:
    bool Unk0x00483e30();

    char m_unk0x00[0x0c];
    CUnkPixelTexture* m_renderer; // 0x0c
    char m_unk0x10[0x20 - 0x10];
    int m_unk0x20;
    char m_unk0x24[0x394 - 0x24];
    CUnkDisplayMode m_mode; // 0x394
};

class CApplication : public CDaviNiApplication {
public:
    bool Unk0x00419f20();

    char m_unk0x3a4[0x3fb - 0x3a4];
    bool m_unk0x3fb;
    bool m_unk0x3fc;
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0047d830
// NiApplication::Unk0x0047d830

bool NiApplication::Unk0x0047d830()
{
    return true;
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// Starts the renderer, in the mode of the settings unless the application has m_unk0x20, and gives it such a sorter.
// FUNCTION: KNIGHTRIDER 0x00483e30
bool CDaviNiApplication::Unk0x00483e30()
{
    bool started;
    if (!m_unk0x20) {
        if (reinterpret_cast<CUnkDisplay*>(this)->Unk0x00484a90(m_mode) > 1) {
            return false;
        }
        started = true;
    }
    else {
        started = Unk0x0047d830();
    }
    if (!started) {
        return false;
    }
    m_renderer->SetSorter(new NiAlphaAccumulator);
    return started;
}
#pragma auto_inline(on)

// Gives the renderer the object that sorts what is partly transparent. Whether 0x0047d830 or 0x00483e30 succeeded is
// not looked at, and what the device can do is asked but not used.
// FUNCTION: KNIGHTRIDER 0x00419f20
bool CApplication::Unk0x00419f20()
{
    // This calls a function that does nothing (0x004cbac0). The linker folded all such functions, so which one it was
    // is not known; the destructor is only the name that the address has here.
    reinterpret_cast<CDaviObjectNoCopy*>(this)->CDaviObjectNoCopy::~CDaviObjectNoCopy();
    if (m_unk0x3fc) {
        Unk0x0047d830();
    }
    else {
        Unk0x00483e30();
    }
    CUnkPixelTexture* renderer = m_renderer;
    if (renderer) {
        renderer->Unk0x005c2f40(m_unk0x3fb);
        renderer->Unk0x94(0);
        CUnkDeviceCaps caps;
        memset(&caps, 0, sizeof(caps));
        renderer->Unk0x005c27b0()->GetCaps(&caps);
    }
    NiAlphaAccumulator* sorter = new NiAlphaAccumulator;
    m_renderer->SetSorter(sorter);
    return true;
}
