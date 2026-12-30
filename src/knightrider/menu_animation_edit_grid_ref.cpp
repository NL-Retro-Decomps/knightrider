#include "ini_file_io.h"

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <string.h>

// The class name is the game's (from its RTTI). Members and functions are ours.

class CDaviMenuAnimation {
public:
    CDaviMenuAnimation(const DaviString& p_name, int p_first, int p_last, float p_duration) throw();

    char m_unk0x00[0x08];
    DaviString m_name; // 0x08
    int m_unk0x0c;
    int m_first;       // 0x10
    int m_last;        // 0x14
    int m_unk0x18;
    float m_duration;  // 0x1c
    char m_unk0x20[0x2c - 0x20];
};

// What holds the animations of a grid.
class CUnkGridAnimations : public CDaviRC {
public:
    char m_unk0x08[0x10 - 0x08];
    CDaviMenuAnimation** m_items; // 0x10
    int m_count;                  // 0x14
};

struct CUnkGridOfRef {
    char m_unk0x00[0xc4];
    CDaviRCPtr<CUnkGridAnimations> m_animations; // 0xc4
};

class CDaviMenuAnimationEditGridRef {
public:
    // name guessed: virtual function, slot 3 (offset 0x0c) of the vtable at 0x00611a18
    void Unk0x00497920();
    CDaviMenuAnimation* Unk0x00497940();

private:
    char m_pad0x00[0x10];  // 0x00
    DaviString m_name;     // 0x10
    CUnkGridOfRef* m_grid; // 0x14
    NiFile* m_unk0x18;     // 0x18
};

// FUNCTION: KNIGHTRIDER 0x00497920
void CDaviMenuAnimationEditGridRef::Unk0x00497920()
{
    if (m_unk0x18) {
        delete m_unk0x18;
    }
    m_unk0x18 = 0;
}

static inline CDaviMenuAnimation* FindAnimation(CUnkGridAnimations* p_animations, const DaviString& p_name)
{
    for (int i = 0; i < p_animations->m_count; i++) {
        int order = _strcmpi(DaviString(p_animations->m_items[i]->m_name).Text(), p_name.Text());
        if (order == 0) {
            return p_animations->m_items[i];
        }
    }
    return 0;
}

// Makes a copy of the grid's animation of this name.
// FUNCTION: KNIGHTRIDER 0x00497940
CDaviMenuAnimation* CDaviMenuAnimationEditGridRef::Unk0x00497940()
{
    CDaviRCPtr<CUnkGridAnimations> animations = m_grid->m_animations;
    CDaviMenuAnimation* found = FindAnimation(animations.Get(), m_name);
    m_unk0x18 = reinterpret_cast<NiFile*>(
        new CDaviMenuAnimation(found->m_name, found->m_first, found->m_last, found->m_duration));
    return reinterpret_cast<CDaviMenuAnimation*>(m_unk0x18);
}
