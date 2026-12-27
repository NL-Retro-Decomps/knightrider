// The object types create their objects. The class names are the game's (from its RTTI), except those
// that start with CUnk; the function and parameter names are ours. Classes are declared only as far as
// needed here: the constructors are not matched yet. The sizes are what the program passes to operator new.

#include "object_types.h"

class CGOTarget {
public:
    CGOTarget(void* p_unk, CGOTargetType* p_type);

private:
    char m_unk0x00[0xd0];
};

// FUNCTION: KNIGHTRIDER 0x00433370
CGOTarget* CGOTargetType::Unk0x00433370(void* p_unk)
{
    return new CGOTarget(p_unk, this);
}

class CGOControllerChopper {
public:
    CGOControllerChopper(void* p_unk, CGOControllerChopperType* p_type);

private:
    char m_unk0x00[0xe4];
};

// FUNCTION: KNIGHTRIDER 0x00435ab0
CGOControllerChopper* CGOControllerChopperType::Unk0x00435ab0(void* p_unk)
{
    return new CGOControllerChopper(p_unk, this);
}

class CGOTogglePresenceType;

class CGOTogglePresence {
public:
    CGOTogglePresence(void* p_unk, CGOTogglePresenceType* p_type);

private:
    char m_unk0x00[0x13c];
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

class CGOHull {
public:
    CGOHull(void* p_unk, CGOHullType* p_type);

private:
    char m_unk0x00[0xf0];
};

// FUNCTION: KNIGHTRIDER 0x00436480
CGOHull* CGOHullType::Unk0x00436480(void* p_unk)
{
    return new CGOHull(p_unk, this);
}

class CBattleVehicleType;

class CBattleVehicle {
public:
    CBattleVehicle(void* p_unk, CBattleVehicleType* p_type);

private:
    char m_unk0x00[0x3c8];
};

class CBattleVehicleType {
public:
    CBattleVehicle* Unk0x00439f90(void* p_unk);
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
    char m_unk0x00[0x5d4];
};

class CRecordedVehicleType {
public:
    CRecordedVehicle* Unk0x0043a190(void* p_unk);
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
    char m_unk0x00[0x418];
};

class CPlayedBackVehicleType {
public:
    CPlayedBackVehicle* Unk0x0043a380(void* p_unk);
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
    char m_unk0x00[0xdc];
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

private:
    char m_unk0x00[0x43c];

public:
    void* Unk0x00492820();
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

class CDaviMenuControlCarouselText {
public:
    CDaviMenuControlCarouselText(void* p_unk, CDaviMenuControlCarouselTextType* p_type);

private:
    char m_unk0x00[0x958];

public:
    void* Unk0x00495100();
};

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
    char m_unk0x00[0x58c];

public:
    void* Unk0x00496db0();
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
    char m_unk0x00[0x52c];

public:
    void* Unk0x004981c0();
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

class CDaviMenuControlLabel {
public:
    CDaviMenuControlLabel(void* p_unk, CDaviMenuControlLabelType* p_type);

private:
    char m_unk0x00[0x6f8];

public:
    void* Unk0x0049ab90();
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

class CDaviMenuControlSliderType {
public:
    CDaviMenuControlSlider* Unk0x0049cab0(void* p_unk);

public:
    void* Unk0x0049caa0();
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
    char m_unk0x00[0x28c];

public:
    void* Unk0x0049da70();
};

class CDaviMenuControlStateType {
public:
    CDaviMenuControlState* Unk0x0049d8b0(void* p_unk);

public:
    void* Unk0x0049d8a0();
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
    char m_unk0x00[0x3ec];
};

class CParticleSystemType {
public:
    CParticleSystem* Unk0x004e3660(void* p_unk);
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

extern CUnk0x0051e0a0 g_unk0x0065a988;

// FUNCTION: KNIGHTRIDER 0x0049d8a0
void* CDaviMenuControlStateType::Unk0x0049d8a0()
{
    return &g_unk0x0065a988;
}
