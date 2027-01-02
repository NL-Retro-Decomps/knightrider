// The table of the keyboard's keys: the scan code of DirectInput, a number, and the character without and with shift.
// The names are ours, except CDaviRC.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CFixedProperty : public CDaviRC {
};

struct CUnkOptionRecord {
    CUnkOptionRecord(unsigned char p_code, int p_number, char p_plain, char p_shifted); // tiny_methods.cpp

    unsigned char m_code;              // 0x00
    int m_number;                      // 0x04
    char m_plain;                      // 0x08
    char m_shifted;                    // 0x09
    CDaviRCPtr<CFixedProperty> m_item; // 0x0c
};

struct CUnkSetting16 : public CUnkOptionRecord {
    __forceinline CUnkSetting16(unsigned char p_code, int p_number, char p_plain, char p_shifted)
        : CUnkOptionRecord(p_code, p_number, p_plain, p_shifted)
    {
    }
};

#pragma auto_inline(off)

// A static member, as the guard byte of its destruction shows (docs/COMPILER.md). The names are ours.
class CUnkKeyTable {
public:
    static CUnkSetting16 s_keys[106];
};

// The state of every key, which 0x004c8bc0 asks Windows for. It lies directly behind the table.
// GLOBAL: KNIGHTRIDER 0x0065b408
unsigned char g_unk0x0065b408[0x100];

// The guard byte that the function that destroys it tests. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0065b510
// $S4

