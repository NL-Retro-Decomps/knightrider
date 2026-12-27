// Globals that are built before main from a class name and the address of another global. The class of
// these objects and the names of the variables are ours.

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

// GLOBAL: KNIGHTRIDER 0x0065a8e8
// g_unk0x0065a8e8
int g_unk0x0065a8e8;

// GLOBAL: KNIGHTRIDER 0x0065aaa0
// g_unk0x0065aaa0
int g_unk0x0065aaa0;

extern CUnk0x0051e0a0 g_unk0x0065a898;
extern CUnk0x0051e0a0 g_unk0x0065a8a8;
extern CUnk0x0051e0a0 g_unk0x0065a8d8;
extern CUnk0x0051e0a0 g_unk0x0065a930;
extern CUnk0x0051e0a0 g_unk0x0065a998;
extern CUnk0x0051e0a0 g_unk0x0065aa00;
extern CUnk0x0051e0a0 g_unk0x0065aa20;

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
