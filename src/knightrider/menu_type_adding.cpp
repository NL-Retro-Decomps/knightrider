// A level of the menu gets the types of everything that can stand on a page. The class names are the game's (from its
// RTTI), except the CUnk names, which are ours; the texts are the program's.

#include "object_types.h"

// The bases as shared_bases.h has them. They are repeated here for the second constructor below.
class CDaviMenuNodeType : public CDaviGameObjectType {
public:
    CDaviMenuNodeType(const DaviString& p_name) : CDaviGameObjectType(p_name) {}
};

class CDaviMenuControlType : public CDaviMenuNodeType {
public:
    CDaviMenuControlType(const DaviString& p_name); // menu_types.cpp
};

// Chooses the constructor below.
struct CUnkPutInPlace {};

class CDaviMenuControlInteractiveType : public CDaviMenuControlType {
public:
    CDaviMenuControlInteractiveType(const DaviString& p_name); // menu_types.cpp

    // Not a constructor of the game: the original puts the one above in place for the first three types of
    // 0x0049eb80 and calls it (0x00499990) for the other four, which are its only callers. LIKELY the game has its body in
    // the class, and the compiler stopped putting it in place after three. Found by trying: written like that, the
    // compiler calls it here for all seven.
    __forceinline CDaviMenuControlInteractiveType(const DaviString& p_name, CUnkPutInPlace) : CDaviMenuControlType(p_name) {}
};

class CDaviMenuControlSliderType : public CDaviMenuControlInteractiveType {
public:
    CDaviMenuControlSliderType(); // menu_types.cpp
};

class CDaviMenuControlStateType : public CDaviMenuControlType {
public:
    CDaviMenuControlStateType(); // menu_types.cpp
};

class CDaviMenuFocusFollowerType : public CDaviMenuNodeType {
public:
    CDaviMenuFocusFollowerType(); // menu_types.cpp
};

class CDaviMenuRotatorType : public CDaviMenuNodeType {
public:
    CDaviMenuRotatorType(); // menu_types.cpp
};

class CDaviMenuTextType : public CDaviMenuNodeType {
public:
    CDaviMenuTextType(); // menu_types.cpp
};

// The tables of the thirteen types below have 14 entries (data/classes.tsv); CDaviGameObjectType declares the first 12.
// VTABLE: KNIGHTRIDER 0x006111dc
class CDaviMenuControlButtonType : public CDaviMenuControlInteractiveType {
public:
    CDaviMenuControlButtonType() : CDaviMenuControlInteractiveType("ControlButton", CUnkPutInPlace()) {}
};

// VTABLE: KNIGHTRIDER 0x006113b4
class CDaviMenuControlCarouselType : public CDaviMenuControlInteractiveType {
public:
    CDaviMenuControlCarouselType() : CDaviMenuControlInteractiveType("ControlCarousel", CUnkPutInPlace()) {}
};

// VTABLE: KNIGHTRIDER 0x0061148c
class CDaviMenuControlCarouselSimpleType : public CDaviMenuControlInteractiveType {
public:
    CDaviMenuControlCarouselSimpleType() : CDaviMenuControlInteractiveType("ControlCarouselSimple", CUnkPutInPlace()) {}
};

// VTABLE: KNIGHTRIDER 0x0061160c
class CDaviMenuControlCarouselTextType : public CDaviMenuControlInteractiveType {
public:
    CDaviMenuControlCarouselTextType() : CDaviMenuControlInteractiveType("ControlCarouselText") {}
};

// VTABLE: KNIGHTRIDER 0x00611774
class CDaviMenuControlCheckBoxType : public CDaviMenuControlInteractiveType {
public:
    CDaviMenuControlCheckBoxType() : CDaviMenuControlInteractiveType("ControlCheckBox") {}
};

// VTABLE: KNIGHTRIDER 0x00611874
class CDaviMenuControlEditType : public CDaviMenuControlInteractiveType {
public:
    CDaviMenuControlEditType() : CDaviMenuControlInteractiveType("ControlEdit") {}
};

// VTABLE: KNIGHTRIDER 0x006119d0
class CDaviMenuControlEditGridType : public CDaviMenuControlInteractiveType {
public:
    CDaviMenuControlEditGridType() : CDaviMenuControlInteractiveType("ControlEditGrid") {}
};

// VTABLE: KNIGHTRIDER 0x00611ad8
class CDaviMenuControlFormType : public CDaviMenuControlType {
public:
    CDaviMenuControlFormType() : CDaviMenuControlType("ControlForm") {}
};

// VTABLE: KNIGHTRIDER 0x00611bf0
class CDaviMenuControlLabelType : public CDaviMenuControlType {
public:
    CDaviMenuControlLabelType() : CDaviMenuControlType("ControlLabel") {}
};

// VTABLE: KNIGHTRIDER 0x00611cc0
class CDaviMenuControlOptionType : public CDaviMenuControlType {
public:
    CDaviMenuControlOptionType() : CDaviMenuControlType("ControlOption") {}
};

// VTABLE: KNIGHTRIDER 0x00611d9c
class CDaviMenuControlPlaceholderType : public CDaviMenuControlType {
public:
    CDaviMenuControlPlaceholderType() : CDaviMenuControlType("ControlPlaceholder") {}
};

// VTABLE: KNIGHTRIDER 0x00611e6c
class CDaviMenuControlProgressType : public CDaviMenuControlType {
public:
    CDaviMenuControlProgressType() : CDaviMenuControlType("ControlProgress") {}
};

// VTABLE: KNIGHTRIDER 0x00611f60
class CDaviMenuControlProgressItemType : public CDaviMenuControlType {
public:
    CDaviMenuControlProgressItemType() : CDaviMenuControlType("ControlProgressItem") {}
};

class CUnkItemSink {
public:
    void Unk0x004b5470(int p_item); // game_level_type_adding.cpp

    void Add(CDaviGameObjectType* p_type) { Unk0x004b5470(reinterpret_cast<int>(p_type)); }
};

// The level of a menu, LIKELY the game's CDaviMenuLevel: data/knightrider.csv places 0x0049eb80 among its functions.
class CUnkMenuRoot {
public:
    void Unk0x0049eb80();
};

// Makes the eighteen types and adds them to the level.
// FUNCTION: KNIGHTRIDER 0x0049eb80
void CUnkMenuRoot::Unk0x0049eb80()
{
    CUnkItemSink* level = reinterpret_cast<CUnkItemSink*>(this);
    level->Add(new CDaviMenuControlButtonType);
    level->Add(new CDaviMenuControlCarouselType);
    level->Add(new CDaviMenuControlCarouselSimpleType);
    level->Add(new CDaviMenuControlCarouselTextType);
    level->Add(new CDaviMenuControlCheckBoxType);
    level->Add(new CDaviMenuControlEditType);
    level->Add(new CDaviMenuControlEditGridType);
    level->Add(new CDaviMenuControlFormType);
    level->Add(new CDaviMenuControlLabelType);
    level->Add(new CDaviMenuControlOptionType);
    level->Add(new CDaviMenuControlPlaceholderType);
    level->Add(new CDaviMenuControlProgressType);
    level->Add(new CDaviMenuControlProgressItemType);
    level->Add(new CDaviMenuControlSliderType);
    level->Add(new CDaviMenuControlStateType);
    level->Add(new CDaviMenuRotatorType);
    level->Add(new CDaviMenuTextType);
    level->Add(new CDaviMenuFocusFollowerType);
}
