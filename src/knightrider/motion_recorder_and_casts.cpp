// Three methods of the recorder of a vehicle's motion, two questions of what class an object is, two forwards and
// the text of a vector. CVehicleMotionRecorder, CDaviGameObject and CAICheapTrafficVehicle are the game's names
// (from its RTTI); members and method names are ours.

#include "davi_string.h"

#pragma auto_inline(off)

class CUnk0x00439800 {
public:
    void Unk0x00439800();
};

class CUnk0x004397f0 {
public:
    void Unk0x004397f0();
};

class CVehicleMotionBuffer {
public:
    void Unk0x00439b70();
    void Unk0x00439ce0(const DaviString& p_name); // file_stream_steps.cpp
    void Unk0x00439d80(const DaviString& p_name); // file_stream_steps.cpp
};

class CVehicleMotionRecorder {
public:
    void Unk0x00439440();
    void Unk0x00439810(const DaviString& p_name);
    void Unk0x00439830(const DaviString& p_name);

    int m_unk0x00;
    bool m_recording; // 0x04
    bool m_playing;   // 0x05
    char m_unk0x06[2];
    CVehicleMotionBuffer m_buffer; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00439440
void CVehicleMotionRecorder::Unk0x00439440()
{
    if (m_recording) {
        reinterpret_cast<CUnk0x00439800*>(this)->Unk0x00439800();
    }
    if (m_playing) {
        reinterpret_cast<CUnk0x004397f0*>(this)->Unk0x004397f0();
    }
    m_buffer.Unk0x00439b70();
}

// FUNCTION: KNIGHTRIDER 0x00439810
void CVehicleMotionRecorder::Unk0x00439810(const DaviString& p_name)
{
    Unk0x00439440();
    m_buffer.Unk0x00439d80(p_name);
}

// FUNCTION: KNIGHTRIDER 0x00439830
void CVehicleMotionRecorder::Unk0x00439830(const DaviString& p_name)
{
    m_buffer.Unk0x00439ce0(p_name);
    Unk0x00439440();
}

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CAICheapTrafficVehicle : public CDaviGameObject {};

// GLOBAL: KNIGHTRIDER 0x00634880
// ??_R0?AVCAICheapTrafficVehicle@@@8

class CUnkTrafficQuestion {
public:
    bool Unk0x00422880(CDaviGameObject* p_object);
};

// FUNCTION: KNIGHTRIDER 0x00422880
bool CUnkTrafficQuestion::Unk0x00422880(CDaviGameObject* p_object)
{
    return dynamic_cast<CAICheapTrafficVehicle*>(p_object) != 0;
}

// FUNCTION: KNIGHTRIDER 0x00430400
bool Unk0x00430400(CDaviGameObject* p_object)
{
    return dynamic_cast<CAICheapTrafficVehicle*>(p_object) != 0;
}

struct CUnkScreenPart;

class CUnkForwardedTo {
public:
    // frame_graph_picture.cpp
    void Unk0x00483110(const CUnkScreenPart* p_part, float p_limit, int p_height, int p_goal);
};

class CUnkForwarder {
public:
    void Unk0x004840c0(int p_unk0, int p_unk1, int p_unk2, int p_unk3);

    char m_unk0x00[0x184];
    CUnkForwardedTo* m_target; // 0x184
};

// FUNCTION: KNIGHTRIDER 0x004840c0
void CUnkForwarder::Unk0x004840c0(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
{
    if (m_target) {
        m_target->Unk0x00483110(
            reinterpret_cast<const CUnkScreenPart*>(p_unk0), reinterpret_cast<const float&>(p_unk1), p_unk2, p_unk3);
    }
}

class CDaviNiApplication {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void Unk0xb4();
    virtual void Unk0xb8();

    void Unk0x0047f550();
    void Unk0x00484380();
};

// FUNCTION: KNIGHTRIDER 0x00484380
void CDaviNiApplication::Unk0x00484380()
{
    Unk0x0047f550();
    Unk0xb4();
    Unk0xb8();
}

struct CUnkTextVector {
    float x;
    float y;
    float z;
};

// FUNCTION: KNIGHTRIDER 0x0048b9f0
DaviString Unk0x0048b9f0(const CUnkTextVector& p_vector, int p_precision)
{
    return DaviString::Format("%.*f, %.*f, %.*f", p_precision, p_vector.x, p_precision, p_vector.y, p_precision,
                              p_vector.z);
}

// FUNCTION: KNIGHTRIDER 0x0048de70
DaviString Unk0x0048de70(const CUnkTextVector& p_vector)
{
    return DaviString::Format("[ %.*f, %.*f, %.*f ]", 2, p_vector.x, 2, p_vector.y, 2, p_vector.z);
}
