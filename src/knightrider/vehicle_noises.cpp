// Small steps around sounds and files. The names are ours.

#include <io.h>
#include <sys/stat.h>

#include "davi_string.h"

class CUnkHeardThing {
public:
    void Unk0x005711b0(int p_sound); // leaf_methods_three.cpp
};

class CUnkPreFovPlayer {
public:
    void Unk0x00485710(float p_value, float p_time); // leaf_methods_three.cpp
};

extern int g_unk0x00659448;  // the player of the field of view
extern int* g_unk0x00659444; // the thing that is heard
extern const float g_unk0x00610d6c;

class CUnkViewReset {
public:
    void Unk0x00405de0(int p_unused);

    char m_unk0x00[0x10];
    float m_fov; // 0x10
    char m_unk0x14[0x20 - 0x14];
    int m_sound; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x00405de0
void CUnkViewReset::Unk0x00405de0(int p_unused)
{
    reinterpret_cast<CUnkHeardThing*>(g_unk0x00659444)->Unk0x005711b0(m_sound);
    reinterpret_cast<CUnkPreFovPlayer*>(g_unk0x00659448)->Unk0x00485710(m_fov, g_unk0x00610d6c);
}

extern void(__stdcall* g_unk0x006adec0)(void*);

class CUnkFileRemover {
public:
    bool Unk0x004bfdf0(const DaviString& p_path, int p_unused, int p_other);
};

// Makes a file writable and takes it away.
// FUNCTION: KNIGHTRIDER 0x004bfdf0
bool CUnkFileRemover::Unk0x004bfdf0(const DaviString& p_path, int p_unused, int p_other)
{
    DaviString path(p_path);
    _chmod(path.Text(), _S_IWRITE);
    return reinterpret_cast<int(__stdcall*)(const char*)>(g_unk0x006adec0)(path.Text()) != 0;
}

struct CUnkSoundBank {
    char m_unk0x00[0x1c];
    void* m_driver; // 0x1c
};

CUnkSoundBank* Unk0x004d6cc0(); // voice_factory.cpp

// The import of the sound library.
extern "C" __declspec(dllimport) void* __stdcall AIL_allocate_sample_handle(void* p_driver);

class CUnkPriorityList {
public:
    void Unk0x004d79b0(int p_priority, float p_time); // sibling_shapes.cpp
};

// The import of the sound library.
extern "C" __declspec(dllimport) void* __stdcall AIL_allocate_3D_sample_handle(void* p_provider);

struct CUnkSoundProvider {
    char m_unk0x00[0x220];
    void* m_provider; // 0x220
};

class CUnkRankedList {
public:
    void* Unk0x004d7a60(int p_priority, float p_time);
    void Unk0x004d7970(int p_rank); // leaf_methods_three.cpp
    void* Unk0x004d7a20(int p_rank);
};

// A new sample handle, after the sample of a rank has made room for it.
// Does not match yet: the original loads the rank into another register.
// FUNCTION: KNIGHTRIDER 0x004d7a20
void* CUnkRankedList::Unk0x004d7a20(int p_rank)
{
    void* sample = AIL_allocate_sample_handle(Unk0x004d6cc0()->m_driver);
    if (sample) {
        return sample;
    }
    Unk0x004d7970(p_rank);
    return AIL_allocate_sample_handle(Unk0x004d6cc0()->m_driver);
}

// A new 3D sample handle, after the sample of a priority has made room for it.
// FUNCTION: KNIGHTRIDER 0x004d7a60
void* CUnkRankedList::Unk0x004d7a60(int p_priority, float p_time)
{
    void* sample = AIL_allocate_3D_sample_handle(reinterpret_cast<CUnkSoundProvider*>(Unk0x004d6cc0())->m_provider);
    if (sample) {
        return sample;
    }
    reinterpret_cast<CUnkPriorityList*>(this)->Unk0x004d79b0(p_priority, p_time);
    return AIL_allocate_3D_sample_handle(reinterpret_cast<CUnkSoundProvider*>(Unk0x004d6cc0())->m_provider);
}
