// Methods that only hand their argument to another method of the same object. The class names are the
// game's (from its RTTI). The other names and the types are ours, and so are the CUnk classes that stand
// for whoever has the method that is called.

class CUnk0x00472480 {
public:
    void* Unk0x00472480(void* p_unk);
};

class CUnk0x005029a0 {
public:
    void Unk0x005029a0(void* p_unk); // wheel_torque_split.cpp
};

class CUnk0x00527700 {
public:
    void* Unk0x00527700(void* p_unk);
    void* Unk0x0051e610(void* p_unk);
};

class CUnkVehicleContact;

class CDaviGameObjectPlayerTrigger {
public:
    bool Unk0x0052eab0(CUnkVehicleContact* p_contact);
};

class CUnk0x0053df70 {
public:
    void* Unk0x0053df70(void* p_unk);
};

class CUnk0x0053e670 {
public:
    void* Unk0x0053e670(void* p_unk);
};

class CUnk0x00552d20 {
public:
    void* Unk0x00552d20(void* p_unk);
};

class CUnk0x00552e00 {
public:
    void* Unk0x00552e00(void* p_unk);
};

class CDefaultDriveSystemStrategy : public CUnk0x005029a0 {
public:
    void Unk0x00502970(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00502970
void CDefaultDriveSystemStrategy::Unk0x00502970(void* p_unk)
{
    Unk0x005029a0(p_unk);
}

class CAIVehicleDriverOpponent : public CUnk0x00527700 {
public:
    void* Unk0x00527710(void* p_unk);
};

#pragma auto_inline(off)

struct CUnkDriverStep;

class CAIVehicleDriver {
public:
    void Unk0x0051a5a0(const CUnkDriverStep* p_step); // ai_braking_timer.cpp
};

class CUnk0x0051e670 {
public:
    int Unk0x0051e670(); // trivial_methods.cpp
};

class CUnkCheapStep {
public:
    virtual void V0();
    virtual void* V1(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0051e610
void* CUnk0x00527700::Unk0x0051e610(void* p_unk)
{
    reinterpret_cast<CAIVehicleDriver*>(this)->Unk0x0051a5a0(static_cast<const CUnkDriverStep*>(p_unk));
    return reinterpret_cast<CUnkCheapStep*>(reinterpret_cast<CUnk0x0051e670*>(this)->Unk0x0051e670())->V1(p_unk);
}

// FUNCTION: KNIGHTRIDER 0x00527700
void* CUnk0x00527700::Unk0x00527700(void* p_unk)
{
    return Unk0x0051e610(p_unk);
}

#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00527710
void* CAIVehicleDriverOpponent::Unk0x00527710(void* p_unk)
{
    return Unk0x00527700(p_unk);
}

class CDaviGameObjectDestinationTriggerType : public CUnk0x00472480 {
public:
    void* Unk0x0052ebc0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0052ebc0
void* CDaviGameObjectDestinationTriggerType::Unk0x0052ebc0(void* p_unk)
{
    return Unk0x00472480(p_unk);
}

class CDaviGameObjectDestinationTrigger : public CDaviGameObjectPlayerTrigger {
public:
    bool Unk0x0052ed60(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0052ed60
bool CDaviGameObjectDestinationTrigger::Unk0x0052ed60(void* p_unk)
{
    return Unk0x0052eab0(static_cast<CUnkVehicleContact*>(p_unk));
}
