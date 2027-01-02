// Sends the two sticks of a controller on as axes, and turns a key number into the character it types. The names
// are ours.

#include <windows.h>

class CUnkRoundRobinOwner {
public:
    float Unk0x004c6610(int p_number, float p_value); // leaf_methods_three.cpp
};

class CUnkStickSender {
public:
    void Unk0x004c7a20();

    CUnkRoundRobinOwner* Axes() { return reinterpret_cast<CUnkRoundRobinOwner*>(this); }

    char m_unk0x00[0xf0];
    float m_x; // 0xf0
    float m_y; // 0xf4
};

// Each stick has one axis for either direction.
// FUNCTION: KNIGHTRIDER 0x004c7a20
void CUnkStickSender::Unk0x004c7a20()
{
    if (m_x < 0.0f) {
        Axes()->Unk0x004c6610(3, -m_x);
        Axes()->Unk0x004c6610(4, 0.0f);
    }
    else {
        Axes()->Unk0x004c6610(3, 0.0f);
        Axes()->Unk0x004c6610(4, m_x);
    }
    if (m_y < 0.0f) {
        Axes()->Unk0x004c6610(6, -m_y);
        Axes()->Unk0x004c6610(5, 0.0f);
    }
    else {
        Axes()->Unk0x004c6610(6, 0.0f);
        Axes()->Unk0x004c6610(5, m_y);
    }
}

class CUnkSettingTable {
public:
    bool Unk0x004c8b80(int p_key); // small_tables.cpp
};

// The program's calls into other libraries go through this one slot.
extern void(__stdcall* g_unk0x006adec0)(void*);
#define IMPORT_CALL(type) (reinterpret_cast<type>(g_unk0x006adec0))

extern BYTE g_unk0x0065b408[0x100]; // keyboard_keys.cpp

class CUnkKeyboard {
public:
    char Unk0x004c8bc0(int p_key);

    char m_unk0x00[0x184];
    bool m_shift; // 0x184
};

// The keyboard layout of the program, asked for once. Inlined. GUESSED NAME.
// GLOBAL: KNIGHTRIDER 0x0065b50c
// ?s_layout@?1??KeyboardLayout@@YAAAPAUHKL__@@XZ@4PAU2@A
// GLOBAL: KNIGHTRIDER 0x0065b508
// ??_B?1??KeyboardLayout@@YAAAPAUHKL__@@XZ@51
inline HKL& KeyboardLayout()
{
    static HKL s_layout = IMPORT_CALL(HKL(__stdcall*)(DWORD))(0);
    return s_layout;
}

// FUNCTION: KNIGHTRIDER 0x004c8bc0
char CUnkKeyboard::Unk0x004c8bc0(int p_key)
{
    WORD code = reinterpret_cast<CUnkSettingTable*>(this)->Unk0x004c8b80(p_key);
    HKL& layout = KeyboardLayout();
    if (m_shift) {
        g_unk0x0065b408[VK_SHIFT] = 0x80;
        IMPORT_CALL(BOOL(__stdcall*)(BYTE*))(g_unk0x0065b408);
    }
    if (!IMPORT_CALL(BOOL(__stdcall*)(BYTE*))(g_unk0x0065b408)) {
        return 0;
    }
    UINT key = IMPORT_CALL(UINT(__stdcall*)(UINT, UINT, HKL))(code, 1, layout);
    int character;
    int count = IMPORT_CALL(int(__stdcall*)(UINT, UINT, const BYTE*, LPWORD, UINT, HKL))(
        key, code, g_unk0x0065b408, reinterpret_cast<LPWORD>(&character), 0, layout);
    return count > 0 ? static_cast<char>(character) : static_cast<char>(0);
}
