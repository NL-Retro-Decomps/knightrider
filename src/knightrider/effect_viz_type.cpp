// How an effect is shown is read from its settings. The class names are ours.

#include <string.h>

#include "davi_setting.h"
#include "davi_string.h"

class IniSection {
public:
    DaviString ReadString(const char* p_key, const char* p_default) const; // ini_file.cpp
};

class CUnkEffectSetup {
public:
    void Unk0x004e9830(void* p_unk, void* p_file);

    char m_unk0x00[0xcc];
    int m_vizType; // 0xcc
};

// FUNCTION: KNIGHTRIDER 0x004e9830
void CUnkEffectSetup::Unk0x004e9830(void* p_unk, void* p_file)
{
    DaviString type = reinterpret_cast<IniSection*>(static_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("Effect"))
                          ->ReadString("VizType", "");
    if (type.Length() > 0) {
        if (!_strcmpi(type.Text(), "STATIC")) {
            m_vizType = 2;
        }
        else if (!_strcmpi(type.Text(), "DYNAMIC")) {
            m_vizType = 1;
        }
        else if (!_strcmpi(type.Text(), "IGNORE")) {
            m_vizType = 0;
        }
        else if (!_strcmpi(type.Text(), "PERMANENT")) {
            m_vizType = 3;
        }
        else {
            m_vizType = 2;
        }
    }
}
