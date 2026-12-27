#include "davi_string.h"

// Small functions that return the address of a global. The class names are the game's (from its RTTI), where
// the function is in a virtual table. The names of the functions and variables are ours, and the variables'
// types are not known.

extern DaviString g_unk0x0065962c;

extern DaviString g_unk0x00659630;

extern DaviString g_unk0x00659634;

extern DaviString g_unk0x00659638;

extern DaviString g_unk0x0065963c;

extern DaviString g_unk0x00659640;

extern DaviString g_unk0x00659644;

extern DaviString g_unk0x00659648;

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065a8a0;

extern CUnk0x0051e0a0 g_unk0x0065a8b0;

extern CUnk0x0051e0a0 g_unk0x0065a8b8;

extern CUnk0x0051e0a0 g_unk0x0065a8c8;

extern CUnk0x0051e0a0 g_unk0x0065a8e8;

extern CUnk0x0051e0a0 g_unk0x0065a918;

extern CUnk0x0051e0a0 g_unk0x0065a928;

extern CUnk0x0051e0a0 g_unk0x0065a948;

extern CUnk0x0051e0a0 g_unk0x0065a958;

extern CUnk0x0051e0a0 g_unk0x0065a960;

extern CUnk0x0051e0a0 g_unk0x0065a968;

extern CUnk0x0051e0a0 g_unk0x0065a9b0;

extern CUnk0x0051e0a0 g_unk0x0065a9b8;

extern CUnk0x0051e0a0 g_unk0x0065a9c8;

extern CUnk0x0051e0a0 g_unk0x0065a9d0;

extern int g_unk0x0065a9d8;

extern int g_unk0x0065a9f0;

extern CUnk0x0051e0a0 g_unk0x0065a9f8;

extern CUnk0x0051e0a0 g_unk0x0065aa28;

extern CUnk0x0051e0a0 g_unk0x0065aa40;

extern CUnk0x0051e0a0 g_unk0x0065aa58;

extern int g_unk0x0065aa68;

extern CUnk0x0051e0a0 g_unk0x0065aa90;

extern CUnk0x0051e0a0 g_unk0x0065aaa0;

extern CUnk0x0051e0a0 g_unk0x0065aab0;

extern CUnk0x0051e0a0 g_unk0x0065aab8;

extern CUnk0x0051e0a0 g_unk0x0065ab18;

// GLOBAL: KNIGHTRIDER 0x0065cad8
int g_unk0x0065cad8;

// GLOBAL: KNIGHTRIDER 0x0065cb28
int g_unk0x0065cb28;

// GLOBAL: KNIGHTRIDER 0x0065cc58
int g_unk0x0065cc58;

// GLOBAL: KNIGHTRIDER 0x0065ccd8
int g_unk0x0065ccd8;

// GLOBAL: KNIGHTRIDER 0x0065cda8
int g_unk0x0065cda8;

// GLOBAL: KNIGHTRIDER 0x0065cde0
int g_unk0x0065cde0;

// GLOBAL: KNIGHTRIDER 0x0065cf08
int g_unk0x0065cf08;

// GLOBAL: KNIGHTRIDER 0x0065d0a8
int g_unk0x0065d0a8;

class NiAlphaProperty {
public:
    void* Unk0x00403ea0();
};

// FUNCTION: KNIGHTRIDER 0x00403ea0
void* NiAlphaProperty::Unk0x00403ea0()
{
    return &g_unk0x0065cda8;
}

class NiVertexColorProperty {
public:
    void* Unk0x00403ef0();
};

// FUNCTION: KNIGHTRIDER 0x00403ef0
void* NiVertexColorProperty::Unk0x00403ef0()
{
    return &g_unk0x0065ccd8;
}

class NiZBufferProperty {
public:
    void* Unk0x00403f10();
};

// FUNCTION: KNIGHTRIDER 0x00403f10
void* NiZBufferProperty::Unk0x00403f10()
{
    return &g_unk0x0065cde0;
}

class NiAlphaAccumulator {
public:
    void* Unk0x00419ff0();
};

// FUNCTION: KNIGHTRIDER 0x00419ff0
void* NiAlphaAccumulator::Unk0x00419ff0()
{
    return &g_unk0x0065cc58;
}

class NiFogProperty {
public:
    void* Unk0x0041fcf0();
};

// FUNCTION: KNIGHTRIDER 0x0041fcf0
void* NiFogProperty::Unk0x0041fcf0()
{
    return &g_unk0x0065cad8;
}

class CFixedProperty {
public:
    void* Unk0x0043f070();
};

// FUNCTION: KNIGHTRIDER 0x0043f070
void* CFixedProperty::Unk0x0043f070()
{
    return &g_unk0x00659640;
}

class CFixedPropInt {
public:
    void* Unk0x0043f0a0();
};

