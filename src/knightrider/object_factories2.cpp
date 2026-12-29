// The object types create their objects. The class names are the game's (from its RTTI), except those
// that start with CUnk; the function and parameter names are ours. Classes are declared only as far as
// needed here: the constructors are not matched yet. The sizes are what the program passes to operator new.

#include "unk_bases.h"
#include "byte_list.h"
#include "object_types.h"
#include "shared_bases.h"
#include "menu_properties.h"

class CGOTarget {
public:
    CGOTarget(void* p_unk, CGOTargetType* p_type);

private:
    char m_unk0x04[0xcc];

public:
    virtual ~CGOTarget();
};

// FUNCTION: KNIGHTRIDER 0x00433370
CGOTarget* CGOTargetType::Unk0x00433370(void* p_unk)
{
    return new CGOTarget(p_unk, this);
}

// As far as the destructor of CGOControllerChopper shows it.
class CGOController {
public:
    virtual ~CGOController();

    char m_unk0x04[0xd0];
};

#include "davi_rc.h"
#include "davi_rc_ptr.h"

// VTABLE: KNIGHTRIDER 0x0060fa14
class CGOControllerChopper : public CGOController {
public:
    CGOControllerChopper(void* p_unk, CGOControllerChopperType* p_type);

private:
    CDaviRCPtr<CDaviRC> m_unk0xd4; // 0xd4
    char m_unk0xd8[0xc];           // 0xd8

public:
    virtual ~CGOControllerChopper();
};

// FUNCTION: KNIGHTRIDER 0x00435ab0
CGOControllerChopper* CGOControllerChopperType::Unk0x00435ab0(void* p_unk)
{
    return new CGOControllerChopper(p_unk, this);
}

class CGOTogglePresenceType;

class CAppGameObjectDedicated {
public:
    virtual ~CAppGameObjectDedicated();
};

// VTABLE: KNIGHTRIDER 0x0060fa90
class CGOTogglePresence : public CAppGameObjectDedicated {
public:
    CGOTogglePresence(void* p_unk, CGOTogglePresenceType* p_type);
    void Unk0x00436420(int p_unk);

private:
    char m_unk0x04[0x138];

public:
    virtual ~CGOTogglePresence();
};

