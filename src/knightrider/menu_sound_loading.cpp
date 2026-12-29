// Makes the speaker of the menu sounds and has it read its three files. The names are ours.

#include "davi_string.h"

class CUnkScriptSpeaker {
public:
    CUnkScriptSpeaker();

    virtual void Unk0();
    virtual void Read(const DaviString& p_file, int p_kind, int p_unk);

    char m_unk0x04[0x4c - 0x04];
    DaviString m_folder; // 0x4c
};

// Each of these steps is matched in another file, under a class name of its own.
class CLeaf0x004e8a00 {
public:
    void Unk0x004e8a00();
};

class CUnkVolumes {
public:
    void Unk0x004e8870(bool p_on);
    void Unk0x004e88c0(bool p_on);
};

class CUnkBatch {
public:
    void Unk0x004e8a10();
};

extern CUnkScriptSpeaker* g_unk0x0065bbf0; // effect_and_level_forwards.cpp

class CUnkMenuSoundLoader {
public:
    bool Unk0x0053b660(const DaviString& p_folder, const DaviString& p_speechFolder);
};

inline CUnkScriptSpeaker* Speaker()
{
    if (!g_unk0x0065bbf0) {
        g_unk0x0065bbf0 = new CUnkScriptSpeaker;
    }
    return g_unk0x0065bbf0;
}

// FUNCTION: KNIGHTRIDER 0x0053b660
bool CUnkMenuSoundLoader::Unk0x0053b660(const DaviString& p_folder, const DaviString& p_speechFolder)
{
    CUnkScriptSpeaker* speaker = Speaker();
    reinterpret_cast<CLeaf0x004e8a00*>(speaker)->Unk0x004e8a00();
    speaker->Unk0();
    reinterpret_cast<CUnkVolumes*>(speaker)->Unk0x004e8870(true);
    reinterpret_cast<CUnkVolumes*>(speaker)->Unk0x004e88c0(true);
    speaker->m_folder = p_folder;
    speaker->Read("MenuMusic.ini", 2, 0);
    speaker->Read("MenuSFX.ini", 0, 0);
    speaker->m_folder = p_speechFolder;
    speaker->Read("MenuSpeech.ini", 0, 0);
    reinterpret_cast<CUnkBatch*>(speaker)->Unk0x004e8a10();
    return true;
}

class CUnkMenuSfxLoader {
public:
    void Unk0x0053fd70();
};

// FUNCTION: KNIGHTRIDER 0x0053fd70
void CUnkMenuSfxLoader::Unk0x0053fd70()
{
    CUnkScriptSpeaker* speaker = Speaker();
    reinterpret_cast<CLeaf0x004e8a00*>(speaker)->Unk0x004e8a00();
    speaker->Unk0();
    reinterpret_cast<CUnkVolumes*>(speaker)->Unk0x004e8870(true);
    reinterpret_cast<CUnkVolumes*>(speaker)->Unk0x004e88c0(true);
    {
        DaviString folder("SoundMenu");
        speaker->m_folder = folder;
    }
    speaker->Read("MenuSFX.ini", 0, 0);
    reinterpret_cast<CUnkBatch*>(speaker)->Unk0x004e8a10();
}

