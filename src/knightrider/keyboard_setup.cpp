// How the keyboard is opened. CDaviKeyboardDevice is the game's name (from its RTTI); the other names are ours.

// The data format of a keyboard, which comes with DirectInput.
// GLOBAL: KNIGHTRIDER 0x0061ba48
extern const int g_unk0x0061ba48 = 0;

// The device of DirectInput, as far as it is used here.
struct IUnkInputDevice {
    virtual void __stdcall V00() = 0;
    virtual void __stdcall V04() = 0;
    virtual void __stdcall V08() = 0;
    virtual void __stdcall V0c() = 0;
    virtual void __stdcall V10() = 0;
    virtual void __stdcall V14() = 0;
    virtual void __stdcall V18() = 0;
    virtual long __stdcall Acquire() = 0; // 0x1c
    virtual void __stdcall V20() = 0;
    virtual void __stdcall V24() = 0;
    virtual void __stdcall V28() = 0;
    virtual long __stdcall SetDataFormat(const void* p_format) = 0; // 0x2c
    virtual void __stdcall V30() = 0;
    virtual long __stdcall SetCooperativeLevel(void* p_window, int p_flags) = 0; // 0x34
};

class CDaviDirectInputDevice {
public:
    bool Unk0x004c61e0(int p_first, int p_second, int p_third, int p_fourth); // leaf_methods_three.cpp
};

class CUnkEnumerated {
public:
    bool Unk0x004c63a0(int p_type, int p_flags, int p_which); // level_node_and_log_methods.cpp
};

class CUnk0x004c62a0 {
public:
    int Unk0x004c62a0(); // trivial_methods.cpp
};

class CUnkCoronaFiller {
public:
    void Unk0x004c8820(); // leaf_methods_three.cpp
};

class CDaviKeyboardDevice {
public:
    bool Unk0x004c8ab0(int p_first, void* p_window, int p_third, int p_number);

    IUnkInputDevice* Device()
    {
        return reinterpret_cast<IUnkInputDevice*>(reinterpret_cast<CUnk0x004c62a0*>(this)->Unk0x004c62a0());
    }
};

// Only the first keyboard can be opened.
// FUNCTION: KNIGHTRIDER 0x004c8ab0
bool CDaviKeyboardDevice::Unk0x004c8ab0(int p_first, void* p_window, int p_third, int p_number)
{
    if (static_cast<short>(p_number) >= 1) {
        return false;
    }
    if (!reinterpret_cast<CDaviDirectInputDevice*>(this)->Unk0x004c61e0(
            p_first, reinterpret_cast<int>(p_window), p_third, p_number)) {
        return false;
    }
    if (!reinterpret_cast<CUnkEnumerated*>(this)->Unk0x004c63a0(3, 1, static_cast<short>(p_number))) {
        return false;
    }
    Device()->SetDataFormat(&g_unk0x0061ba48);
    Device()->SetCooperativeLevel(p_window, 6);
    Device()->Acquire();
    reinterpret_cast<CUnkCoronaFiller*>(this)->Unk0x004c8820();
    return true;
}
