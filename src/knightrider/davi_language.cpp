#include "davi_language.h"

// FUNCTION: KNIGHTRIDER 0x004dde70
int CUnk0x004ddfc0::Compare(CUnkText* p_text, const int& p_id)
{
    if (p_text->m_id < p_id) {
        return -1;
    }
    return p_id < p_text->m_id;
}

// FUNCTION: KNIGHTRIDER 0x004dde90
CUnk0x004ddfc0::CUnk0x004ddfc0() : m_texts(Compare)
{
}

// FUNCTION: KNIGHTRIDER 0x004ddf50
CUnk0x004ddfc0::~CUnk0x004ddfc0()
{
    for (int i = 0; i < m_texts.Count(); i++) {
        delete m_texts[i];
    }
    m_texts.Clear(true);
}

// SYNTHETIC: KNIGHTRIDER 0x004ddec0
// CUnk0x004ddfc0::`scalar deleting destructor'

// An inline function, so that its static has a symbol reccmp can pair.
inline const DaviString& EmptyText()
{
    static DaviString empty;
    return empty;
}

// GLOBAL: KNIGHTRIDER 0x0065b61c
// ?empty@?1??EmptyText@@YAABVDaviString@@XZ@4V2@A

// GLOBAL: KNIGHTRIDER 0x0065b620
// ??_B?1??EmptyText@@YAABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x004de310
// ?empty@?1??EmptyText@@YAABVDaviString@@XZ@$AV1@A

// The text with this number, or an empty one.
// FUNCTION: KNIGHTRIDER 0x004de250
const DaviString& CUnk0x004ddfc0::Unk0x004de250(int p_id)
{
    int index = m_texts.IndexOf(p_id);
    if (index >= 0 && index < m_texts.Count()) {
        return m_texts[index]->m_text;
    }
    return EmptyText();
}
