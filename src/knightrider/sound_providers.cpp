// Listing the 3D providers of the sound library. All names are ours.

#include "davi_string.h"

#include <string.h>

// The import of the sound library.
extern "C" __declspec(dllimport) int __stdcall AIL_enumerate_3D_providers(int* p_next, int* p_provider,
                                                                         char** p_name);

class CUnkProviders {
public:
    void Unk0x004d71e0();

    char m_unk0x00[0x20];
    DaviString m_names[0x40]; // 0x20
    int m_providers[0x40];    // 0x120
    char m_unk0x220[4];
    int m_fast2d; // 0x224
    int m_count;  // 0x228
};

// FUNCTION: KNIGHTRIDER 0x004d71e0
void CUnkProviders::Unk0x004d71e0()
{
    int count = 0;
    int next = 0;
    char* name;
    while (AIL_enumerate_3D_providers(&next, &m_providers[count], &name)) {
        if (static_cast<unsigned int>(count) >= 0x40) {
            break;
        }
        m_names[count] = name;
        if (strstr(m_names[count].Text(), "Miles Fast 2D")) {
            m_fast2d = count;
        }
        count++;
    }
    m_count = count;
}
