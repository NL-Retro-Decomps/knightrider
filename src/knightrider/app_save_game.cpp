#include "davi_archive.h"

// CAppSaveGame loading and saving what the game keeps, with the two visitors it does that with. The class names
// are the game's (from its RTTI); the members and the functions are ours.

// member_constructors2.cpp has the constructor.
class CGameDataVisitor {
public:
    CGameDataVisitor();
    virtual void Unk0x00();

    bool m_unk0x04; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00616658
class CSaveVisitor : public CGameDataVisitor {
public:
    CSaveVisitor(CUnkArchive* p_archive);
    virtual void Unk0x00();

    CUnkArchive* m_archive; // 0x08
};

// VTABLE: KNIGHTRIDER 0x00616670
class CLoadVisitor : public CGameDataVisitor {
public:
    CLoadVisitor(CUnkArchive* p_archive);
    virtual void Unk0x00();

    CUnkArchive* m_archive; // 0x08
};

// One part of the game's data: it lets a visitor look at it.
class CUnkVisited {
public:
    virtual void Unk0x00();
    virtual bool Unk0x04(CGameDataVisitor* p_visitor);
};

class CUnkGameData {
public:
    char m_unk0x00[0xcc];
    CUnkVisited m_unk0xcc; // 0xcc
    char m_unk0xd0[0xe0 - 0xd0];
    CUnkVisited m_unk0xe0; // 0xe0
    char m_unk0xe4[0x198 - 0xe4];
    CUnkVisited m_unk0x198; // 0x198
    char m_unk0x19c[0x1b0 - 0x19c];
    CUnkVisited m_unk0x1b0; // 0x1b0
    char m_unk0x1b4[0x1c8 - 0x1b4];
    CUnkVisited m_unk0x1c8; // 0x1c8
};

class CAppSaveGame {
public:
    bool Unk0x0052f270(CUnkArchive* p_archive);
    bool Unk0x0052f2d0(CUnkArchive* p_archive);
    bool Unk0x0052f310(CGameDataVisitor* p_visitor);

    char m_unk0x00[0x14];
    bool m_unk0x14;       // 0x14
    int m_version;        // 0x18
    CUnkGameData* m_data; // 0x1c
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0052f3d0
CSaveVisitor::CSaveVisitor(CUnkArchive* p_archive) : m_archive(p_archive)
{
}

// FUNCTION: KNIGHTRIDER 0x0052f3f0
CLoadVisitor::CLoadVisitor(CUnkArchive* p_archive) : m_archive(p_archive)
{
}

// FUNCTION: KNIGHTRIDER 0x0052f310
bool CAppSaveGame::Unk0x0052f310(CGameDataVisitor* p_visitor)
{
    bool result = false;
    if (m_data) {
        if (!m_data->m_unk0xcc.Unk0x04(p_visitor)) {
            return false;
        }
        if (!m_data->m_unk0x198.Unk0x04(p_visitor)) {
            return false;
        }
        if (!m_data->m_unk0x1b0.Unk0x04(p_visitor)) {
            return false;
        }
        if (!m_data->m_unk0x1c8.Unk0x04(p_visitor)) {
            return false;
        }
        if (!m_data->m_unk0xe0.Unk0x04(p_visitor)) {
            return false;
        }
        result = true;
    }
    return result;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0052f270
bool CAppSaveGame::Unk0x0052f270(CUnkArchive* p_archive)
{
    int version;
    p_archive->Unk0x004bf990(version);
    if (version != m_version) {
        return false;
    }
    CLoadVisitor visitor(p_archive);
    visitor.m_unk0x04 = m_unk0x14;
    return Unk0x0052f310(&visitor);
}

// FUNCTION: KNIGHTRIDER 0x0052f2d0
bool CAppSaveGame::Unk0x0052f2d0(CUnkArchive* p_archive)
{
    p_archive->Unk0x004bf930(m_version);
    CSaveVisitor visitor(p_archive);
    visitor.m_unk0x04 = m_unk0x14;
    return Unk0x0052f310(&visitor);
}

// member_constructors2.cpp has the constructor.
class CSizeOfVisitor : public CGameDataVisitor {
public:
    CSizeOfVisitor(void* p_sizer);
    virtual void Unk0x00();

    void* m_sizer; // 0x08
    int m_size;    // 0x0c
};

class CUnkSaveSizer {
public:
    int Unk0x0052f230(void* p_sizer);

    char m_unk0x00[0x14];
    bool m_unk0x14; // 0x14
};

// How many bytes the game's data takes, or -1.
// FUNCTION: KNIGHTRIDER 0x0052f230
int CUnkSaveSizer::Unk0x0052f230(void* p_sizer)
{
    CSizeOfVisitor visitor(p_sizer);
    visitor.m_unk0x04 = m_unk0x14;
    if (!reinterpret_cast<CAppSaveGame*>(this)->Unk0x0052f310(&visitor)) {
        return -1;
    }
    return visitor.m_size;
}
