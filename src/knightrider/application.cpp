// Class names CApplication, CDaviInputManager and CDaviInputDevice come from
// the program. Function, member and file names are ours unless marked guessed.

// The original calls Unk0x0047db10, Unk0x004c7160 and Unk0x004c71f0 out of
// line; automatic inlining off keeps the calls calls.
#pragma auto_inline(off)

// Defined in table_lookups.cpp with its GLOBAL claim.
extern const unsigned short g_unk0x006133fc;

// The object whose member at 0x04 is passed to 0x4c8b40; layout guessed.
class CUnk0x0041a460Arg { // name guessed
public:
    char m_unk0x00[0x04];
    int m_unk0x04;
};

// Partial definition; CDaviInputDevice.cpp has another one. Padding at 0x00
// stands in for the vtable pointer so m_unk0x08 and m_unk0x0a keep their
// offsets. No virtual functions here, so this definition adds no vtable.
class CDaviInputDevice {
public:
    void Unk0x004c8b40(int p_unk); // name guessed

    char m_unk0x00[0x08];
    unsigned short m_unk0x08; // name guessed
    unsigned short m_unk0x0a; // name guessed
};

// Partial definition; deleting_destructors.cpp has the destructor. No virtual
// functions here, so this definition adds no vtable.
class CDaviInputManager {
public:
    int Unk0x004c7160(unsigned short p_unk1, unsigned short p_unk2); // name guessed
    CDaviInputDevice* Unk0x004c71f0(unsigned short p_unk1, int p_unk2); // name guessed

    char m_unk0x00[0x10];
    CDaviInputDevice** m_unk0x10; // name guessed
    int m_unk0x14;                // name guessed
};

// Partial definition for the members 0x41a460 touches; the real class also
// lives in deleting_destructors.cpp (destructor only).
class CApplication {
public:
    CDaviInputDevice* Unk0x0047db10(); // name guessed
    void Unk0x0041a460(int p_unk);     // name guessed

    char m_unk0x00[0x14];
    CUnk0x0041a460Arg* m_unk0x14; // name guessed
    char m_unk0x18[0x7c - 0x18];
    CDaviInputManager m_unk0x7c;
};

// FUNCTION: KNIGHTRIDER 0x0041a460
void CApplication::Unk0x0041a460(int p_unk)
{
    int value = m_unk0x14->m_unk0x04;
    Unk0x0047db10()->Unk0x004c8b40(value);
}

// FUNCTION: KNIGHTRIDER 0x0047db10
CDaviInputDevice* CApplication::Unk0x0047db10()
{
    return m_unk0x7c.Unk0x004c71f0(g_unk0x006133fc, 0);
}

// FUNCTION: KNIGHTRIDER 0x004c7160
int CDaviInputManager::Unk0x004c7160(unsigned short p_unk1, unsigned short p_unk2)
{
    int count = m_unk0x14;
    int i = 0;

    for (; i < count; i++) {
        CDaviInputDevice* pDevice = m_unk0x10[i];
        if (pDevice->m_unk0x08 == p_unk1 && pDevice->m_unk0x0a == p_unk2)
            return i;
    }
    return -1;
}

// FUNCTION: KNIGHTRIDER 0x004c71f0
CDaviInputDevice* CDaviInputManager::Unk0x004c71f0(unsigned short p_unk1, int p_unk2)
{
    int index = Unk0x004c7160(p_unk1, p_unk2);
    return m_unk0x10[index];
}

// The slots of a DirectInput device that are called here.
struct CUnkDirectInputDevice {
    virtual long __stdcall V00();
    virtual long __stdcall V04();
    virtual long __stdcall V08();
    virtual long __stdcall V0c();
    virtual long __stdcall V10();
    virtual long __stdcall V14();
    virtual long __stdcall V18();
    virtual long __stdcall Acquire();
    virtual long __stdcall Unacquire();
    virtual long __stdcall V24();
    virtual long __stdcall V28();
    virtual long __stdcall V2c();
    virtual long __stdcall V30();
    virtual long __stdcall SetCooperativeLevel(int p_window, int p_flags);
};

class CUnk0x004c62a0 {
public:
    int Unk0x004c62a0(); // the device, as trivial_methods.cpp has it
};

struct CUnkInputDevice : public CUnk0x004c62a0 {
    CUnkDirectInputDevice* Get() { return reinterpret_cast<CUnkDirectInputDevice*>(Unk0x004c62a0()); }
};

// FUNCTION: KNIGHTRIDER 0x004c8b40
void CDaviInputDevice::Unk0x004c8b40(int p_unk)
{
    CUnkInputDevice* device = reinterpret_cast<CUnkInputDevice*>(this);
    device->Get()->Unacquire();
    device->Get()->SetCooperativeLevel(p_unk, 5);
    device->Get()->Acquire();
}
