// What makes the focus follower and the rotator of a menu. The class names are the game's (from its RTTI); the other
// names are ours. The file sorts late on purpose: the linker keeps the first copy of the shared functions, and those
// of the other files are the ones that match.

#include "davi_array.h"

struct IniUse;

// The rows of a kind are made empty by one function of their own (ini_statistics.cpp).
template <>
class DaviArray<IniUse*> {
public:
    DaviArray();
    ~DaviArray();

    void* m_items;
    int m_count;
    int m_capacity;
};

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

// What a counted pointer to a state counts; its release does not mark the count.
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
    char m_unk0x08[0x10];
    class CUnkNode* m_unk0x18; // 0x18
};

struct CUnkNodeOwner;

void* Unk0x004bac50(CUnkNode* p_node);
void* Unk0x004a0f80(CUnkNode* p_node);

static inline CUnkNodeOwner* FindOwner(CUnkNode* p_node)
{
    if (p_node) {
        void* owner = Unk0x004bac50(p_node);
        if (!owner) {
            owner = Unk0x004a0f80(p_node);
        }
        return static_cast<CUnkNodeOwner*>(owner);
    }
    return 0;
}

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type); // game_object_constructor.cpp
    virtual ~CDaviGameObject();

    char m_unk0x04[4];
    bool m_unk0x08; // 0x08
    char m_unk0x09[0x3c - 0x09];
    int m_unk0x3c; // 0x3c
    char m_unk0x40[0xc4 - 0x40];
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

class CUnk0x004b7660 {
public:
    void Unk0x004b7660(CUnkNodeOwner* p_owner); // list_member_owner.cpp
};

class CDaviMenuAnimationManager : public CDaviRC {
public:
    CDaviMenuAnimationManager(); // animation_manager.cpp

