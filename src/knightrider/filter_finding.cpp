// The reverb filter is looked up among the filters of the sound library. The names are ours.

#include <string.h>

// The import of the sound library.
extern "C" __declspec(dllimport) int __stdcall AIL_enumerate_filters(int* p_next, int* p_provider, char** p_name);

extern void(__stdcall* g_unk0x006adec0)(void*); // deleting_destructors.cpp

typedef void(__stdcall* CUnkFilterOpen)(int p_provider, void* p_driver);

class CUnkFilters {
public:
    void Unk0x004d7140();

    char m_unk0x00[0x1c];
    void* m_driver; // 0x1c
    char m_unk0x20[0x22c - 0x20];
    int m_reverb; // 0x22c
};

// FUNCTION: KNIGHTRIDER 0x004d7140
void CUnkFilters::Unk0x004d7140()
{
    int count = 0;
    int next = 0;
    int provider;
    char* name;
    while (AIL_enumerate_filters(&next, &provider, &name)) {
        if (static_cast<unsigned int>(count) >= 0x40) {
            break;
        }
        if (!strcmp(name, "Reverb3 Filter")) {
            m_reverb = provider;
            reinterpret_cast<CUnkFilterOpen>(g_unk0x006adec0)(provider, m_driver);
            break;
        }
        count++;
    }
}
