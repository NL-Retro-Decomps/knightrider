// The update of a pop-up marker. CGOPopUpMarker is the game's name (from its RTTI); the rest is ours.

#include "davi_string.h"
#include "davi_setting.h"

struct CUnkCopyEvent;

class CUnk0x004259f0 {
public:
    void Unk0x004259f0(CUnkCopyEvent* p_event); // copy_methods.cpp
};

class CUnkNearnessTest {
public:
    void Unk0x00425a90(int p_unused); // list_takes_and_removes.cpp
    void Unk0x00425b80(int p_unused);
};

class CAppGameObjectDedicated {
public:
    void Unk0x004b7b40(bool p_value); // small_defaults.cpp
};

class CUnkMarkerPicture {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(float p_part, int p_unk);
};

class CUnkMarkerUpdate {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c(const float* p_time);
    virtual bool V40();

    CUnkMarkerPicture* Picture() const { return m_hasPicture ? m_picture : 0; }

    void Unk0x00425920(const float* p_time);

    char m_unk0x04[0x94 - 0x04];
    bool m_hasPicture; // 0x94
    char m_unk0x95[3];
    CUnkMarkerPicture* m_picture; // 0x98
    char m_unk0x9c[0xc4 - 0x9c];
    char m_shown; // 0xc4
    char m_unk0xc5[0xcc - 0xc5];
    int m_kind; // 0xcc
    char m_unk0xd0[0xe4 - 0xd0];
    bool m_blinks; // 0xe4
};

// FUNCTION: KNIGHTRIDER 0x00425920
void CUnkMarkerUpdate::Unk0x00425920(const float* p_time)
{
    if (m_shown == 1) {
        V3c(p_time);
    }
    switch (m_kind) {
    case 0:
        reinterpret_cast<CUnk0x004259f0*>(this)->Unk0x004259f0(
            reinterpret_cast<CUnkCopyEvent*>(const_cast<float*>(p_time)));
        break;
    case 1:
        reinterpret_cast<CUnkNearnessTest*>(this)->Unk0x00425a90(reinterpret_cast<int>(p_time));
        break;
    case 2:
        reinterpret_cast<CUnkNearnessTest*>(this)->Unk0x00425b80(reinterpret_cast<int>(p_time));
        break;
    case 3:
        reinterpret_cast<CDaviSettingInfo*>(this)->Unk0x004b9a60(*reinterpret_cast<const DaviString*>(p_time));
        break;
    }
    reinterpret_cast<CAppGameObjectDedicated*>(this)->Unk0x004b7b40(V40());
    if (m_blinks) {
        float part = *p_time;
        part -= static_cast<int>(*p_time);
        Picture()->V60(part, 1);
    }
}
