// Menu functions that ask what class an object is of: three properties that hand a picture on to their control,
// and three getters that keep what a cast gave. The class names in the casts are the game's (from its RTTI);
// what is declared of the classes, and all other names, are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

// GLOBAL: KNIGHTRIDER 0x006395c8
// ??_R0?AVCDaviMenuControlEdit@@@8

// GLOBAL: KNIGHTRIDER 0x00639ee8
// ??_R0?AVCDaviMenuControlSlider@@@8

// GLOBAL: KNIGHTRIDER 0x00633b48
// ??_R0?AVCDaviMenuWindow@@@8

// GLOBAL: KNIGHTRIDER 0x00642978
// ??_R0?AVCRaceMenuRequester@@@8

// GLOBAL: KNIGHTRIDER 0x006324a0
// ??_R0?AVCVehicleDriver@@@8

// GLOBAL: KNIGHTRIDER 0x006324c0
// ??_R0?AVCHumanVehicleDriver@@@8

// An engine object, counted in its own way: it goes when the last pointer goes.
class CUnkEngineObject {
public:
    virtual ~CUnkEngineObject();

    int m_refs; // 0x04
};

class CUnkEnginePointer {
public:
    CUnkEnginePointer(const CUnkEnginePointer& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    CUnkEnginePointer& operator=(const CUnkEnginePointer& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->m_refs++;
        }
        if (m_object && --m_object->m_refs == 0) {
            delete m_object;
        }
        m_object = p_other.m_object;
        return *this;
    }
    ~CUnkEnginePointer()
    {
        if (m_object && --m_object->m_refs == 0) {
            delete m_object;
        }
    }

    CUnkEngineObject* m_object; // 0x00
};

class CUnkPictureHolder {
public:
    void Unk0x00493920(CUnkEnginePointer p_picture);

    char m_unk0x00[0x08];
    CUnkEnginePointer m_picture; // 0x08
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00493920
void CUnkPictureHolder::Unk0x00493920(CUnkEnginePointer p_picture)
{
    m_picture = p_picture;
}
#pragma auto_inline(on)

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10();
};

class CDaviMenuControl {
public:
    virtual ~CDaviMenuControl();

    char m_unk0x04[0x3cc - 0x04];
    CUnk0x004a6b10 m_unk0x3cc; // 0x3cc
};

class CDaviMenuControlCarouselSimple : public CDaviMenuControl {};
class CDaviMenuControlEdit : public CDaviMenuControl {};
class CDaviMenuControlSlider : public CDaviMenuControl {};

class CDaviMenuPropertyCarousel {
public:
    bool Unk0x004938c0(CUnkEnginePointer p_picture);

    char m_unk0x00[0x8];
    CDaviMenuControl* m_control; // 0x08
    CDaviMenuControl* Control() const { return m_control; }
};

class CDaviMenuPropertyEdit {
public:
    bool Unk0x00496310(CUnkEnginePointer p_picture);

    char m_unk0x00[0x8];
    CDaviMenuControl* m_control; // 0x08
    CDaviMenuControl* Control() const { return m_control; }
};

class CDaviMenuPropertySliderThumb {
public:
    bool Unk0x0049cae0(CUnkEnginePointer p_picture);

    char m_unk0x00[0x8];
    CDaviMenuControl* m_control; // 0x08
    CDaviMenuControl* Control() const { return m_control; }
};

// FUNCTION: KNIGHTRIDER 0x004938c0
bool CDaviMenuPropertyCarousel::Unk0x004938c0(CUnkEnginePointer p_picture)
{
    CDaviMenuControlCarouselSimple* control = dynamic_cast<CDaviMenuControlCarouselSimple*>(Control());
    if (control) {
        reinterpret_cast<CUnkPictureHolder*>(control->m_unk0x3cc.Unk0x004a6b10())->Unk0x00493920(p_picture);
    }
    return true;
}

