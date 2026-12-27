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

// LIBRARY: KNIGHTRIDER 0x00582fb0
// CreateObject0x00582fb0

// LIBRARY: KNIGHTRIDER 0x0058cef0
// CreateObject0x0058cef0

// LIBRARY: KNIGHTRIDER 0x0058dd00
// CreateObject0x0058dd00

// LIBRARY: KNIGHTRIDER 0x00591e10
// CreateObject0x00591e10

// LIBRARY: KNIGHTRIDER 0x00592ca0
// CreateObject0x00592ca0

// LIBRARY: KNIGHTRIDER 0x00594450
// CreateObject0x00594450

// LIBRARY: KNIGHTRIDER 0x00595f20
// CreateObject0x00595f20

// LIBRARY: KNIGHTRIDER 0x0059cb40
// CreateObject0x0059cb40

// LIBRARY: KNIGHTRIDER 0x0059fc80
// CreateObject0x0059fc80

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

extern "C" void CreateObject0x00582fb0()
{
    g_registerSink = 12;
}

extern "C" void CreateObject0x0058cef0()
{
    g_registerSink = 13;
}

extern "C" void CreateObject0x0058dd00()
{
    g_registerSink = 14;
}

extern "C" void CreateObject0x00591e10()
{
    g_registerSink = 15;
}

extern "C" void CreateObject0x00592ca0()
{
    g_registerSink = 16;
}

extern "C" void CreateObject0x00594450()
{
    g_registerSink = 17;
}

extern "C" void CreateObject0x00595f20()
{
    g_registerSink = 18;
}

extern "C" void CreateObject0x0059cb40()
{
    g_registerSink = 19;
}

extern "C" void CreateObject0x0059fc80()
{
    g_registerSink = 20;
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
