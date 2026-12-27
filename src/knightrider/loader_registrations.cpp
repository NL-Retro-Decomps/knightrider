// Globals that are set before main by handing a name and a function to one function at 0x0059a580, which is
// in the NetImmerse part of the program. LIKELY its registration of loaders. All names here are ours, and the
// bodies are only there for the linker.

// LIBRARY: KNIGHTRIDER 0x0059a580
// RegisterLoader0x0059a580

// LIBRARY: KNIGHTRIDER 0x00569b10
// CreateObject0x00569b10

// LIBRARY: KNIGHTRIDER 0x00569f80
// CreateObject0x00569f80

// LIBRARY: KNIGHTRIDER 0x0056a790
// CreateObject0x0056a790

// LIBRARY: KNIGHTRIDER 0x0056cfe0
// CreateObject0x0056cfe0

// LIBRARY: KNIGHTRIDER 0x005717b0
// CreateObject0x005717b0

// LIBRARY: KNIGHTRIDER 0x00572a00
// CreateObject0x00572a00

// LIBRARY: KNIGHTRIDER 0x00578060
// CreateObject0x00578060

// LIBRARY: KNIGHTRIDER 0x00578560
// CreateObject0x00578560

// LIBRARY: KNIGHTRIDER 0x00579920
// CreateObject0x00579920

// LIBRARY: KNIGHTRIDER 0x0057a530
// CreateObject0x0057a530

// LIBRARY: KNIGHTRIDER 0x0057ac30
// CreateObject0x0057ac30

// LIBRARY: KNIGHTRIDER 0x0057e4e0
// CreateObject0x0057e4e0

// LIBRARY: KNIGHTRIDER 0x0057e870
// CreateObject0x0057e870

// LIBRARY: KNIGHTRIDER 0x0057f4d0
// CreateObject0x0057f4d0

// LIBRARY: KNIGHTRIDER 0x0057feb0
// CreateObject0x0057feb0

// LIBRARY: KNIGHTRIDER 0x00582fb0
// CreateObject0x00582fb0

// LIBRARY: KNIGHTRIDER 0x0058cef0
// CreateObject0x0058cef0

// LIBRARY: KNIGHTRIDER 0x0058dd00
// CreateObject0x0058dd00

// LIBRARY: KNIGHTRIDER 0x0058f680
// CreateObject0x0058f680

// LIBRARY: KNIGHTRIDER 0x00591590
// CreateObject0x00591590

// LIBRARY: KNIGHTRIDER 0x00591e10
// CreateObject0x00591e10

// LIBRARY: KNIGHTRIDER 0x00592ca0
// CreateObject0x00592ca0

// LIBRARY: KNIGHTRIDER 0x00593fe0
// CreateObject0x00593fe0

// LIBRARY: KNIGHTRIDER 0x00594450
// CreateObject0x00594450

// LIBRARY: KNIGHTRIDER 0x00595190
// CreateObject0x00595190

// LIBRARY: KNIGHTRIDER 0x00595f20
// CreateObject0x00595f20

// LIBRARY: KNIGHTRIDER 0x00596670
// CreateObject0x00596670

// LIBRARY: KNIGHTRIDER 0x00597190
// CreateObject0x00597190

// LIBRARY: KNIGHTRIDER 0x00597ea0
// CreateObject0x00597ea0

// LIBRARY: KNIGHTRIDER 0x00598450
// CreateObject0x00598450

// LIBRARY: KNIGHTRIDER 0x00598cf0
// CreateObject0x00598cf0

// LIBRARY: KNIGHTRIDER 0x0059b470
// CreateObject0x0059b470

// LIBRARY: KNIGHTRIDER 0x0059cb40
// CreateObject0x0059cb40

// LIBRARY: KNIGHTRIDER 0x0059e850
// CreateObject0x0059e850

// LIBRARY: KNIGHTRIDER 0x0059fc80
// CreateObject0x0059fc80

// LIBRARY: KNIGHTRIDER 0x005a2f40
// CreateObject0x005a2f40

// LIBRARY: KNIGHTRIDER 0x005a3440
// CreateObject0x005a3440

// LIBRARY: KNIGHTRIDER 0x005ad680
// CreateObject0x005ad680

