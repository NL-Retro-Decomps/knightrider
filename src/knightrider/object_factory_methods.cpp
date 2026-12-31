// The methods of four object types that make an object and read its settings. The class names are the game's
// (from its RTTI); names with Unk in them, the members and the functions are ours.

#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

// GLOBAL: KNIGHTRIDER 0x00634cd8
// ??_R0?AVCDaviGameObjectPlayerTrigger@@@8

// GLOBAL: KNIGHTRIDER 0x00643450
// ??_R0?AVCDGOTriggerVehicleRespawn@@@8

// GLOBAL: KNIGHTRIDER 0x00634b50
// ??_R0?AVCGOSafepointTrigger@@@8

// GLOBAL: KNIGHTRIDER 0x00634320
// ??_R0?AVCDGOOverlayElementAnimableText@@@8

struct CUnkPlace {
    float x;
    float y;
    float z;
};

struct CUnkTurn {
    float m_unk0x00[9];
};

// What the first argument points to: it goes when the last pointer goes. The name is the one the linker's copy
// of the counted pointer goes under; it is a node of the scene.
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
    char m_unk0x08[0x60 - 0x08];
    CUnkTurn m_unk0x60;  // 0x60
    CUnkPlace m_unk0x84; // 0x84
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CDaviGameObjectPlayerTrigger : public CDaviGameObject {
public:
    char m_unk0x04[0x10c - 0x04];
    float m_unk0x10c; // 0x10c: the delay
};

class CDGOTriggerVehicle : public CDaviGameObject {};

class CDGOTriggerVehicleRespawn : public CDGOTriggerVehicle {
public:
    char m_unk0x04[0xe8 - 0x04];
    int m_unk0xe8;  // 0xe8
    int m_unk0xec;  // 0xec: the chunk of the road
    bool m_unk0xf0; // 0xf0: whether it sends forward
};

class CGOSafepointTrigger : public CDGOTriggerVehicle {
public:
    char m_unk0x04[0xe8 - 0x04];
    bool m_unk0xe8;      // 0xe8
    CUnkPlace m_unk0xec; // 0xec
    CUnkTurn m_unk0xf8;  // 0xf8
};

struct CUnkTextNode {
    void Unk0x004a3f20(CDaviGameState* p_node);

    char m_unk0x00[4];
};

class CDGOOverlayElementAnimable : public CDaviGameObject {};

class CDGOOverlayElementAnimableText : public CDGOOverlayElementAnimable {
public:
    void Unk0x004a1650(CDaviIniFile* p_file);
    IniSection* Unk0x004a12d0(CDaviIniFile*& p_file, DaviString p_section, bool& p_made);

    char m_unk0x04[0xe8 - 0x04];
    CUnkTextNode m_unk0xe8; // 0xe8
};

class CDaviSettingInfo;

struct CUnkLineList {
    int m_unk0x00;
    CDaviSettingInfo** m_lines; // 0x04
    int m_count;                // 0x08
};

class CUnk0x005527f0 {
public:
    void Unk0x005527f0();
};

