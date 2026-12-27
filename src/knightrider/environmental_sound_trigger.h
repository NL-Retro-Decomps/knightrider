// The class name is the game's (from its RTTI). data/classes.tsv lists CDaviGameObjectPhantom as the first
// base; the base part stays padding, and the other names are ours.

#ifndef ENVIRONMENTAL_SOUND_TRIGGER_H
#define ENVIRONMENTAL_SOUND_TRIGGER_H

class CEnvironmentalSoundTriggerType;

class CEnvironmentalSoundTrigger {
public:
    CEnvironmentalSoundTrigger(void* p_unk, CEnvironmentalSoundTriggerType* p_type);
    virtual ~CEnvironmentalSoundTrigger();

private:
    char m_unk0x04[0xe8];
};

#endif