// LIBRARY: KNIGHTRIDER 0x005adbd0
// CreateObject0x005adbd0

// LIBRARY: KNIGHTRIDER 0x005ae2b0
// CreateObject0x005ae2b0

extern "C" int g_registerSink;
extern "C" int g_registerSink = 0;

#pragma auto_inline(off)
extern "C" int RegisterLoader0x0059a580(const char* p_name, void (*p_create)())
{
    return p_name != 0 && p_create != 0;
}

extern "C" void CreateObject0x00569b10()
{
    g_registerSink = 1;
}

extern "C" void CreateObject0x00569f80()
{
    g_registerSink = 2;
}

extern "C" void CreateObject0x0056a790()
{
    g_registerSink = 3;
}

extern "C" void CreateObject0x0056cfe0()
{
    g_registerSink = 4;
}

extern "C" void CreateObject0x005717b0()
{
    g_registerSink = 5;
}

extern "C" void CreateObject0x00572a00()
{
    g_registerSink = 6;
}

extern "C" void CreateObject0x00578060()
{
    g_registerSink = 7;
}

extern "C" void CreateObject0x00578560()
{
    g_registerSink = 8;
}

extern "C" void CreateObject0x00579920()
{
    g_registerSink = 9;
}

extern "C" void CreateObject0x0057a530()
{
    g_registerSink = 10;
}

extern "C" void CreateObject0x0057ac30()
{
    g_registerSink = 11;
}

extern "C" void CreateObject0x0057e4e0()
{
    g_registerSink = 12;
}

extern "C" void CreateObject0x0057e870()
{
    g_registerSink = 13;
}

extern "C" void CreateObject0x0057f4d0()
{
    g_registerSink = 14;
}

extern "C" void CreateObject0x0057feb0()
{
    g_registerSink = 15;
}

extern "C" void CreateObject0x00582fb0()
{
    g_registerSink = 16;
}

extern "C" void CreateObject0x0058cef0()
{
    g_registerSink = 17;
}

extern "C" void CreateObject0x0058dd00()
{
    g_registerSink = 18;
}

extern "C" void CreateObject0x0058f680()
{
    g_registerSink = 19;
}

extern "C" void CreateObject0x00591590()
{
    g_registerSink = 20;
}

extern "C" void CreateObject0x00591e10()
{
    g_registerSink = 21;
}

extern "C" void CreateObject0x00592ca0()
{
    g_registerSink = 22;
}

extern "C" void CreateObject0x00593fe0()
{
    g_registerSink = 23;
}

extern "C" void CreateObject0x00594450()
{
    g_registerSink = 24;
}

extern "C" void CreateObject0x00595190()
{
    g_registerSink = 25;
}

extern "C" void CreateObject0x00595f20()
{
    g_registerSink = 26;
}

extern "C" void CreateObject0x00596670()
{
    g_registerSink = 27;
}

extern "C" void CreateObject0x00597190()
{
    g_registerSink = 28;
}

extern "C" void CreateObject0x00597ea0()
{
    g_registerSink = 29;
}

extern "C" void CreateObject0x00598450()
{
    g_registerSink = 30;
}

extern "C" void CreateObject0x00598cf0()
{
    g_registerSink = 31;
}

extern "C" void CreateObject0x0059b470()
{
    g_registerSink = 32;
}

extern "C" void CreateObject0x0059cb40()
{
    g_registerSink = 33;
}

extern "C" void CreateObject0x0059e850()
{
    g_registerSink = 34;
}

extern "C" void CreateObject0x0059fc80()
{
    g_registerSink = 35;
}

extern "C" void CreateObject0x005a2f40()
{
    g_registerSink = 36;
}

extern "C" void CreateObject0x005a3440()
{
    g_registerSink = 37;
}

extern "C" void CreateObject0x005ad680()
{
    g_registerSink = 38;
}

extern "C" void CreateObject0x005adbd0()
{
    g_registerSink = 39;
}

extern "C" void CreateObject0x005ae2b0()
{
    g_registerSink = 40;
}
#pragma auto_inline(on)

// GLOBAL: KNIGHTRIDER 0x00659574
// g_unk0x00659574
int g_unk0x00659574 = RegisterLoader0x0059a580("NiExtraData", CreateObject0x00579920);