class CDaviGameObjectTriggerType {
public:
    CDaviGameObject* Unk0x0052b5c0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

class CDaviGameObjectPlayerTriggerType : public CDaviGameObjectTriggerType {
public:
    CDaviGameObjectPlayerTrigger* Unk0x0052e900(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a,
                                                int p_b);
};

class CDGOTriggerVehicleType {
public:
    CDGOTriggerVehicle* Unk0x0052e210(const CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second,
                                      int p_last);
};

class CDGOTriggerVehicleRespawnType : public CDGOTriggerVehicleType {
public:
    CDGOTriggerVehicleRespawn* Unk0x00527d90(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a,
                                             int p_b);
};

class CGOSafepointTriggerType : public CDGOTriggerVehicleType {
public:
    CGOSafepointTrigger* Unk0x00426540(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

class CDGOOverlayElementAnimableType {
public:
    char m_unk0x00[0x0c];
    int m_unk0x0c; // 0x0c: the number of its text

    CDGOOverlayElementAnimable* Unk0x00552990(const CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second,
                                              int p_last);
};

class CDGOOverlayElementAnimableTextType : public CDGOOverlayElementAnimableType {
public:
    CDGOOverlayElementAnimableText* Unk0x005526b0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a,
                                                  int p_b);
};

// FUNCTION: KNIGHTRIDER 0x0052e900
CDaviGameObjectPlayerTrigger* CDaviGameObjectPlayerTriggerType::Unk0x0052e900(CDaviRCPtr<CDaviGameState> p_state,
                                                                              CDaviIniFile* p_file, int p_a, int p_b)
{
    CDaviGameObjectPlayerTrigger* trigger =
        dynamic_cast<CDaviGameObjectPlayerTrigger*>(Unk0x0052b5c0(p_state, p_file, p_a, p_b));
    if (trigger) {
        trigger->m_unk0x10c = reinterpret_cast<CDaviSettingList*>(p_file)
                                  ->Unk0x004dc210("Trigger")
                                  ->Unk0x004dca10("DelayTime", "0")
                                  ->Unk0x004dd850()
                                  .ToFloat();
    }
    return trigger;
}

// FUNCTION: KNIGHTRIDER 0x00527d90
CDGOTriggerVehicleRespawn* CDGOTriggerVehicleRespawnType::Unk0x00527d90(CDaviRCPtr<CDaviGameState> p_state,
                                                                       CDaviIniFile* p_file, int p_a, int p_b)
{
    CDGOTriggerVehicleRespawn* trigger = dynamic_cast<CDGOTriggerVehicleRespawn*>(
        static_cast<CDaviGameObject*>(Unk0x0052e210(p_state, reinterpret_cast<int>(p_file), p_a, p_b)));
    if (trigger) {
        IniSection* section = p_file->FindSection("Settings");
        if (section) {
            trigger->m_unk0xec = section->GetIntOrAdd("ChunkNr", trigger->m_unk0xec);
            DaviString direction = reinterpret_cast<CDaviSettingCategory*>(section)
                                       ->Unk0x004dca10("Direction", "Forward")
                                       ->Unk0x004dd850();
            trigger->m_unk0xf0 = !_strcmpi(direction.Text(), "Forward");
        }
        else {
            trigger->m_unk0xe8 = -1;
        }
    }
    return trigger;
}

// FUNCTION: KNIGHTRIDER 0x00426540
CGOSafepointTrigger* CGOSafepointTriggerType::Unk0x00426540(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file,
                                                           int p_a, int p_b)
{
    CGOSafepointTrigger* trigger = dynamic_cast<CGOSafepointTrigger*>(
        static_cast<CDaviGameObject*>(Unk0x0052e210(p_state, reinterpret_cast<int>(p_file), p_a, p_b)));
    if (trigger) {
        trigger->m_unk0xec = p_state->m_unk0x84;
        trigger->m_unk0xf8 = p_state->m_unk0x60;
        IniSection* section = p_file->FindSection("Settings");
        if (section) {
            trigger->m_unk0xe8 = section->GetBoolOrAdd("Disable", trigger->m_unk0xe8);
        }
        else {
            trigger->m_unk0xe8 = false;
        }
    }
    return trigger;
}

// FUNCTION: KNIGHTRIDER 0x005526b0
CDGOOverlayElementAnimableText* CDGOOverlayElementAnimableTextType::Unk0x005526b0(CDaviRCPtr<CDaviGameState> p_state,
                                                                                 CDaviIniFile* p_file, int p_a, int p_b)
{
    DaviString name = DaviString::Format("Text%d", m_unk0x0c);
    CDGOOverlayElementAnimableText* element = dynamic_cast<CDGOOverlayElementAnimableText*>(
        static_cast<CDaviGameObject*>(Unk0x00552990(p_state, reinterpret_cast<int>(p_file), p_a, p_b)));
    element->m_unk0xe8.Unk0x004a3f20(p_state.Get());
    element->Unk0x004a1650(p_file);
    reinterpret_cast<CUnk0x005527f0*>(element)->Unk0x005527f0();
    return element;
}

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0052b5c0
CDaviGameObject* CDaviGameObjectTriggerType::Unk0x0052b5c0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file,
                                                          int p_a, int p_b)
{
    return 0;
}

// STUB: KNIGHTRIDER 0x004a3f20
void CUnkTextNode::Unk0x004a3f20(CDaviGameState* p_node)
{
}

// STUB: KNIGHTRIDER 0x004a12d0
IniSection* CDGOOverlayElementAnimableText::Unk0x004a12d0(CDaviIniFile*& p_file, DaviString p_section, bool& p_made)
{
    return 0;
}

// Only for one virtual call of an element.
class CUnkViewAt0x40 {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void Unk0x40(IniSection* p_section);
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp

    int m_unk0x00;
};

class CUnkSequencePlayer {
public:
    void Unk0x00490c30(); // queued_sequences.cpp
};

class CLeaf0x00423470 {
public:
    int Unk0x00423470(); // leaf_getters_50.cpp
};

class CUnkEngineObject {
public:
    virtual ~CUnkEngineObject();

    int m_refs; // 0x04
};

class CUnkEnginePointer {
public:
    CUnkEnginePointer(CUnkEngineObject* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    ~CUnkEnginePointer();

    CUnkEngineObject* m_object; // 0x00
};

class CUnkPictureHolder {
public:
    void Unk0x00493920(CUnkEnginePointer p_picture); // cast_getters.cpp
};

class CUnkAnimationReader {
public:
    void Unk0x004a1100(CDaviSettingInfo* p_line); // animation_line_reader.cpp
    void Unk0x004a1230(CDaviIniFile* p_file);

    char m_unk0x00[0xc4];
    CUnk0x004a6b10 m_animations; // 0xc4
};

// Reads the animations. When the file was made for it, it goes again.
// FUNCTION: KNIGHTRIDER 0x004a1230
void CUnkAnimationReader::Unk0x004a1230(CDaviIniFile* p_file)
{
    reinterpret_cast<CUnkSequencePlayer*>(m_animations.m_unk0x00)->Unk0x00490c30();
    reinterpret_cast<CUnkPictureHolder*>(m_animations.Unk0x004a6b10())
        ->Unk0x00493920(
            reinterpret_cast<CUnkEngineObject*>(reinterpret_cast<CLeaf0x00423470*>(this)->Unk0x00423470()));
    bool made = false;
    CUnkLineList* lines = reinterpret_cast<CUnkLineList*>(
        reinterpret_cast<CDGOOverlayElementAnimableText*>(this)->Unk0x004a12d0(p_file, "Animations", made));
    for (int i = 0; i < lines->m_count; i++) {
        Unk0x004a1100(lines->m_lines[i]);
    }
    if (made) {
        delete p_file;
    }
}

// Reads the properties. When the file was made for it, it goes again.
// FUNCTION: KNIGHTRIDER 0x004a1650
void CDGOOverlayElementAnimableText::Unk0x004a1650(CDaviIniFile* p_file)
{
    bool made = false;
    IniSection* section = Unk0x004a12d0(p_file, "Properties", made);
    reinterpret_cast<CUnkViewAt0x40*>(this)->Unk0x40(section);
    if (made) {
        delete p_file;
    }
}
#pragma auto_inline(on)
