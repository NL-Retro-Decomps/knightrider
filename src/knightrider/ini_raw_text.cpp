#include "ini_raw_text.h"

int ComparePath(const char* p_a, const char* p_b);

// FUNCTION: KNIGHTRIDER 0x004e0890
CDaviIniRawTextEntry::CDaviIniRawTextEntry(const DaviString& p_name, const DaviString& p_text)
    : m_name(p_name), m_text(new PackedText(p_text.Text(), p_text.Length() + 1))
{
}

// SYNTHETIC: KNIGHTRIDER 0x004e0900
// CDaviIniRawTextEntry::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004e0950
int CompareRawText(CDaviRCPtr<CDaviIniRawTextEntry> p_entry, const DaviString& p_name)
{
    return ComparePath(p_entry->Name().Text(), p_name.Text());
}

// FUNCTION: KNIGHTRIDER 0x004e09a0
DaviString CDaviIniRawTextEntry::Text() const
{
    DaviString text;
    m_text->Unpack(text);
    return text;
}
