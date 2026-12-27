// The class name is the game's (from its RTTI). data/classes.tsv lists CDaviGameObjectPhantom as the first
// base; the base part stays padding, and the other names are ours.

#ifndef ENVIRONMENTAL_SOUND_TRIGGER_H
#define ENVIRONMENTAL_SOUND_TRIGGER_H

class CEnvironmentalSoundTriggerType;

class CDaviGameObjectPhantom {
public:
    virtual ~CDaviGameObjectPhantom();
};

// VTABLE: KNIGHTRIDER 0x0061643c
class CEnvironmentalSoundTrigger : public CDaviGameObjectPhantom {
public:
    CEnvironmentalSoundTrigger(); // only so that the compiler writes the table
    CEnvironmentalSoundTrigger(void* p_unk, CEnvironmentalSoundTriggerType* p_type);

private:
    char m_unk0x04[0xe8];
};

#endif
