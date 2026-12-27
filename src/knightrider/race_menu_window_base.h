// The windows under the menu forms. The class names are the game's (from its RTTI), the other names are ours.

#ifndef RACE_MENU_WINDOW_BASE_H
#define RACE_MENU_WINDOW_BASE_H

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
};

#endif
