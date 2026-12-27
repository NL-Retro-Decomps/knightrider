// The constructors of the types of the menu objects. The class names are the game's (from its RTTI), the
// names of the parameters are ours. The order matters: the compiler puts the base constructors in place.

#include "shared_bases.h"

// FUNCTION: KNIGHTRIDER 0x00491330
CDaviMenuControlType::CDaviMenuControlType(const DaviString& p_name) : CDaviMenuNodeType(p_name)
{
}

// FUNCTION: KNIGHTRIDER 0x00499990
CDaviMenuControlInteractiveType::CDaviMenuControlInteractiveType(const DaviString& p_name) : CDaviMenuControlType(p_name)
{
}

// FUNCTION: KNIGHTRIDER 0x0049ca60
CDaviMenuControlSliderType::CDaviMenuControlSliderType() : CDaviMenuControlInteractiveType("ControlSlider")
{
}

// FUNCTION: KNIGHTRIDER 0x0049d860
CDaviMenuControlStateType::CDaviMenuControlStateType() : CDaviMenuControlType("ControlState")
{
}

// FUNCTION: KNIGHTRIDER 0x0049de00
CDaviMenuFocusFollowerType::CDaviMenuFocusFollowerType() : CDaviMenuNodeType("FocusFollower")
{
}

// FUNCTION: KNIGHTRIDER 0x004a2100
CDaviMenuRotatorType::CDaviMenuRotatorType() : CDaviMenuNodeType("Rotator")
{
}

// FUNCTION: KNIGHTRIDER 0x004a32f0
CDaviMenuTextType::CDaviMenuTextType() : CDaviMenuNodeType("Text")
{
}
