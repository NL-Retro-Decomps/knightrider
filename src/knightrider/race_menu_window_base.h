// The windows under the menu forms. The class names are the game's (from its RTTI), the other names are ours.

#ifndef RACE_MENU_WINDOW_BASE_H
#define RACE_MENU_WINDOW_BASE_H

class CDaviMenuControlField;

class CDaviMenuWindow {
public:
    virtual ~CDaviMenuWindow();

public:
    CDaviMenuWindow();
    CDaviMenuWindow(void* p_unk, void* p_type); // at 0x004a5480
    void* Unk0x00419550();
    void Unk0x004a5bf0(CDaviMenuControlField* p_field);
};

// VTABLE: KNIGHTRIDER 0x0061596c
class CRaceMenuWindowBase : public CDaviMenuWindow {
public:
    virtual ~CRaceMenuWindowBase();
};

#endif
