#include "menu_control_field.h"

// FUNCTION: KNIGHTRIDER 0x00499600
CDaviMenuControlField::CDaviMenuControlField() : m_unk0x08(0), m_unk0x0c(0), m_unk0x10("")
{
}

// FUNCTION: KNIGHTRIDER 0x00499690
CDaviMenuControlField::~CDaviMenuControlField()
{
    m_unk0x08 = 0;
    m_unk0x0c = 0;
    m_unk0x10 = "";
}