class CGOTogglePresenceType {
public:
    CGOTogglePresence* Unk0x00436230(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00436230
CGOTogglePresence* CGOTogglePresenceType::Unk0x00436230(void* p_unk)
{
    return new CGOTogglePresence(p_unk, this);
}

// method of CUnk0x004b9730; the class is declared as in trivial_methods.cpp.
class CUnk0x004b9730 {
public:
    bool Unk0x004b9730(int p_unk0, int p_unk1);
};

class CGOHull {
public:
    CGOHull(void* p_unk, CGOHullType* p_type);

private:
    char m_unk0x04[0xec];

public:
    virtual ~CGOHull();
};

// FUNCTION: KNIGHTRIDER 0x00436480
CGOHull* CGOHullType::Unk0x00436480(void* p_unk)
{
    return new CGOHull(p_unk, this);
}

class CUnk0x00436cc0 : public CUnk0x004b9730 {  // name guessed
public:
    bool Unk0x00436cc0(int p_unk0, int p_unk1);  // name guessed

    char m_unk0x00[0xc8];
    bool m_unk0xc8;
};

// FUNCTION: KNIGHTRIDER 0x00436cc0
bool CUnk0x00436cc0::Unk0x00436cc0(int p_unk0, int p_unk1)
{
    bool result = Unk0x004b9730(p_unk0, p_unk1);
    return m_unk0xc8 ? result : false;
}

class CBattleVehicleType;

class CGeneralVehicle {
public:
    virtual ~CGeneralVehicle();
};

// VTABLE: KNIGHTRIDER 0x0060fbe4
class CBattleVehicle : public CGeneralVehicle {
public:
    CBattleVehicle(void* p_unk, CBattleVehicleType* p_type);

private:
    char m_unk0x04[0x3c4];

public:
    virtual ~CBattleVehicle();

public:
    void* Unk0x004225f0(void* p_unk);
    void* Unk0x0043a130(void* p_unk);
};

// VTABLE: KNIGHTRIDER 0x0060fba8
class CBattleVehicleType : public CGeneralVehicleType {
public:
    CBattleVehicleType(void* p_unk);
public:
    CBattleVehicle* Unk0x00439f90(void* p_unk);

public:
    virtual ~CBattleVehicleType();
};

// FUNCTION: KNIGHTRIDER 0x00439f90
CBattleVehicle* CBattleVehicleType::Unk0x00439f90(void* p_unk)
{
    return new CBattleVehicle(p_unk, this);
}

class CRecordedVehicleType;

class CRecordedVehicle {
public:
    CRecordedVehicle(void* p_unk, CRecordedVehicleType* p_type);

private:
    char m_unk0x04[0x5d0];

public:
    virtual ~CRecordedVehicle();
};

// VTABLE: KNIGHTRIDER 0x0060fc68
class CRecordedVehicleType : public CKittVehicleType {
public:
    CRecordedVehicleType(void* p_unk);
public:
    CRecordedVehicle* Unk0x0043a190(void* p_unk);

public:
    virtual ~CRecordedVehicleType();
};

// FUNCTION: KNIGHTRIDER 0x0043a190
CRecordedVehicle* CRecordedVehicleType::Unk0x0043a190(void* p_unk)
{
    return new CRecordedVehicle(p_unk, this);
}

class CPlayedBackVehicleType;

class CPlayedBackVehicle {
public:
    CPlayedBackVehicle(void* p_unk, CPlayedBackVehicleType* p_type);

private:
    char m_unk0x04[0x414];

public:
    virtual ~CPlayedBackVehicle();
};

// VTABLE: KNIGHTRIDER 0x0060fd28
class CPlayedBackVehicleType : public CGeneralVehicleType {
public:
    CPlayedBackVehicleType(void* p_unk);
public:
    CPlayedBackVehicle* Unk0x0043a380(void* p_unk);

public:
    virtual ~CPlayedBackVehicleType();
};

// FUNCTION: KNIGHTRIDER 0x0043a380
CPlayedBackVehicle* CPlayedBackVehicleType::Unk0x0043a380(void* p_unk)
{
    return new CPlayedBackVehicle(p_unk, this);
}

class CDaviGameObjectIntroCameraAnimationType;

class CDaviGameObjectIntroCameraAnimation {
public:
    CDaviGameObjectIntroCameraAnimation(void* p_unk, CDaviGameObjectIntroCameraAnimationType* p_type);

private:
    char m_unk0x04[0xd8];

public:
    virtual ~CDaviGameObjectIntroCameraAnimation();
};

class CDaviGameObjectIntroCameraAnimationType {
public:
    CDaviGameObjectIntroCameraAnimation* Unk0x0043a940(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0043a940
CDaviGameObjectIntroCameraAnimation* CDaviGameObjectIntroCameraAnimationType::Unk0x0043a940(void* p_unk)
{
    return new CDaviGameObjectIntroCameraAnimation(p_unk, this);
}

class CDaviMenuControlButtonType;

class CDaviMenuControlButton {
public:
    CDaviMenuControlButton(void* p_unk, CDaviMenuControlButtonType* p_type);

    char m_unk0x04[0x3c8];    // 0x04; the vtable pointer is at 0x00
    CUnkByteList m_list;      // 0x3cc
    char m_unk0x3fc[0x30];    // 0x3fc
    char m_unk0x42c;          // 0x42c
    char m_unk0x42d[0xf];     // 0x42d

public:
    void* Unk0x00492820();

    // The virtual slots are numbered by their offset in the table at 0x00611254. Only the slots a matched
    // function needs are written out; the fillers have no body and the table is never written here.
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
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94();
    virtual void Select(char p_index); // name guessed: slot 38 (0x98)

    bool Unk0x00492b30(int p_unk0, int p_unk1, int p_unk2); // name guessed: vtable slot 25
};

class CDaviMenuControlButtonType {
public:
    CDaviMenuControlButton* Unk0x00492560(void* p_unk);

public:
    void* Unk0x00492550();
};

// FUNCTION: KNIGHTRIDER 0x00492560
CDaviMenuControlButton* CDaviMenuControlButtonType::Unk0x00492560(void* p_unk)
{
    return new CDaviMenuControlButton(p_unk, this);
}

class CDaviMenuControlCarouselType;

class CDaviMenuControlCarousel {
public:
    CDaviMenuControlCarousel(void* p_unk, CDaviMenuControlCarouselType* p_type);

private:
    char m_unk0x00[0x4a0];

public:
    void* Unk0x00492fc0();
};

class CDaviMenuControlCarouselType {
public:
    CDaviMenuControlCarousel* Unk0x00492da0(void* p_unk);

public:
    void* Unk0x00492d90();
};

// FUNCTION: KNIGHTRIDER 0x00492da0
CDaviMenuControlCarousel* CDaviMenuControlCarouselType::Unk0x00492da0(void* p_unk)
{
    return new CDaviMenuControlCarousel(p_unk, this);
}

class CDaviMenuControlCarouselSimpleType;

class CDaviMenuControlCarouselSimple {
public:
    CDaviMenuControlCarouselSimple(void* p_unk, CDaviMenuControlCarouselSimpleType* p_type);

private:
    char m_unk0x00[0x548];

public:
    void* Unk0x00494260();
};

class CDaviMenuControlCarouselSimpleType {
public:
    CDaviMenuControlCarouselSimple* Unk0x00493890(void* p_unk);

public:
    void* Unk0x00493880();
};

// FUNCTION: KNIGHTRIDER 0x00493890
CDaviMenuControlCarouselSimple* CDaviMenuControlCarouselSimpleType::Unk0x00493890(void* p_unk)
{
    return new CDaviMenuControlCarouselSimple(p_unk, this);
}

class CDaviMenuControlCarouselTextType;

class CDaviMenuControlCarouselTextType {
public:
    CDaviMenuControlCarouselText* Unk0x004948b0(void* p_unk);

public:
    void* Unk0x004948a0();
};

// FUNCTION: KNIGHTRIDER 0x004948b0
CDaviMenuControlCarouselText* CDaviMenuControlCarouselTextType::Unk0x004948b0(void* p_unk)
{
    return new CDaviMenuControlCarouselText(p_unk, this);
}

class CDaviMenuControlEditType;

class CDaviMenuControlEdit {
public:
    CDaviMenuControlEdit(void* p_unk, CDaviMenuControlEditType* p_type);

private:
    char m_unk0x04[0x588];

public:
    void* Unk0x00496db0();
    virtual ~CDaviMenuControlEdit();
};

class CDaviMenuControlEditType {
public:
    CDaviMenuControlEdit* Unk0x004962e0(void* p_unk);

public:
    void* Unk0x004962d0();
};

// FUNCTION: KNIGHTRIDER 0x004962e0
CDaviMenuControlEdit* CDaviMenuControlEditType::Unk0x004962e0(void* p_unk)
{
    return new CDaviMenuControlEdit(p_unk, this);
}

class CDaviMenuControlEditGridType;

class CDaviMenuControlEditGrid {
public:
    CDaviMenuControlEditGrid(void* p_unk, CDaviMenuControlEditGridType* p_type);

private:
    char m_unk0x04[0x528];

public:
    void* Unk0x004981c0();
    virtual ~CDaviMenuControlEditGrid();
};

class CDaviMenuControlEditGridType {
public:
    CDaviMenuControlEditGrid* Unk0x004978f0(void* p_unk);

public:
    void* Unk0x004978e0();
};

// FUNCTION: KNIGHTRIDER 0x004978f0
CDaviMenuControlEditGrid* CDaviMenuControlEditGridType::Unk0x004978f0(void* p_unk)
{
    return new CDaviMenuControlEditGrid(p_unk, this);
}

class CDaviMenuControlLabelType;

// VTABLE: KNIGHTRIDER 0x00611c2c
class CDaviMenuControlLabel : public CUnkBase0x00491e40 {
public:
    CDaviMenuControlLabel(void* p_unk, CDaviMenuControlLabelType* p_type);

private:
    char m_unk0x004[0x218];
    CDaviMenuTextGenerator m_unk0x21c;
    char m_unk0x220[0x94];
    CUnkMenuPairTwo m_unk0x2b4;
    char m_unk0x2e0[0xc];
    CUnkMenuPropertyFour m_unk0x2ec;
    CUnkMenuProperty m_unk0x34c;
    char m_unk0x37c[0x14];
    CUnkMenuPropertyFour m_unk0x390;
    CUnkMenuPairTwo m_unk0x3f0;
    char m_unk0x41c[0x30];
    CUnkMenuPairTwo m_unk0x44c;
    char m_unk0x478[0x4];
    CUnkMenuPairTwo m_unk0x47c;
    char m_unk0x4a8[0x18];
    CUnkMenuPropertyFour m_unk0x4c0;
    CUnkMenuPropertyFour m_unk0x520;
    CUnkProperty0x00495380 m_unk0x580;
    char m_unk0x5b0[0x8];
    CUnkMenuPairTwo m_unk0x5b8;
    char m_unk0x5e4[0xc];
    CUnkMenuPairTwo m_unk0x5f0;
    char m_unk0x61c[0xc];
    CUnkProperty0x0049ade0 m_unk0x628;
    char m_unk0x658[0x8];
    CUnkMenuProperty m_unk0x660;
    char m_unk0x690[0x8];
    CUnkMenuPropertyFour m_unk0x698;

public:
    void* Unk0x0049ab90();
    virtual ~CDaviMenuControlLabel();
};

class CDaviMenuControlLabelType {
public:
    CDaviMenuControlLabel* Unk0x0049a470(void* p_unk);

public:
    void* Unk0x0049a460();
};

// FUNCTION: KNIGHTRIDER 0x0049a470
CDaviMenuControlLabel* CDaviMenuControlLabelType::Unk0x0049a470(void* p_unk)
{
    return new CDaviMenuControlLabel(p_unk, this);
}

class CDaviMenuControlPlaceholderType;

class CDaviMenuControlPlaceholder {
public:
    CDaviMenuControlPlaceholder(void* p_unk, CDaviMenuControlPlaceholderType* p_type);

private:
    char m_unk0x00[0x258];

public:
    void* Unk0x0049bc50();
};

class CDaviMenuControlPlaceholderType {
public:
    CDaviMenuControlPlaceholder* Unk0x0049ba70(void* p_unk);

public:
    void* Unk0x0049ba60();
};

// FUNCTION: KNIGHTRIDER 0x0049ba70
CDaviMenuControlPlaceholder* CDaviMenuControlPlaceholderType::Unk0x0049ba70(void* p_unk)
{
    return new CDaviMenuControlPlaceholder(p_unk, this);
}

class CDaviMenuControlProgressItemType;

class CDaviMenuControlProgressItem {
public:
    CDaviMenuControlProgressItem(void* p_unk, CDaviMenuControlProgressItemType* p_type);

private:
    char m_unk0x00[0x2ec];

public:
    void* Unk0x0049c850();
};

class CDaviMenuControlProgressItemType {
public:
    CDaviMenuControlProgressItem* Unk0x0049c630(void* p_unk);

public:
    void* Unk0x0049c620();
};

// FUNCTION: KNIGHTRIDER 0x0049c630
CDaviMenuControlProgressItem* CDaviMenuControlProgressItemType::Unk0x0049c630(void* p_unk)
{
    return new CDaviMenuControlProgressItem(p_unk, this);
}

class CDaviMenuControlSliderType;

class CDaviMenuControlSlider {
public:
    CDaviMenuControlSlider(void* p_unk, CDaviMenuControlSliderType* p_type);

private:
    char m_unk0x00[0x4e8];

public:
    void* Unk0x0049d320();
};

// FUNCTION: KNIGHTRIDER 0x0049cab0
CDaviMenuControlSlider* CDaviMenuControlSliderType::Unk0x0049cab0(void* p_unk)
{
    return new CDaviMenuControlSlider(p_unk, this);
}

class CDaviMenuControlStateType;

class CDaviMenuControlState {
public:
    CDaviMenuControlState(void* p_unk, CDaviMenuControlStateType* p_type);

private:
    char m_unk0x00[0x248];
    int m_unk0x248[17]; // name guessed

public:
    void* Unk0x0049da70();
    DaviString Unk0x0049dbe0(int p_index); // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0049d8b0
CDaviMenuControlState* CDaviMenuControlStateType::Unk0x0049d8b0(void* p_unk)
{
    return new CDaviMenuControlState(p_unk, this);
}

class CParticleSystemType;

class CParticleSystem {
public:
    CParticleSystem(void* p_unk, CParticleSystemType* p_type);

private:
    char m_unk0x04[0x3e8];

public:
    virtual ~CParticleSystem();
};

class CParticleSystemType {
public:
    CParticleSystem* Unk0x004e3660(void* p_unk);

public:
    virtual ~CParticleSystemType();
};

// FUNCTION: KNIGHTRIDER 0x004e3660
CParticleSystem* CParticleSystemType::Unk0x004e3660(void* p_unk)
{
    return new CParticleSystem(p_unk, this);
}

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065a898;

// FUNCTION: KNIGHTRIDER 0x00492820
void* CDaviMenuControlButton::Unk0x00492820()
{
    return &g_unk0x0065a898;
}

// vtable slot 25: clears a flag, selects nothing, returns false.
// FUNCTION: KNIGHTRIDER 0x00492b30
bool CDaviMenuControlButton::Unk0x00492b30(int p_unk0, int p_unk1, int p_unk2) // name guessed
{
    m_unk0x42d[0] = 0;
    Select(0);
    return false;
}


// The button notes that something was pressed while nothing was selected yet, then selects.
// FUNCTION: KNIGHTRIDER 0x00492c90
void CDaviMenuControlButton::Select(char p_index) // name guessed
{
    if (p_index != 0 && m_list.m_current == 0) {
        m_unk0x42c = 1;
    }
    m_list.Select(p_index);
}

// CDaviMenuControlInteractive, as far as the functions matched so far show it. The name is the game's
// (the RTTI of the vtable at 0x00611318); the members and the slot names are ours.
class CDaviMenuControlInteractive {
public:
    // The virtual slots are numbered by their offset in the table at 0x00611318. Only the slots a matched
    // function needs are written out; the fillers have no body and the table is never written here.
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
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94(int p_unk); // name guessed: slot 37, called with 0 when the index is 0

    char m_unk0x04[0xe4];    // 0x04; the vtable pointer is at 0x00
    CUnkByteList m_unk0xe8;  // 0xe8
    char m_unk0x118[0x30];   // 0x118
    CUnkByteList m_unk0x148; // 0x148

    void Unk0x0049a340(char p_index); // name guessed: vtable slot 34 (0x88)
    void Unk0x0049a3c0(char p_index); // name guessed: vtable slot 35 (0x8c)
};

// When the index is 0 the control resets its first slot, then selects in the list at 0xe8.
// FUNCTION: KNIGHTRIDER 0x0049a340
void CDaviMenuControlInteractive::Unk0x0049a340(char p_index) // name guessed
{
    if (p_index == 0) {
        V94(0);
    }
    m_unk0xe8.Select(p_index);
}

// When the index is 0 the control resets its first slot, then selects in the list at 0x148.
// FUNCTION: KNIGHTRIDER 0x0049a3c0
void CDaviMenuControlInteractive::Unk0x0049a3c0(char p_index) // name guessed
{
    if (p_index == 0) {
        V94(0);
    }
    m_unk0x148.Select(p_index);
}

extern CUnk0x0051e0a0 g_unk0x0065a930;

// FUNCTION: KNIGHTRIDER 0x00492550
void* CDaviMenuControlButtonType::Unk0x00492550()
{
    return &g_unk0x0065a930;
}

extern CUnk0x0051e0a0 g_unk0x0065aa00;

// FUNCTION: KNIGHTRIDER 0x00492fc0
void* CDaviMenuControlCarousel::Unk0x00492fc0()
{
    return &g_unk0x0065aa00;
}

extern CUnk0x0051e0a0 g_unk0x0065aa20;

// FUNCTION: KNIGHTRIDER 0x00494260
void* CDaviMenuControlCarouselSimple::Unk0x00494260()
{
    return &g_unk0x0065aa20;
}

extern CUnk0x0051e0a0 g_unk0x0065a998;

// FUNCTION: KNIGHTRIDER 0x00493880
void* CDaviMenuControlCarouselSimpleType::Unk0x00493880()
{
    return &g_unk0x0065a998;
}

extern CUnk0x0051e0a0 g_unk0x0065aa80;

// FUNCTION: KNIGHTRIDER 0x00495100
void* CDaviMenuControlCarouselText::Unk0x00495100()
{
    return &g_unk0x0065aa80;
}

extern CUnk0x0051e0a0 g_unk0x0065a8d8;

// FUNCTION: KNIGHTRIDER 0x004948a0
void* CDaviMenuControlCarouselTextType::Unk0x004948a0()
{
    return &g_unk0x0065a8d8;
}

extern CUnk0x0051e0a0 g_unk0x0065a8a8;

// FUNCTION: KNIGHTRIDER 0x00492d90
void* CDaviMenuControlCarouselType::Unk0x00492d90()
{
    return &g_unk0x0065a8a8;
}

extern CUnk0x0051e0a0 g_unk0x0065a980;

// FUNCTION: KNIGHTRIDER 0x00496db0
void* CDaviMenuControlEdit::Unk0x00496db0()
{
    return &g_unk0x0065a980;
}

extern CUnk0x0051e0a0 g_unk0x0065a938;

// FUNCTION: KNIGHTRIDER 0x004981c0
void* CDaviMenuControlEditGrid::Unk0x004981c0()
{
    return &g_unk0x0065a938;
}

extern CUnk0x0051e0a0 g_unk0x0065a9e8;

// FUNCTION: KNIGHTRIDER 0x004978e0
void* CDaviMenuControlEditGridType::Unk0x004978e0()
{
    return &g_unk0x0065a9e8;
}

extern CUnk0x0051e0a0 g_unk0x0065aa50;

// FUNCTION: KNIGHTRIDER 0x004962d0
void* CDaviMenuControlEditType::Unk0x004962d0()
{
    return &g_unk0x0065aa50;
}

extern CUnk0x0051e0a0 g_unk0x0065a9e0;

// FUNCTION: KNIGHTRIDER 0x0049ab90
void* CDaviMenuControlLabel::Unk0x0049ab90()
{
    return &g_unk0x0065a9e0;
}

extern CUnk0x0051e0a0 g_unk0x0065aa88;

// FUNCTION: KNIGHTRIDER 0x0049a460
void* CDaviMenuControlLabelType::Unk0x0049a460()
{
    return &g_unk0x0065aa88;
}

extern CUnk0x0051e0a0 g_unk0x0065aa70;

// FUNCTION: KNIGHTRIDER 0x0049bc50
void* CDaviMenuControlPlaceholder::Unk0x0049bc50()
{
    return &g_unk0x0065aa70;
}

extern CUnk0x0051e0a0 g_unk0x0065a8f8;

// FUNCTION: KNIGHTRIDER 0x0049ba60
void* CDaviMenuControlPlaceholderType::Unk0x0049ba60()
{
    return &g_unk0x0065a8f8;
}

extern CUnk0x0051e0a0 g_unk0x0065a950;

// FUNCTION: KNIGHTRIDER 0x0049c850
void* CDaviMenuControlProgressItem::Unk0x0049c850()
{
    return &g_unk0x0065a950;
}

extern CUnk0x0051e0a0 g_unk0x0065a9a8;

// FUNCTION: KNIGHTRIDER 0x0049c620
void* CDaviMenuControlProgressItemType::Unk0x0049c620()
{
    return &g_unk0x0065a9a8;
}

extern CUnk0x0051e0a0 g_unk0x0065aa78;

// FUNCTION: KNIGHTRIDER 0x0049d320
void* CDaviMenuControlSlider::Unk0x0049d320()
{
    return &g_unk0x0065aa78;
}

extern CUnk0x0051e0a0 g_unk0x0065aa30;

// FUNCTION: KNIGHTRIDER 0x0049caa0
void* CDaviMenuControlSliderType::Unk0x0049caa0()
{
    return &g_unk0x0065aa30;
}

extern CUnk0x0051e0a0 g_unk0x0065a9a0;

// FUNCTION: KNIGHTRIDER 0x0049da70
void* CDaviMenuControlState::Unk0x0049da70()
{
    return &g_unk0x0065a9a0;
}

// FUNCTION: KNIGHTRIDER 0x0049dbe0
DaviString CDaviMenuControlState::Unk0x0049dbe0(int p_index)
{
    return DaviString::Format("%d", m_unk0x248[p_index]);
}

extern CUnk0x0051e0a0 g_unk0x0065a988;

// FUNCTION: KNIGHTRIDER 0x0049d8a0
void* CDaviMenuControlStateType::Unk0x0049d8a0()
{
    return &g_unk0x0065a988;
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00433560
CGOTarget::~CGOTarget()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00433540
// CGOTarget::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x00435e10
CGOControllerChopper::~CGOControllerChopper()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00435df0
// CGOControllerChopper::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004363a0
CGOTogglePresence::~CGOTogglePresence()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00436380
// CGOTogglePresence::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x00436bc0
CGOHull::~CGOHull()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00436ba0
// CGOHull::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x00439f80
CBattleVehicleType::~CBattleVehicleType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00439f60
// CBattleVehicleType::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0043a070
CBattleVehicle::~CBattleVehicle()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043a050
// CBattleVehicle::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0043a180
CRecordedVehicleType::~CRecordedVehicleType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043a160
// CRecordedVehicleType::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x0043a290
CRecordedVehicle::~CRecordedVehicle()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043a270
// CRecordedVehicle::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0043a370
CPlayedBackVehicleType::~CPlayedBackVehicleType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043a350
// CPlayedBackVehicleType::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x0043a5b0
CPlayedBackVehicle::~CPlayedBackVehicle()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043a590
// CPlayedBackVehicle::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x0043ae20
CDaviGameObjectIntroCameraAnimation::~CDaviGameObjectIntroCameraAnimation()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043ae00
// CDaviGameObjectIntroCameraAnimation::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x00495110
// CDaviMenuControlCarouselText::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x00496de0
CDaviMenuControlEdit::~CDaviMenuControlEdit()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00496dc0
// CDaviMenuControlEdit::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x004981f0
CDaviMenuControlEditGrid::~CDaviMenuControlEditGrid()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004981d0
// CDaviMenuControlEditGrid::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0049abc0
CDaviMenuControlLabel::~CDaviMenuControlLabel()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0049aba0
// CDaviMenuControlLabel::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x004e34d0
CParticleSystemType::~CParticleSystemType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004e34b0
// CParticleSystemType::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x004e5880
CParticleSystem::~CParticleSystem()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004e5860
// CParticleSystem::`scalar deleting destructor'

#pragma auto_inline(on)

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00439f40
CBattleVehicleType::CBattleVehicleType(void* p_unk) : CGeneralVehicleType(p_unk)
{
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0043a140
CRecordedVehicleType::CRecordedVehicleType(void* p_unk) : CKittVehicleType(p_unk)
{
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0043a330
CPlayedBackVehicleType::CPlayedBackVehicleType(void* p_unk) : CGeneralVehicleType(p_unk)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0043a130
void* CBattleVehicle::Unk0x0043a130(void* p_unk)
{
    return Unk0x004225f0(p_unk);
}