// GLOBAL: KNIGHTRIDER 0x00659600
// g_unk0x00659600
int g_unk0x00659600 = RegisterLoader0x0059a580("NiNode", CreateObject0x00582fb0);

// GLOBAL: KNIGHTRIDER 0x006595f4
// g_unk0x006595f4
int g_unk0x006595f4 = RegisterLoader0x0059a580("NiScreenPolygon", CreateObject0x00591e10);

// GLOBAL: KNIGHTRIDER 0x0065956c
// g_unk0x0065956c
int g_unk0x0065956c = RegisterLoader0x0059a580("NiTexturingProperty", CreateObject0x0059fc80);

// GLOBAL: KNIGHTRIDER 0x00659568
// g_unk0x00659568
int g_unk0x00659568 = RegisterLoader0x0059a580("NiScreenTexture", CreateObject0x00592ca0);

// GLOBAL: KNIGHTRIDER 0x00659500
// g_unk0x00659500
int g_unk0x00659500 = RegisterLoader0x0059a580("NiCamera", CreateObject0x005717b0);

// GLOBAL: KNIGHTRIDER 0x006595cc
// g_unk0x006595cc
int g_unk0x006595cc = RegisterLoader0x0059a580("NiClusterAccumulator", CreateObject0x00572a00);

// GLOBAL: KNIGHTRIDER 0x00659620
// g_unk0x00659620
int g_unk0x00659620 = RegisterLoader0x0059a580("NiAlphaAccumulator", CreateObject0x00569b10);

// GLOBAL: KNIGHTRIDER 0x00659540
// g_unk0x00659540
int g_unk0x00659540 = RegisterLoader0x0059a580("NiAlphaProperty", CreateObject0x00569f80);

// GLOBAL: KNIGHTRIDER 0x00659594
// g_unk0x00659594
int g_unk0x00659594 = RegisterLoader0x0059a580("NiAmbientLight", CreateObject0x0056a790);

// GLOBAL: KNIGHTRIDER 0x00659508
// g_unk0x00659508
int g_unk0x00659508 = RegisterLoader0x0059a580("NiPalette", CreateObject0x0058cef0);

// GLOBAL: KNIGHTRIDER 0x00659548
// g_unk0x00659548
int g_unk0x00659548 = RegisterLoader0x0059a580("NiPixelData", CreateObject0x0058dd00);

// GLOBAL: KNIGHTRIDER 0x00659578
// g_unk0x00659578
int g_unk0x00659578 = RegisterLoader0x0059a580("NiBltSource", CreateObject0x0056cfe0);

// GLOBAL: KNIGHTRIDER 0x006595a4
// g_unk0x006595a4
int g_unk0x006595a4 = RegisterLoader0x0059a580("NiDirectionalLight", CreateObject0x00578060);

// GLOBAL: KNIGHTRIDER 0x006595b8
// g_unk0x006595b8
int g_unk0x006595b8 = RegisterLoader0x0059a580("NiDitherProperty", CreateObject0x00578560);

// GLOBAL: KNIGHTRIDER 0x00659518
// g_unk0x00659518
int g_unk0x00659518 = RegisterLoader0x0059a580("NiSwitchNode", CreateObject0x0059cb40);

// GLOBAL: KNIGHTRIDER 0x006595e0
// g_unk0x006595e0
int g_unk0x006595e0 = RegisterLoader0x0059a580("NiFltAnimationNode", CreateObject0x0057a530);

// GLOBAL: KNIGHTRIDER 0x006595c4
// g_unk0x006595c4
int g_unk0x006595c4 = RegisterLoader0x0059a580("NiFogProperty", CreateObject0x0057ac30);

// GLOBAL: KNIGHTRIDER 0x00659524
// g_unk0x00659524
int g_unk0x00659524 = RegisterLoader0x0059a580("NiSkinPartition", CreateObject0x00595f20);

// GLOBAL: KNIGHTRIDER 0x006594f4
// g_unk0x006594f4
int g_unk0x006594f4 = RegisterLoader0x0059a580("NiSkinData", CreateObject0x00594450);

