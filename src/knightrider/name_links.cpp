// Globals that are built before main from a class name and the address of another global. The class of
// these objects and the names of the variables are ours.

// The original reaches these initializers through a jump of their own, as with this pragma.
#pragma inline_depth(0)

class CUnk0x0051e0a0 {
public:
    CUnk0x0051e0a0(const char* p_name, void* p_unk0x04);

    const char* m_name; // 0x00
    void* m_unk0x04;    // 0x04
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0051e0a0
CUnk0x0051e0a0::CUnk0x0051e0a0(const char* p_name, void* p_unk0x04)
{
    m_name = p_name;
    m_unk0x04 = p_unk0x04;
}
#pragma auto_inline(on)

// GLOBAL: KNIGHTRIDER 0x0065a9d8
// g_unk0x0065a9d8
CUnk0x0051e0a0 g_unk0x0065a9d8("CDaviMenuNodeType", 0);

// GLOBAL: KNIGHTRIDER 0x0065a9f0
// g_unk0x0065a9f0
CUnk0x0051e0a0 g_unk0x0065a9f0("CDaviMenuNode", 0);

// GLOBAL: KNIGHTRIDER 0x0065aa68
// g_unk0x0065aa68
CUnk0x0051e0a0 g_unk0x0065aa68("CDaviMenuObject", 0);

// GLOBAL: KNIGHTRIDER 0x0065c928
// g_unk0x0065c928
int g_unk0x0065c928;

// GLOBAL: KNIGHTRIDER 0x0065cdb0
// g_unk0x0065cdb0
int g_unk0x0065cdb0;

// GLOBAL: KNIGHTRIDER 0x0065cdf0
// g_unk0x0065cdf0
int g_unk0x0065cdf0;

// GLOBAL: KNIGHTRIDER 0x0065cea8
// g_unk0x0065cea8
int g_unk0x0065cea8;

extern CUnk0x0051e0a0 g_unk0x0065a898;
extern CUnk0x0051e0a0 g_unk0x0065a8a0;
extern CUnk0x0051e0a0 g_unk0x0065a8a8;
extern CUnk0x0051e0a0 g_unk0x0065a8b0;
extern CUnk0x0051e0a0 g_unk0x0065a8b8;
extern CUnk0x0051e0a0 g_unk0x0065a8c8;
extern CUnk0x0051e0a0 g_unk0x0065a8d8;
extern CUnk0x0051e0a0 g_unk0x0065a8e8;
extern CUnk0x0051e0a0 g_unk0x0065a8f8;
extern CUnk0x0051e0a0 g_unk0x0065a908;
extern CUnk0x0051e0a0 g_unk0x0065a918;
extern CUnk0x0051e0a0 g_unk0x0065a928;
extern CUnk0x0051e0a0 g_unk0x0065a930;
extern CUnk0x0051e0a0 g_unk0x0065a938;
extern CUnk0x0051e0a0 g_unk0x0065a948;
extern CUnk0x0051e0a0 g_unk0x0065a950;
extern CUnk0x0051e0a0 g_unk0x0065a958;
extern CUnk0x0051e0a0 g_unk0x0065a960;
extern CUnk0x0051e0a0 g_unk0x0065a968;
extern CUnk0x0051e0a0 g_unk0x0065a970;
extern CUnk0x0051e0a0 g_unk0x0065a980;
extern CUnk0x0051e0a0 g_unk0x0065a988;
extern CUnk0x0051e0a0 g_unk0x0065a998;
extern CUnk0x0051e0a0 g_unk0x0065a9a0;
extern CUnk0x0051e0a0 g_unk0x0065a9a8;
extern CUnk0x0051e0a0 g_unk0x0065a9b0;
extern CUnk0x0051e0a0 g_unk0x0065a9b8;
extern CUnk0x0051e0a0 g_unk0x0065a9c8;
extern CUnk0x0051e0a0 g_unk0x0065a9d0;
extern CUnk0x0051e0a0 g_unk0x0065a9e0;
extern CUnk0x0051e0a0 g_unk0x0065a9e8;
extern CUnk0x0051e0a0 g_unk0x0065a9f8;
extern CUnk0x0051e0a0 g_unk0x0065aa00;
extern CUnk0x0051e0a0 g_unk0x0065aa18;
extern CUnk0x0051e0a0 g_unk0x0065aa20;
extern CUnk0x0051e0a0 g_unk0x0065aa28;
extern CUnk0x0051e0a0 g_unk0x0065aa30;
extern CUnk0x0051e0a0 g_unk0x0065aa38;
extern CUnk0x0051e0a0 g_unk0x0065aa40;
extern CUnk0x0051e0a0 g_unk0x0065aa50;
extern CUnk0x0051e0a0 g_unk0x0065aa58;
extern CUnk0x0051e0a0 g_unk0x0065aa70;
extern CUnk0x0051e0a0 g_unk0x0065aa78;
extern CUnk0x0051e0a0 g_unk0x0065aa80;
extern CUnk0x0051e0a0 g_unk0x0065aa88;
extern CUnk0x0051e0a0 g_unk0x0065aa90;
extern CUnk0x0051e0a0 g_unk0x0065aaa0;
extern CUnk0x0051e0a0 g_unk0x0065aab0;
extern CUnk0x0051e0a0 g_unk0x0065aab8;
extern CUnk0x0051e0a0 g_unk0x0065ab18;
extern CUnk0x0051e0a0 g_unk0x0065ad38;
extern CUnk0x0051e0a0 g_unk0x0065b5d8;
extern CUnk0x0051e0a0 g_unk0x0065bc00;
extern CUnk0x0051e0a0 g_unk0x00660b18;
extern CUnk0x0051e0a0 g_unk0x00668b28;

// GLOBAL: KNIGHTRIDER 0x0065a960
// g_unk0x0065a960
CUnk0x0051e0a0 g_unk0x0065a960("CDaviMenuControlType", &g_unk0x0065a9d8);

// GLOBAL: KNIGHTRIDER 0x0065a8b8
// g_unk0x0065a8b8
CUnk0x0051e0a0 g_unk0x0065a8b8("CDaviMenuControl", &g_unk0x0065a9f0);

// GLOBAL: KNIGHTRIDER 0x0065a930
// g_unk0x0065a930
CUnk0x0051e0a0 g_unk0x0065a930("CDaviMenuControlButtonType", &g_unk0x0065a8e8);

// GLOBAL: KNIGHTRIDER 0x0065a898
// g_unk0x0065a898
CUnk0x0051e0a0 g_unk0x0065a898("CDaviMenuControlButton", &g_unk0x0065aaa0);

// GLOBAL: KNIGHTRIDER 0x0065a8a8
// g_unk0x0065a8a8
CUnk0x0051e0a0 g_unk0x0065a8a8("CDaviMenuControlCarouselType", &g_unk0x0065a8e8);

// GLOBAL: KNIGHTRIDER 0x0065aa00
// g_unk0x0065aa00
CUnk0x0051e0a0 g_unk0x0065aa00("CDaviMenuControlCarousel", &g_unk0x0065aaa0);

// GLOBAL: KNIGHTRIDER 0x0065a998
// g_unk0x0065a998
CUnk0x0051e0a0 g_unk0x0065a998("CDaviMenuControlCarouselSimpleType", &g_unk0x0065a8e8);

// GLOBAL: KNIGHTRIDER 0x0065aa20
// g_unk0x0065aa20
CUnk0x0051e0a0 g_unk0x0065aa20("CDaviMenuControlCarouselSimple", &g_unk0x0065aaa0);

// GLOBAL: KNIGHTRIDER 0x0065a8d8
// g_unk0x0065a8d8
CUnk0x0051e0a0 g_unk0x0065a8d8("CDaviMenuControlCarouselTextType", &g_unk0x0065a8e8);

// GLOBAL: KNIGHTRIDER 0x0065aa80
// g_unk0x0065aa80
CUnk0x0051e0a0 g_unk0x0065aa80("CDaviMenuControlCarouselText", &g_unk0x0065aaa0);

// GLOBAL: KNIGHTRIDER 0x0065aa28
// g_unk0x0065aa28
CUnk0x0051e0a0 g_unk0x0065aa28("CDaviMenuControlCheckBoxType", &g_unk0x0065a8e8);

// GLOBAL: KNIGHTRIDER 0x0065a958
// g_unk0x0065a958
CUnk0x0051e0a0 g_unk0x0065a958("CDaviMenuControlCheckBox", &g_unk0x0065aaa0);

// GLOBAL: KNIGHTRIDER 0x0065aa50
// g_unk0x0065aa50
CUnk0x0051e0a0 g_unk0x0065aa50("CDaviMenuControlEditType", &g_unk0x0065a8e8);

// GLOBAL: KNIGHTRIDER 0x0065a980
// g_unk0x0065a980
CUnk0x0051e0a0 g_unk0x0065a980("CDaviMenuControlEdit", &g_unk0x0065aaa0);

// GLOBAL: KNIGHTRIDER 0x0065a9e8
// g_unk0x0065a9e8
CUnk0x0051e0a0 g_unk0x0065a9e8("CDaviMenuControlEditGridType", &g_unk0x0065a8e8);

// GLOBAL: KNIGHTRIDER 0x0065a938
// g_unk0x0065a938
CUnk0x0051e0a0 g_unk0x0065a938("CDaviMenuControlEditGrid", &g_unk0x0065aaa0);

// GLOBAL: KNIGHTRIDER 0x0065a928
// g_unk0x0065a928
CUnk0x0051e0a0 g_unk0x0065a928("CDaviMenuControlField", &g_unk0x0065aa68);

// GLOBAL: KNIGHTRIDER 0x0065aa90
// g_unk0x0065aa90
CUnk0x0051e0a0 g_unk0x0065aa90("CDaviMenuControlFormType", &g_unk0x0065a960);

// GLOBAL: KNIGHTRIDER 0x0065a8a0
// g_unk0x0065a8a0
CUnk0x0051e0a0 g_unk0x0065a8a0("CDaviMenuControlForm", &g_unk0x0065a8b8);

// GLOBAL: KNIGHTRIDER 0x0065a8e8
// g_unk0x0065a8e8
CUnk0x0051e0a0 g_unk0x0065a8e8("CDaviMenuControlInteractiveType", &g_unk0x0065a960);

// GLOBAL: KNIGHTRIDER 0x0065aaa0
// g_unk0x0065aaa0
CUnk0x0051e0a0 g_unk0x0065aaa0("CDaviMenuControlInteractive", &g_unk0x0065a8b8);

// GLOBAL: KNIGHTRIDER 0x0065aa88
// g_unk0x0065aa88
CUnk0x0051e0a0 g_unk0x0065aa88("CDaviMenuControlLabelType", &g_unk0x0065a960);

// GLOBAL: KNIGHTRIDER 0x0065a9e0
// g_unk0x0065a9e0
CUnk0x0051e0a0 g_unk0x0065a9e0("CDaviMenuControlLabel", &g_unk0x0065a8b8);

// GLOBAL: KNIGHTRIDER 0x0065aa58
// g_unk0x0065aa58
CUnk0x0051e0a0 g_unk0x0065aa58("CDaviMenuControlOptionType", &g_unk0x0065a960);

// GLOBAL: KNIGHTRIDER 0x0065a8c8
// g_unk0x0065a8c8
CUnk0x0051e0a0 g_unk0x0065a8c8("CDaviMenuControlOption", &g_unk0x0065a958);

// GLOBAL: KNIGHTRIDER 0x0065a8f8
// g_unk0x0065a8f8
CUnk0x0051e0a0 g_unk0x0065a8f8("CDaviMenuControlPlaceholderType", &g_unk0x0065a960);

// GLOBAL: KNIGHTRIDER 0x0065aa70
// g_unk0x0065aa70
CUnk0x0051e0a0 g_unk0x0065aa70("CDaviMenuControlPlaceholder", &g_unk0x0065a8b8);

// GLOBAL: KNIGHTRIDER 0x0065a948
// g_unk0x0065a948
CUnk0x0051e0a0 g_unk0x0065a948("CDaviMenuControlProgressType", &g_unk0x0065a960);

// GLOBAL: KNIGHTRIDER 0x0065a968
// g_unk0x0065a968
CUnk0x0051e0a0 g_unk0x0065a968("CDaviMenuControlProgress", &g_unk0x0065a8b8);

// GLOBAL: KNIGHTRIDER 0x0065a9a8
// g_unk0x0065a9a8
CUnk0x0051e0a0 g_unk0x0065a9a8("CDaviMenuControlProgressItemType", &g_unk0x0065a960);

// GLOBAL: KNIGHTRIDER 0x0065a950
// g_unk0x0065a950
CUnk0x0051e0a0 g_unk0x0065a950("CDaviMenuControlProgressItem", &g_unk0x0065a8b8);

// GLOBAL: KNIGHTRIDER 0x0065aa30
// g_unk0x0065aa30
CUnk0x0051e0a0 g_unk0x0065aa30("CDaviMenuControlSliderType", &g_unk0x0065a8e8);

// GLOBAL: KNIGHTRIDER 0x0065aa78
// g_unk0x0065aa78
CUnk0x0051e0a0 g_unk0x0065aa78("CDaviMenuControlSlider", &g_unk0x0065aaa0);

// GLOBAL: KNIGHTRIDER 0x0065a988
// g_unk0x0065a988
CUnk0x0051e0a0 g_unk0x0065a988("CDaviMenuControlStateType", &g_unk0x0065a960);

// GLOBAL: KNIGHTRIDER 0x0065a9a0
// g_unk0x0065a9a0
CUnk0x0051e0a0 g_unk0x0065a9a0("CDaviMenuControlState", &g_unk0x0065a8b8);

// GLOBAL: KNIGHTRIDER 0x0065aa40
// g_unk0x0065aa40
CUnk0x0051e0a0 g_unk0x0065aa40("CDaviMenuEvent", &g_unk0x0065aa68);

// GLOBAL: KNIGHTRIDER 0x0065a9c8
// g_unk0x0065a9c8
CUnk0x0051e0a0 g_unk0x0065a9c8("CDaviMenuFocusFollowerType", &g_unk0x0065a9d8);

// GLOBAL: KNIGHTRIDER 0x0065a9d0
// g_unk0x0065a9d0
CUnk0x0051e0a0 g_unk0x0065a9d0("CDaviMenuFocusFollower", &g_unk0x0065a9f0);

// GLOBAL: KNIGHTRIDER 0x0065a918
// g_unk0x0065a918
CUnk0x0051e0a0 g_unk0x0065a918("CDaviMenuMouseType", &g_unk0x0065a9d8);

// GLOBAL: KNIGHTRIDER 0x0065a9b8
// g_unk0x0065a9b8
CUnk0x0051e0a0 g_unk0x0065a9b8("CDaviMenuMouse", &g_unk0x0065a9f0);

// GLOBAL: KNIGHTRIDER 0x0065a9f8
// g_unk0x0065a9f8
CUnk0x0051e0a0 g_unk0x0065a9f8("CDaviMenuRotatorType", &g_unk0x0065a9d8);

// GLOBAL: KNIGHTRIDER 0x0065a8b0
// g_unk0x0065a8b0
CUnk0x0051e0a0 g_unk0x0065a8b0("CDaviMenuRotator", &g_unk0x0065a9f0);

// GLOBAL: KNIGHTRIDER 0x0065a9b0
// g_unk0x0065a9b0
CUnk0x0051e0a0 g_unk0x0065a9b0("CDaviMenuTextType", &g_unk0x0065a9d8);

// GLOBAL: KNIGHTRIDER 0x0065aa38
// g_unk0x0065aa38
CUnk0x0051e0a0 g_unk0x0065aa38("CDaviMenuText", &g_unk0x0065a9f0);

// GLOBAL: KNIGHTRIDER 0x0065a970
// g_unk0x0065a970
CUnk0x0051e0a0 g_unk0x0065a970("CDaviMenuTextGenerator", &g_unk0x0065aa68);

// GLOBAL: KNIGHTRIDER 0x0065a908
// g_unk0x0065a908
CUnk0x0051e0a0 g_unk0x0065a908("CDaviMenuWindowType", &g_unk0x0065a960);

// GLOBAL: KNIGHTRIDER 0x0065aa18
// g_unk0x0065aa18
CUnk0x0051e0a0 g_unk0x0065aa18("CDaviMenuWindow", &g_unk0x0065aa68);

// GLOBAL: KNIGHTRIDER 0x0065ab18
// g_unk0x0065ab18
CUnk0x0051e0a0 g_unk0x0065ab18("NiDaviShadowSkinStreamable", &g_unk0x0065cea8);

// GLOBAL: KNIGHTRIDER 0x0065aab0
// g_unk0x0065aab0
CUnk0x0051e0a0 g_unk0x0065aab0("NiDaviChunkListStreamable", &g_unk0x0065cea8);

// GLOBAL: KNIGHTRIDER 0x0065aab8
// g_unk0x0065aab8
CUnk0x0051e0a0 g_unk0x0065aab8("NiDaviWaypointsStreamable", &g_unk0x0065cea8);

// GLOBAL: KNIGHTRIDER 0x0065ad38
// g_unk0x0065ad38
CUnk0x0051e0a0 g_unk0x0065ad38("CDaviGameObjectNiNodeExtraData", &g_unk0x0065c928);

// GLOBAL: KNIGHTRIDER 0x0065b5d8
// g_unk0x0065b5d8
CUnk0x0051e0a0 g_unk0x0065b5d8("NiDaviPhysicsStreamable", &g_unk0x0065cea8);

// GLOBAL: KNIGHTRIDER 0x0065bc00
// g_unk0x0065bc00
CUnk0x0051e0a0 g_unk0x0065bc00("NiParticleSystemNode", &g_unk0x0065cdb0);

// GLOBAL: KNIGHTRIDER 0x00660b18
// g_unk0x00660b18
CUnk0x0051e0a0 g_unk0x00660b18("CDaviNiCorona", &g_unk0x0065cea8);

// GLOBAL: KNIGHTRIDER 0x00668b28
// g_unk0x00668b28
CUnk0x0051e0a0 g_unk0x00668b28("MasterPropertyAccumulator", &g_unk0x0065cdf0);
