// The name of a change from one window to another. The names are ours.

#include "davi_string.h"

class CUnkChangingWindow {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual DaviString Unk0x44(int p_next);

    DaviString Unk0x004920c0();
};

// FUNCTION: KNIGHTRIDER 0x004920c0
DaviString CUnkChangingWindow::Unk0x004920c0()
{
    DaviString name = Unk0x44(0) + "_TO_" + Unk0x44(1);
    return name;
}
