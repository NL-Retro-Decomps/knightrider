// The windows under the menu forms. The class names are the game's (from its RTTI), the other names are ours.

#ifndef RACE_MENU_WINDOW_BASE_H
#define RACE_MENU_WINDOW_BASE_H

class CDaviMenuControlField;

class CDaviMenuWindow {
public:
    virtual ~CDaviMenuWindow();

public:
    void* Unk0x00419550();
};

// VTABLE: KNIGHTRIDER 0x0061596c
class CRaceMenuWindowBase : public CDaviMenuWindow {
public:
    virtual ~CRaceMenuWindowBase();
    void Unk0x004a5bf0(CDaviMenuControlField* p_field);
};

#endif
