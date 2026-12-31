// The constructor of a sound that is described by its file. CSoundDef is the game's name (from its RTTI), the
// others are ours.

#include <stdlib.h>

#include "davi_rc.h"
#include "davi_string.h"

class CSoundDef : public CDaviRC {
public:
    CSoundDef(const DaviString& p_name, bool p_stream);
    virtual ~CSoundDef();

    int m_unk0x08;
    DaviString m_name;      // 0x0c
    DaviString m_extension; // 0x10
    bool m_stream;          // 0x14
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
};

// A name without a kind of place in front of it is a file.
// FUNCTION: KNIGHTRIDER 0x004d8d50
CSoundDef::CSoundDef(const DaviString& p_name, bool p_stream)
    : m_unk0x08(0), m_name(p_name), m_stream(p_stream), m_unk0x18(0), m_unk0x1c(0), m_unk0x20(0), m_unk0x24(0)
{
    char drive[_MAX_DRIVE];
    char directory[_MAX_DIR];
    char file[_MAX_FNAME];
    char extension[_MAX_EXT];
    _splitpath(p_name.Text(), drive, directory, file, extension);
    bool plain = m_name.Find(":", 0) < 0;
    if (plain) {
        m_name = "file:" + m_name;
    }
    m_extension = extension;
}
