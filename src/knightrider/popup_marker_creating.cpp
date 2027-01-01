// Makes a marker that shows a text when the player comes near it, from the settings the object type names. The
// class names are the game's (from its RTTI); the other names are ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node

class CUnk0x00423d70 {
public:
    void Unk0x00423d70(int p_unk); // trivial_methods.cpp
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

class CGOPopUpMarkerType;

class CGOPopUpMarker {
public:
    CGOPopUpMarker(const DaviString& p_name, CGOPopUpMarkerType* p_type);

    bool Unk0x004251f0(CDaviIniFile* p_file, void* p_level, CUnk0x004844c0* p_application); // popup_marker_settings.cpp

    char m_unk0x00[0x3c];
    int m_unk0x3c;
    char m_unk0x40[0x100 - 0x40];
};

class CGOPopUpMarkerType {
public:
    CGOPopUpMarker* Unk0x00424e30(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, void* p_level,
        CUnk0x004844c0* p_application);

    char m_unk0x00[0x0c];
    int m_number; // 0x0c
};

// Does not match yet: the type is pushed before the name of the marker is built.
// FUNCTION: KNIGHTRIDER 0x00424e30
CGOPopUpMarker* CGOPopUpMarkerType::Unk0x00424e30(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file,
    void* p_level, CUnk0x004844c0* p_application)
{
    DaviString iniName;
    DaviString section;
    section = "PopUpMarker";
    iniName = reinterpret_cast<CDaviSettingList*>(p_file)
                  ->Unk0x004dc210(section.Text())
                  ->Unk0x004dca10("IniFile", "")
                  ->Unk0x004dd850();
    DaviString path = p_application->Unk0x004844c0(iniName, "Ini");
    CDaviIniFile* file = CDaviIniFileSystem::Default()->Open(path);
    CGOPopUpMarker* marker = new CGOPopUpMarker(DaviString("PopUpMarker"), this);
    iniName = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()), m_number);
    int chunk = reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("Viz"))
                    ->GetString("ChunkNumber", "-1")
                    .ToInt();
    reinterpret_cast<CUnk0x00423d70*>(marker)->Unk0x00423d70(chunk);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(marker)->Unk0x004b7820(p_state.Get(), marker->m_unk0x3c);
    marker->Unk0x004251f0(file, p_level, p_application);
    return marker;
}