// FUNCTION: KNIGHTRIDER 0x0043f0a0
void* CFixedPropInt::Unk0x0043f0a0()
{
    return &g_unk0x0065962c;
}

class CFixedPropFloat {
public:
    void* Unk0x0043f150();
};

// FUNCTION: KNIGHTRIDER 0x0043f150
void* CFixedPropFloat::Unk0x0043f150()
{
    return &g_unk0x00659638;
}

class CFixedPropString {
public:
    void* Unk0x0043f1e0();
};

// FUNCTION: KNIGHTRIDER 0x0043f1e0
void* CFixedPropString::Unk0x0043f1e0()
{
    return &g_unk0x00659644;
}

class CFixedPropIntList {
public:
    void* Unk0x0043f270();
};

// FUNCTION: KNIGHTRIDER 0x0043f270
void* CFixedPropIntList::Unk0x0043f270()
{
    return &g_unk0x00659630;
}

class CFixedPropFloatList {
public:
    void* Unk0x0043f4c0();
};

// FUNCTION: KNIGHTRIDER 0x0043f4c0
void* CFixedPropFloatList::Unk0x0043f4c0()
{
    return &g_unk0x00659634;
}

class CFixedPropFK {
public:
    void* Unk0x0043f700();
};

// FUNCTION: KNIGHTRIDER 0x0043f700
void* CFixedPropFK::Unk0x0043f700()
{
    return &g_unk0x00659648;
}

class CFixedPropFKList {
public:
    void* Unk0x0043f7c0();
};

// FUNCTION: KNIGHTRIDER 0x0043f7c0
void* CFixedPropFKList::Unk0x0043f7c0()
{
    return &g_unk0x0065963c;
}

class NiWireframeProperty {
public:
    void* Unk0x0048a130();
};

// FUNCTION: KNIGHTRIDER 0x0048a130
void* NiWireframeProperty::Unk0x0048a130()
{
    return &g_unk0x0065cb28;
}

class CDaviMenuObject {
public:
    void* Unk0x00490a70();
};

// FUNCTION: KNIGHTRIDER 0x00490a70
void* CDaviMenuObject::Unk0x00490a70()
{
    return &g_unk0x0065aa68;
}

class CDaviMenuControlType {
public:
    void* Unk0x00491350();
};

// FUNCTION: KNIGHTRIDER 0x00491350
void* CDaviMenuControlType::Unk0x00491350()
{
    return &g_unk0x0065a960;
}

class CDaviMenuNode {
public:
    void* Unk0x00491940();
};

// FUNCTION: KNIGHTRIDER 0x00491940
void* CDaviMenuNode::Unk0x00491940()
{
    return &g_unk0x0065a9f0;
}

class CDaviMenuControl {
public:
    void* Unk0x00491bf0();
};

// FUNCTION: KNIGHTRIDER 0x00491bf0
void* CDaviMenuControl::Unk0x00491bf0()
{
    return &g_unk0x0065a8b8;
}

class CDaviMenuControlInteractiveType {
public:
    void* Unk0x00492540();
};

// FUNCTION: KNIGHTRIDER 0x00492540
void* CDaviMenuControlInteractiveType::Unk0x00492540()
{
    return &g_unk0x0065a8e8;
}

class CDaviMenuControlInteractive {
public:
    void* Unk0x004929b0();
};

// FUNCTION: KNIGHTRIDER 0x004929b0
void* CDaviMenuControlInteractive::Unk0x004929b0()
{
    return &g_unk0x0065aaa0;
}

class CDaviMenuControlCheckBoxType {
public:
    void* Unk0x00495dd0();
};

// FUNCTION: KNIGHTRIDER 0x00495dd0
void* CDaviMenuControlCheckBoxType::Unk0x00495dd0()
{
    return &g_unk0x0065aa28;
}

class CDaviMenuControlCheckBox {
public:
    void* Unk0x00495f10();
};

// FUNCTION: KNIGHTRIDER 0x00495f10
void* CDaviMenuControlCheckBox::Unk0x00495f10()
{
    return &g_unk0x0065a958;
}

class CDaviMenuControlField {
public:
    void* Unk0x00499630();
};

// FUNCTION: KNIGHTRIDER 0x00499630
void* CDaviMenuControlField::Unk0x00499630()
{
    return &g_unk0x0065a928;
}

class CDaviMenuControlFormType {
public:
    void* Unk0x00499740();
};

// FUNCTION: KNIGHTRIDER 0x00499740
void* CDaviMenuControlFormType::Unk0x00499740()
{
    return &g_unk0x0065aa90;
}

class CDaviMenuControlForm {
public:
    void* Unk0x00499790();
};

// FUNCTION: KNIGHTRIDER 0x00499790
void* CDaviMenuControlForm::Unk0x00499790()
{
    return &g_unk0x0065a8a0;
}

class CDaviMenuControlOptionType {
public:
    void* Unk0x0049b520();
};

