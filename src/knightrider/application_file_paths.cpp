// Where the game looks for a file, by the kind of file. CApplication and CDaviNiApplication are the game's names (from its
// RTTI); the other names are ours.

#include "application_object.h"
#include "davi_string.h"

#include <string.h>

// Two functions of the application, under the names of the files that have them.
class CUnkLanguages {
public:
    DaviString Unk0x0041a890(int p_language) const; // leaf_methods_four.cpp: the name, such as "dutch" for 0
};

class CLeaf0x0041a880 {
public:
    int Unk0x0041a880(int p_unk); // leaf_getters_50.cpp: 1, English, instead of 0, Dutch
};

// Only what is used here of the object that application_play_setup.cpp makes.
struct CUnkPlaySetup {
    char m_unk0x00[0xc8];
    int m_language; // 0xc8: at 0x20 of the CMenuSettings at 0xa8, where 0x0041a680 sets it (application_settings.cpp)
    char m_unk0xcc[0x188 - 0xcc];
    int m_detail; // 0x188: in the CGeneralOptions at 0xcc; form_graphics_showing.cpp
};

// The path of a file. An override: the tables of CDaviNiApplication (0x00610dbc) and of CApplication (0x0060eae4) have
// 0x004843a0 and this one in the same place, 0xd0. The two are not declared virtual here, because the classes do not have
// the other functions of their tables yet; this one calls the other directly. A track has a folder of its own: "x.opt" is
// "x/x.opt", and "x.ini" is "x/x_High.ini", by the detail that is chosen; any other name of this kind gives only the folder
// of the tracks. For sounds and videos the game takes English instead of Dutch.
// FUNCTION: KNIGHTRIDER 0x0041a920
DaviString CApplication::Unk0x0041a920(const DaviString& p_name, const DaviString& p_kind)
{
    const int& language = m_setup->m_language;
    if (strcmpi(p_kind.Text(), "Tracks") == 0) {
        DaviString folder("");
        DaviString file("");
        int end = p_name.FindNoCase(".opt", 0);
        if (end >= 0) {
            folder = DaviString(p_name, 0, end) + "/";
            file = p_name;
        }
        end = p_name.FindNoCase(".ini", 0);
        if (end >= 0) {
            DaviString detail("");
            switch (m_setup->m_detail) {
            case 0:
                detail = "_Low";
                break;
            case 1:
                detail = "_Normal";
                break;
            case 2:
                detail = "_High";
                break;
            case 3:
                detail = "_Outrageous";
                break;
            }
            folder = DaviString(p_name, 0, end) + "/";
            file = DaviString(p_name, 0, end) + detail + ".ini";
        }
        return "data/tracks/" + folder + file;
    }
    if (strcmpi(p_kind.Text(), "MenuNif") == 0) {
        return "data/menu/" + p_name;
    }
    if (strcmpi(p_kind.Text(), "SoundMenu") == 0) {
        return "Data/Sound/Menu/" + p_name;
    }
    // Pointers, because the files of these two functions have them in other classes. With inline functions of this class in
    // their place the compiler makes the strings in another order.
    CUnkLanguages* languages = reinterpret_cast<CUnkLanguages*>(this);
    CLeaf0x0041a880* spoken = reinterpret_cast<CLeaf0x0041a880*>(this);
    if (strcmpi(p_kind.Text(), "TextLanguage") == 0) {
        return "data/text/" + languages->Unk0x0041a890(language) + "/" + p_name;
    }
    if (strcmpi(p_kind.Text(), "VideoLanguage") == 0) {
        return "data/video/" + languages->Unk0x0041a890(spoken->Unk0x0041a880(language)) + "/" + p_name;
    }
    if (strcmpi(p_kind.Text(), "SoundLanguage") == 0) {
        return "data/sound/" + languages->Unk0x0041a890(spoken->Unk0x0041a880(language)) + "/" + p_name;
    }
    if (strcmpi(p_kind.Text(), "SoundMenuLanguage") == 0) {
        return "data/sound/menu/" + languages->Unk0x0041a890(spoken->Unk0x0041a880(language)) + "/" + p_name;
    }
    return Unk0x004843a0(p_name, p_kind);
}
