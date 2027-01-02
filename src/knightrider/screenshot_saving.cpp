// Saving a picture of the screen. NiFile and NiNode are the game's names (from its RTTI) and the texts are the program's; the
// other names are ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"
#include "ini_file_io.h"

class CUnkOwnCounted {
public:
    void AddRef() { m_refs++; }
    void Unk0x00403d90(); // node_iterators.cpp: lets go of it

    void* m_vtable;
    int m_refs; // 0x04
};

class NiNode;

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // leaf_getters_100c.cpp

    NiNode* m_object; // 0x00
};

// The pointer of view_and_curve_steps.cpp. Here its making from a plain pointer and its release are calls.
template <class T>
struct CUnkGrabPtr {
    CUnkGrabPtr(NiNode* p_node)
    {
        reinterpret_cast<CDaviRCPtr<NiNode>*>(this)->CDaviRCPtr<NiNode>::CDaviRCPtr(p_node);
    }
    CUnkGrabPtr(const CUnkGrabPtr<T>& p_other);
    ~CUnkGrabPtr()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }

    T* m_object; // 0x00
};

class CUnkGrabbed;
typedef CUnkGrabPtr<CUnkGrabbed> CUnkPicturePointer;

// The same pointer as a variable. Its end is the call to 0x00490a00, which has this name.
class CUnkHullPartPtr {
public:
    CUnkHullPartPtr() : m_object(0) {}
    ~CUnkHullPartPtr(); // target_settings.cpp

    void operator=(const CUnkPicturePointer& p_other)
    {
        if (p_other.m_object) {
            reinterpret_cast<CUnkOwnCounted*>(p_other.m_object)->AddRef();
        }
        if (m_object) {
            m_object->Unk0x00403d90();
        }
        m_object = reinterpret_cast<CUnkOwnCounted*>(p_other.m_object);
    }

    CUnkOwnCounted* m_object; // 0x00
};

bool Unk0x0048d040(void* p_to, void* p_source); // file_stream_steps.cpp: writes a picture to a file

class CUnkGrabber {
public:
    CUnkGrabPtr<CUnkGrabbed> Unk0x00485300() const; // view_and_curve_steps.cpp: the whole picture of the texture
};

class CUnkEngineGrabber {
public:
    CUnkPicturePointer Unk0x0056b6a0(); // the engine's: gives no picture
};

class CUnkShooter {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void v38(), v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c();
    virtual void v70(), v74(), v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98(), v9c(), va0(), va4();
    virtual void va8(), vac(), vb0(), vb4(), vb8(), vbc(), vc0(), vc4(), vc8(), vcc();
    virtual DaviString Path(const DaviString& p_name, const DaviString& p_folder); // vtable+0xd0

    bool Unk0x00484600();

    DaviString PathOf(const DaviString& p_name, const DaviString& p_folder)
    {
        DaviString path = Path(p_name, p_folder);
        return path;
    }

    CDaviIniFile* Settings()
    {
        DaviString path = PathOf(m_settings, "root");
        return CDaviIniFileSystem::OpenDefaultRaw(path);
    }

    CUnkPicturePointer Picture()
    {
        switch (m_source) {
        case 0:
            return reinterpret_cast<CUnkGrabber*>(this)->Unk0x00485300();
        case 1:
            return reinterpret_cast<CUnkEngineGrabber*>(this)->Unk0x0056b6a0();
        default:
            return 0;
        }
    }

    bool SavePicture(NiFile& p_file)
    {
        CUnkHullPartPtr picture;
        picture = Picture();
        if (picture.m_object) {
            return Unk0x0048d040(&p_file, picture.m_object);
        }
        return false;
    }

    char m_unk0x04[0x20 - 0x04];
    int m_source; // 0x20: LIKELY the kind of renderer, as 0x00483e30 tests it too; only with 0 there is a picture
    char m_unk0x24[0xd8 - 0x24];
    DaviString m_settings; // 0xd8: the name of the settings file
};

// Numbers the picture with "FileNumber" in the settings file, which goes up by one each time and is saved before the picture.
// Gives whether the picture was written. The number goes up also when there is no picture.
// FUNCTION: KNIGHTRIDER 0x00484600
bool CUnkShooter::Unk0x00484600()
{
    char folder[] = "ScreenShots";
    DaviString name;
    IniEntry* entry =
        reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(Settings())->Unk0x004dc210("ScreenShot"))
            ->FindOrAddInt("FileNumber", 0);
    int number = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt() + 1;
    entry->SetValue(DaviString::Format("%d", number));
    static_cast<CDaviIniDiskFile*>(Settings())->Save();
    name = DaviString::Format("ScreenShot%04d.tga", number);
    name = PathOf(name, folder);
    NiFile file(name.Text(), NiFile::c_write);
    return SavePicture(file);
}
