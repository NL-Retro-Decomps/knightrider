#ifndef INI_RAW_TEXT_H
#define INI_RAW_TEXT_H

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// The text of an ini file, kept in memory. The class name CDaviIniRawTextEntry is the game's (from its RTTI),
// the other names are ours.

// Between DaviMem::CAllocator and CDaviLzssCodec. Not decoded yet; it seems to keep the text compressed.
class PackedText {
public:
    PackedText(const char* p_text, unsigned int p_size);
    ~PackedText();

    void Unpack(DaviString& p_text) const;

private:
    char m_unknown[0x10];
};

// SIZE 0x10
// VTABLE: KNIGHTRIDER 0x00613b98
class CDaviIniRawTextEntry : public CDaviRC {
public:
    CDaviIniRawTextEntry(const DaviString& p_name, const DaviString& p_text);
    ~CDaviIniRawTextEntry() { delete m_text; }

    DaviString Text() const;
    const DaviString& Name() const { return m_name; }

private:
    DaviString m_name;  // 0x08
    PackedText* m_text; // 0x0c
};

int CompareRawText(CDaviRCPtr<CDaviIniRawTextEntry> p_entry, const DaviString& p_name);

#endif