// FUNCTION: KNIGHTRIDER 0x00496310
bool CDaviMenuPropertyEdit::Unk0x00496310(CUnkEnginePointer p_picture)
{
    CDaviMenuControlEdit* control = dynamic_cast<CDaviMenuControlEdit*>(Control());
    if (control) {
        reinterpret_cast<CUnkPictureHolder*>(control->m_unk0x3cc.Unk0x004a6b10())->Unk0x00493920(p_picture);
    }
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0049cae0
bool CDaviMenuPropertySliderThumb::Unk0x0049cae0(CUnkEnginePointer p_picture)
{
    CDaviMenuControlSlider* control = dynamic_cast<CDaviMenuControlSlider*>(Control());
    if (control) {
        reinterpret_cast<CUnkPictureHolder*>(control->m_unk0x3cc.Unk0x004a6b10())->Unk0x00493920(p_picture);
    }
    return true;
}

class CUnkMenuObject : public CDaviRC {};

class CUnkMenuNode {
public:
    CUnkMenuNode* Unk0x004a5340(void* p_unk, CUnkMenuObject* p_object);
};

class CDaviMenuWindow {
public:
    virtual ~CDaviMenuWindow();
};

class CRaceMenuRequester {
public:
    virtual ~CRaceMenuRequester();
};

class CRaceMenuWindow {
public:
    virtual ~CRaceMenuWindow();
};

class CUnkWindowSettings {
public:
    int m_unk0x00;
    CDaviRCPtr<CUnkMenuObject> m_unk0x04; // 0x04
};

class CUnkRequesterOpener : public CUnkMenuNode {
public:
    CRaceMenuRequester* Unk0x0051c8c0(void* p_unk);

    char m_unk0x00[0x34];
    CUnkWindowSettings* m_unk0x34; // 0x34
    char m_unk0x38[0x44 - 0x38];
    CRaceMenuRequester* m_unk0x44; // 0x44
};

class CUnkWindowOpener : public CUnkMenuNode {
public:
    CRaceMenuWindow* Unk0x0051dcc0(void* p_unk);

    char m_unk0x00[0x34];
    CUnkWindowSettings* m_unk0x34; // 0x34
    char m_unk0x38[0x44 - 0x38];
    CRaceMenuWindow* m_unk0x44; // 0x44
};

// FUNCTION: KNIGHTRIDER 0x0051c8c0
CRaceMenuRequester* CUnkRequesterOpener::Unk0x0051c8c0(void* p_unk)
{
    if (!m_unk0x44) {
        CDaviRCPtr<CUnkMenuObject> object = m_unk0x34->m_unk0x04;
        m_unk0x44 = dynamic_cast<CRaceMenuRequester*>(
            reinterpret_cast<CDaviMenuWindow*>(Unk0x004a5340(p_unk, object.Get())));
    }
    return m_unk0x44;
}

// FUNCTION: KNIGHTRIDER 0x0051dcc0
CRaceMenuWindow* CUnkWindowOpener::Unk0x0051dcc0(void* p_unk)
{
    if (!m_unk0x44) {
        CDaviRCPtr<CUnkMenuObject> object = m_unk0x34->m_unk0x04;
        m_unk0x44 = dynamic_cast<CRaceMenuWindow*>(
            reinterpret_cast<CDaviMenuWindow*>(Unk0x004a5340(p_unk, object.Get())));
    }
    return m_unk0x44;
}

class CVehicle {
public:
    virtual ~CVehicle();
};

class CKittVehicle : public CVehicle {};

class CVehicleDriver {
public:
    virtual ~CVehicleDriver();
};

class CUnkDriverState {
public:
    char m_unk0x00[0x8];
    CVehicle* m_unk0x08; // 0x08
};

class CHumanVehicleDriver : public CVehicleDriver {
public:
    char m_unk0x04[0xdc - 0x04];
    CUnkDriverState* m_unk0xdc; // 0xdc
};

// A pointer that empties when its object goes: the proxy has the object.
class CUnkDriverProxy {
public:
    char m_unk0x00[0x8];
    CVehicleDriver* m_object; // 0x08
};

class CUnkDriverPointer {
public:
    CVehicleDriver* Get() const { return !m_proxy ? 0 : m_proxy->m_object; }

    CUnkDriverProxy* m_proxy; // 0x00
};

class CUnkPlayerHolder {
public:
    char m_unk0x00[0x8c];
    CUnkDriverPointer* m_unk0x8c; // 0x8c
};

class CUnkGameRoot {
public:
    char m_unk0x00[0xc];
    CUnkPlayerHolder* m_unk0x0c; // 0x0c
};

class CUnkKittFinder {
public:
    CKittVehicle* Unk0x0041d890(CUnkGameRoot* p_root);

    char m_unk0x00[0x1c];
    CKittVehicle* m_unk0x1c; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x0041d890
CKittVehicle* CUnkKittFinder::Unk0x0041d890(CUnkGameRoot* p_root)
{
    if (!m_unk0x1c) {
        CHumanVehicleDriver* driver = dynamic_cast<CHumanVehicleDriver*>(p_root->m_unk0x0c->m_unk0x8c->Get());
        m_unk0x1c = dynamic_cast<CKittVehicle*>(driver->m_unk0xdc->m_unk0x08);
    }
    return m_unk0x1c;
}
