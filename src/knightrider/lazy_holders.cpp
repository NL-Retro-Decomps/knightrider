// Makes an object the first time it is asked for. The names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

class CUnkObject0x00488e60 : public CDaviRC {
public:
    CUnkObject0x00488e60(bool p_first, bool p_second); // in leaf_methods_three.cpp

    char m_unk0x08[0x24 - 0x08];
};

class CUnkHolder0x0050ee10 {
public:
    CUnkObject0x00488e60* Unk0x0050ee10();

    char m_unk0x00[0x44];
    CDaviRCPtr<CUnkObject0x00488e60> m_object; // 0x44
};

class CUnkHolder0x0051fa20 {
public:
    CUnkObject0x00488e60* Unk0x0051fa20();

    char m_unk0x00[0x34];
    CDaviRCPtr<CUnkObject0x00488e60> m_object; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x0050ee10
CUnkObject0x00488e60* CUnkHolder0x0050ee10::Unk0x0050ee10()
{
    if (!m_object.Get()) {
        m_object = new CUnkObject0x00488e60(false, false);
    }
    return m_object.Get();
}

// FUNCTION: KNIGHTRIDER 0x0051fa20
CUnkObject0x00488e60* CUnkHolder0x0051fa20::Unk0x0051fa20()
{
    if (!m_object.Get()) {
        m_object = new CUnkObject0x00488e60(false, false);
    }
    return m_object.Get();
}
