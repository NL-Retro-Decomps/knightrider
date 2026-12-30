// Makes a destination trigger and reads its speed limit. The class names are the game's (from its RTTI); names with
// Unk in them, the members and the functions are ours.

#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

// GLOBAL: KNIGHTRIDER 0x00635860
// ??_R0?AVCDaviGameObjectDestinationTrigger@@@8

// What the first argument points to: see object_factory_methods.cpp.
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

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CDaviGameObjectPlayerTrigger : public CDaviGameObject {};

class CDaviGameObjectDestinationTrigger : public CDaviGameObjectPlayerTrigger {
public:
    char m_unk0x04[0x128 - 4];
    float m_speedLimit; // 0x128
    DaviString m_name;  // 0x12c
};

class CDaviGameObjectPlayerTriggerType {
public:
    CDaviGameObjectPlayerTrigger* Unk0x0052e900(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a,
                                                int p_b); // object_factory_methods.cpp
};

class CDaviGameObjectDestinationTriggerType : public CDaviGameObjectPlayerTriggerType {
public:
    CDaviGameObjectDestinationTrigger* Unk0x0052ebd0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file,
                                                     int p_a, int p_b);
};

// FUNCTION: KNIGHTRIDER 0x0052ebd0
CDaviGameObjectDestinationTrigger* CDaviGameObjectDestinationTriggerType::Unk0x0052ebd0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    CDaviGameObjectDestinationTrigger* trigger =
        dynamic_cast<CDaviGameObjectDestinationTrigger*>(
            static_cast<CDaviGameObject*>(Unk0x0052e900(p_state, p_file, p_a, p_b)));
    if (trigger) {
        trigger->m_speedLimit = reinterpret_cast<CDaviSettingList*>(p_file)
                                    ->Unk0x004dc210("Trigger")
                                    ->Unk0x004dca10("SpeedLimit", "99999")
                                    ->Unk0x004dd850()
                                    .ToFloat();
        trigger->m_name = Unk0x0048dda0(p_state.Get());
    }
    return trigger;
}