// GLOBAL: KNIGHTRIDER 0x006595bc
// g_unk0x006595bc
int g_unk0x006595bc = RegisterLoader0x0059a580("NiSkinInstance", CreateObject0x00595190);

// GLOBAL: KNIGHTRIDER 0x0065961c
// g_unk0x0065961c
int g_unk0x0065961c = RegisterLoader0x0059a580("NiLinesData", CreateObject0x0057e870);

// GLOBAL: KNIGHTRIDER 0x006595d8
// g_unk0x006595d8
int g_unk0x006595d8 = RegisterLoader0x0059a580("NiLines", CreateObject0x0057e4e0);

// GLOBAL: KNIGHTRIDER 0x006595d4
// g_unk0x006595d4
int g_unk0x006595d4 = RegisterLoader0x0059a580("NiLODNode", CreateObject0x0057f4d0);

// GLOBAL: KNIGHTRIDER 0x00659588
// g_unk0x00659588
int g_unk0x00659588 = RegisterLoader0x0059a580("NiMaterialProperty", CreateObject0x0057feb0);

// GLOBAL: KNIGHTRIDER 0x00659554
// g_unk0x00659554
int g_unk0x00659554 = RegisterLoader0x0059a580("NiPointLight", CreateObject0x0058f680);

// GLOBAL: KNIGHTRIDER 0x00659590
// g_unk0x00659590
int g_unk0x00659590 = RegisterLoader0x0059a580("NiRendererSpecificProperty", CreateObject0x00591590);

// GLOBAL: KNIGHTRIDER 0x00659528
// g_unk0x00659528
int g_unk0x00659528 = RegisterLoader0x0059a580("NiShadeProperty", CreateObject0x00593fe0);

// GLOBAL: KNIGHTRIDER 0x00659570
// g_unk0x00659570
int g_unk0x00659570 = RegisterLoader0x0059a580("NiSortAdjustNode", CreateObject0x00596670);

// GLOBAL: KNIGHTRIDER 0x00659520
// g_unk0x00659520
int g_unk0x00659520 = RegisterLoader0x0059a580("NiSourceTexture", CreateObject0x00597190);

// GLOBAL: KNIGHTRIDER 0x0065960c
// g_unk0x0065960c
int g_unk0x0065960c = RegisterLoader0x0059a580("NiSpecularProperty", CreateObject0x00597ea0);

// GLOBAL: KNIGHTRIDER 0x006594f8
// g_unk0x006594f8
int g_unk0x006594f8 = RegisterLoader0x0059a580("NiSpotLight", CreateObject0x00598450);

// GLOBAL: KNIGHTRIDER 0x00659564
// g_unk0x00659564
int g_unk0x00659564 = RegisterLoader0x0059a580("NiStencilProperty", CreateObject0x00598cf0);

// GLOBAL: KNIGHTRIDER 0x006595a0
// g_unk0x006595a0
int g_unk0x006595a0 = RegisterLoader0x0059a580("NiStringExtraData", CreateObject0x0059b470);

// GLOBAL: KNIGHTRIDER 0x006595ec
// g_unk0x006595ec
int g_unk0x006595ec = RegisterLoader0x0059a580("NiTextureEffect", CreateObject0x0059e850);

// GLOBAL: KNIGHTRIDER 0x00659608
// g_unk0x00659608
int g_unk0x00659608 = RegisterLoader0x0059a580("NiTrianglesData", CreateObject0x005a3440);

// GLOBAL: KNIGHTRIDER 0x00659544
// g_unk0x00659544
int g_unk0x00659544 = RegisterLoader0x0059a580("NiTriangles", CreateObject0x005a2f40);

// GLOBAL: KNIGHTRIDER 0x00659610
// g_unk0x00659610
int g_unk0x00659610 = RegisterLoader0x0059a580("NiTriShapeData", CreateObject0x005adbd0);

// GLOBAL: KNIGHTRIDER 0x00659624
// g_unk0x00659624
int g_unk0x00659624 = RegisterLoader0x0059a580("NiTriShape", CreateObject0x005ad680);

// GLOBAL: KNIGHTRIDER 0x00659618
// g_unk0x00659618
int g_unk0x00659618 = RegisterLoader0x0059a580("NiTriShapeDynamicData", CreateObject0x005ae2b0);
