// The constructor of CDaviNiApplication; its destructor is in ni_application_end.cpp. The class names that start with
// CDavi are the game's (from its RTTI); the other names are ours.

#define DAVI_RC_CALLS_BASE_CONSTRUCTOR

#include "ni_application.h"

// GLOBAL: KNIGHTRIDER 0x0065c9e0
CUnkBackColour g_unk0x0065c9e0;

// FUNCTION: KNIGHTRIDER 0x004836e0
CDaviNiApplication::CDaviNiApplication(
    void* p_instance,
    const DaviString& p_title,
    const DaviString& p_folder,
    int p_unk0,
    int p_unk1)
    : CUnkBase0x0047edd0(p_instance, p_title.Text(), p_unk0, p_unk1, 0, 0, 0), m_title(p_title), m_folder(p_folder),
      m_unk0xdd(false), m_unk0xde(false), m_unk0xe0(0), m_texts(0), m_unk0x160(0), m_unk0x164(0), m_unk0x168(0),
      m_unk0x16c(0), m_unk0x170(0), m_unk0x174(0), m_unk0x178(0), m_unk0x17c(0), m_unk0x180(0), m_holder(0),
      m_unk0x38c(0)
{
    SetBack(g_unk0x0065c9e0);
    m_geometry = new CUnkObject0x00488e60(false, false);
}