// GLOBAL: KNIGHTRIDER 0x0065ad68
// CUnkKeyTable::s_keys
CUnkSetting16 CUnkKeyTable::s_keys[106] = {
    CUnkSetting16(0x01, 0, 27, 27),
    CUnkSetting16(0x02, 1, '1', '!'),
    CUnkSetting16(0x03, 2, '2', '@'),
    CUnkSetting16(0x04, 3, '3', '#'),
    CUnkSetting16(0x05, 4, '4', '$'),
    CUnkSetting16(0x06, 5, '5', '%'),
    CUnkSetting16(0x07, 6, '6', '^'),
    CUnkSetting16(0x08, 7, '7', '&'),
    CUnkSetting16(0x09, 8, '8', '*'),
    CUnkSetting16(0x0a, 9, '9', '('),
    CUnkSetting16(0x0b, 10, '0', ')'),
    CUnkSetting16(0x0c, 11, '-', '_'),
    CUnkSetting16(0x0d, 12, '=', '+'),
    CUnkSetting16(0x0e, 13, 8, 8),
    CUnkSetting16(0x0f, 14, 9, 9),
    CUnkSetting16(0x10, 15, 'q', 'Q'),
    CUnkSetting16(0x11, 16, 'w', 'W'),
    CUnkSetting16(0x12, 17, 'e', 'E'),
    CUnkSetting16(0x13, 18, 'r', 'R'),
    CUnkSetting16(0x14, 19, 't', 'T'),
    CUnkSetting16(0x15, 20, 'y', 'Y'),
    CUnkSetting16(0x16, 21, 'u', 'U'),
    CUnkSetting16(0x17, 22, 'i', 'I'),
    CUnkSetting16(0x18, 23, 'o', 'O'),
    CUnkSetting16(0x19, 24, 'p', 'P'),
    CUnkSetting16(0x1a, 25, '[', '{'),
    CUnkSetting16(0x1b, 26, ']', '}'),
    CUnkSetting16(0x1c, 27, 12, 12),
    CUnkSetting16(0x1d, 28, 0, 0),
    CUnkSetting16(0x1e, 29, 'a', 'A'),
    CUnkSetting16(0x1f, 30, 's', 'S'),
    CUnkSetting16(0x20, 31, 'd', 'D'),
    CUnkSetting16(0x21, 32, 'f', 'F'),
    CUnkSetting16(0x22, 33, 'g', 'G'),
    CUnkSetting16(0x23, 34, 'h', 'H'),
    CUnkSetting16(0x24, 35, 'j', 'J'),
    CUnkSetting16(0x25, 36, 'k', 'K'),
    CUnkSetting16(0x26, 37, 'l', 'L'),
    CUnkSetting16(0x27, 38, ';', ';'),
    CUnkSetting16(0x28, 39, '\'', '"'),
    CUnkSetting16(0x29, 40, '`', '~'),
    CUnkSetting16(0x2a, 41, 0, 0),
    CUnkSetting16(0x2b, 42, '\\', '|'),
    CUnkSetting16(0x2c, 43, 'z', 'Z'),
    CUnkSetting16(0x2d, 44, 'x', 'X'),
    CUnkSetting16(0x2e, 45, 'c', 'C'),
    CUnkSetting16(0x2f, 46, 'v', 'V'),
    CUnkSetting16(0x30, 47, 'b', 'B'),
    CUnkSetting16(0x31, 48, 'n', 'N'),
    CUnkSetting16(0x32, 49, 'm', 'M'),
    CUnkSetting16(0x33, 50, ',', '<'),
    CUnkSetting16(0x34, 51, '.', '>'),
    CUnkSetting16(0x35, 52, '/', '?'),
    CUnkSetting16(0x36, 53, 0, 0),
    CUnkSetting16(0x37, 54, '*', '*'),
    CUnkSetting16(0x38, 55, 0, 0),
    CUnkSetting16(0x39, 56, ' ', ' '),
    CUnkSetting16(0x3a, 57, 0, 0),
    CUnkSetting16(0x3b, 58, 0, 0),
    CUnkSetting16(0x3c, 59, 0, 0),
    CUnkSetting16(0x3d, 60, 0, 0),
    CUnkSetting16(0x3e, 61, 0, 0),
    CUnkSetting16(0x3f, 62, 0, 0),
    CUnkSetting16(0x40, 63, 0, 0),
    CUnkSetting16(0x41, 64, 0, 0),
    CUnkSetting16(0x42, 65, 0, 0),
    CUnkSetting16(0x43, 66, 0, 0),
    CUnkSetting16(0x44, 67, 0, 0),
    CUnkSetting16(0x45, 68, 0, 0),
    CUnkSetting16(0x46, 69, 0, 0),
    CUnkSetting16(0x47, 70, '7', '7'),
    CUnkSetting16(0x48, 71, '8', '8'),
    CUnkSetting16(0x49, 72, '9', '9'),
    CUnkSetting16(0x4a, 73, '-', '-'),
    CUnkSetting16(0x4b, 74, '4', '4'),
    CUnkSetting16(0x4c, 75, '5', '5'),
    CUnkSetting16(0x4d, 76, '6', '6'),
    CUnkSetting16(0x4e, 77, '+', '+'),
    CUnkSetting16(0x4f, 78, '1', '1'),
    CUnkSetting16(0x50, 79, '2', '2'),
    CUnkSetting16(0x51, 80, '3', '3'),
    CUnkSetting16(0x52, 81, '0', '0'),
    CUnkSetting16(0x53, 82, '.', '.'),
    CUnkSetting16(0x57, 83, 0, 0),
    CUnkSetting16(0x58, 84, 0, 0),
    CUnkSetting16(0x64, 85, 0, 0),
    CUnkSetting16(0x65, 86, 0, 0),
    CUnkSetting16(0x66, 87, 0, 0),
    CUnkSetting16(0x9c, 88, 0, 0),
    CUnkSetting16(0x9d, 89, 0, 0),
    CUnkSetting16(0xb5, 90, '/', '/'),
    CUnkSetting16(0xb7, 91, 0, 0),
    CUnkSetting16(0xb8, 92, 0, 0),
    CUnkSetting16(0xc7, 93, 0, 0),
    CUnkSetting16(0xc8, 94, 0, 0),
    CUnkSetting16(0xc9, 95, 0, 0),
    CUnkSetting16(0xcb, 96, 0, 0),
    CUnkSetting16(0xcd, 97, 0, 0),
    CUnkSetting16(0xcf, 98, 0, 0),
    CUnkSetting16(0xd0, 99, 0, 0),
    CUnkSetting16(0xd1, 100, 0, 0),
    CUnkSetting16(0xd2, 101, 0, 0),
    CUnkSetting16(0xd3, 102, 0, 0),
    CUnkSetting16(0xdb, 103, 0, 0),
    CUnkSetting16(0xdc, 104, 0, 0),
    CUnkSetting16(0xdd, 105, 0, 0),
};

#pragma auto_inline(on)
