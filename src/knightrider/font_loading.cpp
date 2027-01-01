// Makes a font and reads its two files of settings. CDaviNiFont is the game's name (from its RTTI), the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

class CDaviNiFont : public CDaviRC {
public:
    CDaviNiFont();
    virtual ~CDaviNiFont();

    bool Unk0x00486a80(CDaviIniFile* p_file, int p_unk); // font_description_reading.cpp

    char m_unk0x08[0x140c - 0x08];
    DaviString m_name; // 0x140c: the name that it is looked up by
    char m_unk0x1410[0x1434 - 0x1410];
};

class CUnkGlyphReader : public CDaviNiFont {
public:
    bool Unk0x004868b0(CDaviIniFile* p_file); // font_glyph_reading.cpp
};

// The application, as far as it finds files.
class CUnkFileFinder {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void v38(), v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c();
    virtual void v70(), v74(), v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98(), v9c(), va0(), va4(), va8();
    virtual void vac(), vb0(), vb4(), vb8(), vbc(), vc0(), vc4(), vc8(), vcc();
    virtual DaviString Path(const DaviString& p_name, const DaviString& p_folder); // vtable+0xd0

    DaviString PathOf(const DaviString& p_name, const DaviString& p_folder)
    {
        DaviString path = Path(p_name, p_folder);
        return path;
    }
};

class CUnkLoadedFont;

// Does not match yet: the original has the whole end of the function for both failures, here they share one.
// Nothing when one of the two parts of the file is not there.
// FUNCTION: KNIGHTRIDER 0x00486c00
CUnkLoadedFont* Unk0x00486c00(const DaviString& p_name, void* p_application)
{
    CDaviNiFont* font = new CDaviNiFont;
    font->m_name = p_name;
    DaviString path = static_cast<CUnkFileFinder*>(p_application)->PathOf(p_name, "Ini");
    CDaviRCPtr<CDaviIniFile> file = CDaviIniFileSystem::OpenDefault(path);
    if (!font->Unk0x00486a80(file.Get(), reinterpret_cast<int>(p_application))) {
        delete font;
        return 0;
    }
    if (!static_cast<CUnkGlyphReader*>(font)->Unk0x004868b0(file.Get())) {
        delete font;
        return 0;
    }
    file = 0;
    return reinterpret_cast<CUnkLoadedFont*>(font);
}
