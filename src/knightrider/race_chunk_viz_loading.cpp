// Loading the chunks of a race from the track and the settings. CDaviRaceChunkVizMgr and the names of the ini file are the
// game's (from its RTTI), and so are the words of the settings; the other names are ours.

#include "davi_setting.h"
#include "ini_file.h"

#include <string.h>

class CUnkSystemNode {
public:
    virtual ~CUnkSystemNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviGameState;

// The linker kept one copy constructor for all counted pointers.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    CDaviGameState* m_object;
};
typedef CDaviRCPtr<CDaviGameState> CUnkPassedPtr;

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // the path of a file

    // As CUnkApplicationSlots::SettingsPath in hundred_byte_methods.cpp, with the same member.
    DaviString SettingsPath() { return Unk0x004844c0(m_settings, "root"); }

    char m_unk0x00[0xd8];
    DaviString m_settings; // 0xd8
};

class CUnk0x004d18a0 {
public:
    char m_unk0x00[0x08];
    CUnk0x004844c0* m_application; // 0x08
};

// The chunks of the track. CUnkRoadFollower of race_chunk_viz_placing.cpp is the same class; both names are in use for its
// functions, so each file keeps the one of the function that it calls.
class CUnkChunkSystem {
public:
    // chunk_system_setup.cpp
    void Unk0x004ae530(CDaviRCPtr<CUnkSystemNode> p_track, CDaviRCPtr<CDaviIniFile> p_file, CUnk0x004d18a0* p_game);

    // LIKELY a function of its own: 0x004b0590 reads the pointer once for these four, and again for each of the others.
    void SetLook(int p_ahead, int p_back, int p_opposite)
    {
        m_ahead = p_ahead;
        m_back = p_back;
        m_opposite = p_opposite;
        m_unk0xb5 = true;
    }

    char m_unk0x00[0xa8];
    int m_ahead;            // 0xa8: how many chunks it looks ahead
    int m_back;             // 0xac: how many it looks back
    int m_opposite;         // 0xb0: the range against the direction of the race
    bool m_leaveDelimiters; // 0xb4
    bool m_unk0xb5;
    bool m_unk0xb6;
};
typedef void (CUnkChunkSystem::*CUnkSetUp)(CUnkPassedPtr p_track, CUnkPassedPtr p_file, CUnk0x004d18a0* p_game);

// In the program this function is virtual: vtable+0x04 of 0x00612aa0.
class CDaviRaceChunkVizMgr {
public:
    void Unk0x004b0590(CDaviRCPtr<CUnkSystemNode> p_track, CUnk0x004d18a0* p_game);

    char m_unk0x00[0x0c];
    bool m_unk0x0c;
    char m_unk0x0d[0x14 - 0x0d];
    CUnkChunkSystem* m_track; // 0x14: made by the constructor (twin_copies.cpp)
    bool m_unk0x18;
    DaviString m_settings; // 0x1c: the name of the file, or empty for that of the application
};

// A setting that is not from 1 to 100 gets another value, which is not always the one for a setting that is missing.
// FUNCTION: KNIGHTRIDER 0x004b0590
void CDaviRaceChunkVizMgr::Unk0x004b0590(CDaviRCPtr<CUnkSystemNode> p_track, CUnk0x004d18a0* p_game)
{
    DaviString name(m_settings);
    if (strcmp(name.Text(), "") == 0) {
        name = p_game->m_application->SettingsPath();
    }
    CDaviRCPtr<CDaviIniFile> file = CDaviIniFileSystem::OpenDefault(name);
    CDaviIniFile* settings = file.Get();
    IniSection* section =
        reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(settings)->Unk0x004dc210("ChunkSystem"));
    int ahead = section->GetIntOrAdd("LookAheadNrChunks", 50);
    if (ahead < 1 || ahead > 100) {
        ahead = 50;
    }
    int opposite = section->GetIntOrAdd("LookRangeOppositeDirection", 15);
    if (opposite < 1 || opposite > 100) {
        opposite = 50;
    }
    int back = section->GetIntOrAdd("LookBackNrChunks", 5);
    if (back < 1 || back > 100) {
        back = 8;
    }
    bool leaveDelimiters = section->GetBoolOrAdd("DebugLeaveDelimitersInScene", false);
    static_cast<CDaviIniDiskFile*>(settings)->Save();
    m_track->m_unk0xb6 = m_unk0x0c;
    m_track->m_leaveDelimiters = leaveDelimiters;
    m_track->SetLook(ahead, back, opposite);
    // Through another type of the same function, so that the copies of the two pointers are calls.
    (m_track->*reinterpret_cast<CUnkSetUp>(&CUnkChunkSystem::Unk0x004ae530))(
        reinterpret_cast<const CUnkPassedPtr&>(p_track), reinterpret_cast<const CUnkPassedPtr&>(file), p_game);
}