    char m_unk0x08[0x34 - 0x08];
};

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(class CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

class CDaviMenuNode : public CDaviGameObject {
public:
    CDaviMenuNode(void* p_name, void* p_type) : CDaviGameObject(p_name, p_type)
    {
        reinterpret_cast<CUnk0x004c5b50*>(&m_unk0xc4)->Unk0x004c5b50(
            reinterpret_cast<CUnkMarked*>(new CDaviMenuAnimationManager));
    }
    virtual ~CDaviMenuNode() {}

    // LIKELY the game has this in its header; the name is ours.
    void ReadProperties(CDaviIniFile* p_file);

    CDaviRCPtr<CDaviMenuAnimationManager> m_unk0xc4; // 0xc4
};

// The calls through the table of a node, up to the reading of its settings.
class CUnkNodeSlots {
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
    virtual void Read(CDaviSettingCategory* p_category); // 0x40
};

class CUnkAnimationReader {
public:
    void Unk0x004a1230(CDaviIniFile* p_file); // object_factory_methods.cpp
};

class CDGOOverlayElementAnimableText {
public:
    IniSection* Unk0x004a12d0(CDaviIniFile*& p_file, DaviString p_section, bool& p_made); // object_factory_methods.cpp
};

__forceinline void CDaviMenuNode::ReadProperties(CDaviIniFile* p_file)
{
    bool made = false;
    IniSection* section =
        reinterpret_cast<CDGOOverlayElementAnimableText*>(this)->Unk0x004a12d0(p_file, "Properties", made);
    reinterpret_cast<CUnkNodeSlots*>(this)->Read(reinterpret_cast<CDaviSettingCategory*>(section));
    if (made) {
        delete p_file;
    }
}

// VTABLE: KNIGHTRIDER 0x006122d8
class CDaviMenuFocusFollower : public CDaviMenuNode {
public:
    CDaviMenuFocusFollower(void* p_name, void* p_type)
        : CDaviMenuNode(p_name, p_type), m_unk0xc8(0), m_unk0xd8(""), m_unk0xdc(""), m_unk0xe0(false)
    {
        m_unk0x08 = false;
    }
    virtual ~CDaviMenuFocusFollower() {}

    int m_unk0xc8;                // 0xc8
    DaviArray<IniUse*> m_unk0xcc; // 0xcc
    DaviString m_unk0xd8;         // 0xd8
    DaviString m_unk0xdc;         // 0xdc
    bool m_unk0xe0;               // 0xe0
};

struct CUnkPartMatrix {
    float m_unk0x00[9];
};

// VTABLE: KNIGHTRIDER 0x00612408
class CDaviMenuRotator : public CDaviMenuNode {
public:
    CDaviMenuRotator(void* p_name, void* p_type)
        : CDaviMenuNode(p_name, p_type), m_unk0xec(0.0f), m_unk0xf0(0.0f), m_unk0xf4(0.0f), m_unk0xf8(0.0f)
    {
        m_unk0x08 = false;
    }
    virtual ~CDaviMenuRotator() {}

    CUnkPartMatrix m_unk0xc8; // 0xc8
    float m_unk0xec;          // 0xec
    float m_unk0xf0;          // 0xf0
    float m_unk0xf4;          // 0xf4
    float m_unk0xf8;          // 0xf8
};

// The maker of the text's picture (menu_text_generator_constructor.cpp).
class CDaviMenuTextGenerator {
public:
    CDaviMenuTextGenerator(void* p_name);
    ~CDaviMenuTextGenerator();

    char m_unk0x00[0x98];
};

class CUnkTextNode {
public:
    void Unk0x004a3f20(CDaviGameState* p_node); // object_factory_methods.cpp
};

class CUnkCallee0x004a4630 {
public:
    void Unk0x004a4630(); // small_methods.cpp
};

class CDaviMenuText : public CDaviMenuNode {
public:
    CDaviMenuText(void* p_name, void* p_type) : CDaviMenuNode(p_name, p_type), m_generator(p_name)
    {
        m_unk0x08 = false;
    }
    virtual ~CDaviMenuText() {}

    CDaviMenuTextGenerator m_generator; // 0xc8
};

class CDaviMenuTextType {
public:
    CDaviMenuText* Unk0x004a3330(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);

    char m_unk0x00[0x0c];
    int m_number; // 0x0c
};

class CDaviMenuFocusFollowerType {
public:
    CDaviMenuFocusFollower* Unk0x0049de50(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);

    char m_unk0x00[0x0c];
    int m_number; // 0x0c
};

class CDaviMenuRotatorType {
public:
    CDaviMenuRotator* Unk0x004a2140(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);

    char m_unk0x00[0x0c];
    int m_number; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0049de50
CDaviMenuFocusFollower* CDaviMenuFocusFollowerType::Unk0x0049de50(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int, int)
{
    DaviString name = DaviString::Format("FocusFollower%d", m_number);
    name = reinterpret_cast<CDaviSettingList*>(p_file)
               ->Unk0x004dc210("General")
               ->Unk0x004dca10("Name", name.Text())
               ->Unk0x004dd850();
    CDaviMenuFocusFollower* follower = new CDaviMenuFocusFollower(&name, this);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(follower)->Unk0x004b7820(p_state.Get(), follower->m_unk0x3c);
    reinterpret_cast<CUnkAnimationReader*>(follower)->Unk0x004a1230(p_file);
    return follower;
}

// FUNCTION: KNIGHTRIDER 0x004a2140
CDaviMenuRotator* CDaviMenuRotatorType::Unk0x004a2140(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int, int)
{
    DaviString name = DaviString::Format("Rotator%d", m_number);
    name = reinterpret_cast<CDaviSettingList*>(p_file)
               ->Unk0x004dc210("General")
               ->Unk0x004dca10("Name", name.Text())
               ->Unk0x004dd850();
    CDaviMenuRotator* rotator = new CDaviMenuRotator(&name, this);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(rotator)->Unk0x004b7820(p_state.Get(), rotator->m_unk0x3c);
    rotator->ReadProperties(p_file);
    reinterpret_cast<CUnk0x004b7660*>(rotator)->Unk0x004b7660(FindOwner(p_state->m_unk0x18));
    return rotator;
}

// FUNCTION: KNIGHTRIDER 0x004a3330
CDaviMenuText* CDaviMenuTextType::Unk0x004a3330(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int, int)
{
    DaviString name = DaviString::Format("Text%d", m_number);
    name = reinterpret_cast<CDaviSettingList*>(p_file)
               ->Unk0x004dc210("General")
               ->Unk0x004dca10("Name", name.Text())
               ->Unk0x004dd850();
    CDaviMenuText* text = new CDaviMenuText(&name, this);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(text)->Unk0x004b7820(p_state.Get(), text->m_unk0x3c);
    reinterpret_cast<CUnkTextNode*>(&text->m_generator)->Unk0x004a3f20(p_state.Get());
    text->ReadProperties(p_file);
    reinterpret_cast<CUnkCallee0x004a4630*>(&text->m_generator)->Unk0x004a4630();
    return text;
}
