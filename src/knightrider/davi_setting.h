#ifndef DAVI_SETTING_H
#define DAVI_SETTING_H

// The settings in an ini file, as the game reads them. The names are ours.

#include "davi_string.h"

class CDaviSettingInfo {
public:
    // 0x004b9a60: takes the help text of a setting and does nothing with it.
    void Unk0x004b9a60(const DaviString& p_help);

    DaviString Unk0x004dd850();                     // the value
    unsigned int Unk0x004dd910();                   // the number of values
    DaviString Unk0x004dd930(unsigned int p_index); // one value
};

class CDaviSettingCategory {
public:
    CDaviSettingInfo* Unk0x004dca10(const char* p_name, const char* p_default);
};

class CDaviSettingList {
public:
    CDaviSettingCategory* Unk0x004dc210(const char* p_name);
};

#endif
