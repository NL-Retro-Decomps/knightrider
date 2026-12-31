// The constructor of the description of a sound. CSoundDef is the game's name (from its RTTI); members are ours.

#include <stdlib.h>

#include "davi_rc.h"
#include "davi_string.h"

// LIBRARY: KNIGHTRIDER 0x0055967c
// __splitpath

class CSoundDef : public CDaviRC {
public:
    // The arguments are the name of the file and a flag; the classes below declare them as pointers.
    CSoundDef(void* p_unk1, void* p_unk2);
    virtual ~CSoundDef();

    void* m_sound;          // 0x08
    DaviString m_unk0x0c;   // 0x0c
    DaviString m_unk0x10;   // 0x10
    bool m_unk0x14;         // 0x14
    int m_unk0x18;          // 0x18
    int m_unk0x1c;          // 0x1c
    int m_unk0x20;          // 0x20
    int m_unk0x24;          // 0x24
};

// FUNCTION: KNIGHTRIDER 0x004d8d50
CSoundDef::CSoundDef(void* p_unk1, void* p_unk2)
    : m_sound(0), m_unk0x0c(*static_cast<const DaviString*>(p_unk1)),
      m_unk0x14(*reinterpret_cast<bool*>(&p_unk2)), m_unk0x18(0), m_unk0x1c(0), m_unk0x20(0), m_unk0x24(0)
{
    char drive[_MAX_DRIVE];
    char directory[_MAX_DIR];
    char name[_MAX_FNAME];
    char extension[_MAX_EXT];
    _splitpath(static_cast<const DaviString*>(p_unk1)->Text(), drive, directory, name, extension);

    if (m_unk0x0c.Find(":", 0) < 0) {
        m_unk0x0c = "file:" + m_unk0x0c;
    }
    m_unk0x10 = extension;
}