// FUNCTION: KNIGHTRIDER 0x0049b520
void* CDaviMenuControlOptionType::Unk0x0049b520()
{
    return &g_unk0x0065aa58;
}

class CDaviMenuControlOption {
public:
    void* Unk0x0049b680();
};

// FUNCTION: KNIGHTRIDER 0x0049b680
void* CDaviMenuControlOption::Unk0x0049b680()
{
    return &g_unk0x0065a8c8;
}

class CDaviMenuControlProgressType {
public:
    void* Unk0x0049c0d0();
};

// FUNCTION: KNIGHTRIDER 0x0049c0d0
void* CDaviMenuControlProgressType::Unk0x0049c0d0()
{
    return &g_unk0x0065a948;
}

class CDaviMenuControlProgress {
public:
    void* Unk0x0049c1f0();
};

// FUNCTION: KNIGHTRIDER 0x0049c1f0
void* CDaviMenuControlProgress::Unk0x0049c1f0()
{
    return &g_unk0x0065a968;
}

class CDaviMenuEvent {
public:
    void* Unk0x0049dc60();
};

// FUNCTION: KNIGHTRIDER 0x0049dc60
void* CDaviMenuEvent::Unk0x0049dc60()
{
    return &g_unk0x0065aa40;
}

class CDaviMenuFocusFollowerType {
public:
    void* Unk0x0049ddf0();
};

// FUNCTION: KNIGHTRIDER 0x0049ddf0
void* CDaviMenuFocusFollowerType::Unk0x0049ddf0()
{
    return &g_unk0x0065a9c8;
}

class CDaviMenuNodeType {
public:
    void* Unk0x0049de40();
};

// FUNCTION: KNIGHTRIDER 0x0049de40
void* CDaviMenuNodeType::Unk0x0049de40()
{
    return &g_unk0x0065a9d8;
}

class CDaviMenuFocusFollower {
public:
    void* Unk0x0049df90();
};

// FUNCTION: KNIGHTRIDER 0x0049df90
void* CDaviMenuFocusFollower::Unk0x0049df90()
{
    return &g_unk0x0065a9d0;
}

class CDaviMenuMouseType {
public:
    void* Unk0x004a00a0();
};

// FUNCTION: KNIGHTRIDER 0x004a00a0
void* CDaviMenuMouseType::Unk0x004a00a0()
{
    return &g_unk0x0065a918;
}

class CDaviMenuMouse {
public:
    void* Unk0x004a0410();
};

// FUNCTION: KNIGHTRIDER 0x004a0410
void* CDaviMenuMouse::Unk0x004a0410()
{
    return &g_unk0x0065a9b8;
}

class CDaviMenuRotatorType {
public:
    void* Unk0x004a20f0();
};

// FUNCTION: KNIGHTRIDER 0x004a20f0
void* CDaviMenuRotatorType::Unk0x004a20f0()
{
    return &g_unk0x0065a9f8;
}

class CDaviMenuRotator {
public:
    void* Unk0x004a22c0();
};

// FUNCTION: KNIGHTRIDER 0x004a22c0
void* CDaviMenuRotator::Unk0x004a22c0()
{
    return &g_unk0x0065a8b0;
}

class CDaviMenuTextType {
public:
    void* Unk0x004a32e0();
};

// FUNCTION: KNIGHTRIDER 0x004a32e0
void* CDaviMenuTextType::Unk0x004a32e0()
{
    return &g_unk0x0065a9b0;
}

class NiDaviShadowSkinStreamable {
public:
    void* Unk0x004a92b0();
};

// FUNCTION: KNIGHTRIDER 0x004a92b0
void* NiDaviShadowSkinStreamable::Unk0x004a92b0()
{
    return &g_unk0x0065ab18;
}

class NiDaviChunkListStreamable {
public:
    void* Unk0x004b1a90();
};

// FUNCTION: KNIGHTRIDER 0x004b1a90
void* NiDaviChunkListStreamable::Unk0x004b1a90()
{
    return &g_unk0x0065aab0;
}

class NiDaviWaypointsStreamable {
public:
    void* Unk0x004b1fb0();
};

// FUNCTION: KNIGHTRIDER 0x004b1fb0
void* NiDaviWaypointsStreamable::Unk0x004b1fb0()
{
    return &g_unk0x0065aab8;
}

class NiStencilProperty {
public:
    void* Unk0x004f2a10();
};

// FUNCTION: KNIGHTRIDER 0x004f2a10
void* NiStencilProperty::Unk0x004f2a10()
{
    return &g_unk0x0065cf08;
}

class NiDitherProperty {
public:
    void* Unk0x0053c560();
};

// FUNCTION: KNIGHTRIDER 0x0053c560
void* NiDitherProperty::Unk0x0053c560()
{
    return &g_unk0x0065d0a8;
}
