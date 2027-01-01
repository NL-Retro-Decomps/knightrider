// Small methods that pass a call on, set a member or two, or answer with a constant. The class names that come from
// the program's type information are the game's; the CUnk names and all names of methods and members are ours.
// The classes that own the methods called here are declared in the files named next to them.

#include <stdlib.h>

#include "davi_rc.h"
#include "davi_string.h"
#include "ini_file_io.h"

class CUnkHeardThing {
public:
    void Unk0x005711b0(int p_sound); // leaf_methods_three.cpp
};

class CUnk0x0056f730 {
public:
    void Unk0x0056f730(); // leaf_methods_three.cpp
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // trivial_methods.cpp
};

class CUnkIndexOwner {
public:
    int Unk0x00481980(); // index_file_writing.cpp
};

class CUnkTwoRows {
public:
    void Unk0x004c67f0(); // dial_engine_and_clear.cpp
};

class CUnkBodyUser {
public:
    void Unk0x004cc770(); // leaf_methods_three.cpp
};

class CUnkDirectionReader {
public:
    void Unk0x004d1920(); // sibling_shapes.cpp
};

class CUnkWheelRotation {
public:
    void Unk0x004d1980(); // rotation_results.cpp
};

class CUnkVolume {
public:
    bool Unk0x004d34a0(); // tiny_methods2.cpp
};

class CUnkNamedStream {
public:
    void Unk0x004d8ea0(); // sound_stream_names.cpp
};

class CUnkResettable {
public:
    void Unk0x004f1f60(); // small_vectors.cpp
};

class CUnk0x0042a7e0 {
public:
    void Unk0x0042a7e0(); // vehicle_factors.cpp
};

class CUnkMuted {
public:
    void Unk0x00503080(bool p_on); // leaf_methods_three.cpp
};

class CUnk0x0051e670 {
public:
    int Unk0x0051e670(); // trivial_methods.cpp
};

class CUnk0x0052ac20 {
public:
    void Unk0x0052ac20(int p_index); // small_methods2.cpp
};

class CLeaf0x00530aa0 {
public:
    void Unk0x00530aa0(); // leaf_getters_100b.cpp
};

class CUnk0x0051da00 {
public:
    void Unk0x0051da00(); // small_methods2.cpp
};

class CUnkKeyedForm {
public:
    void Unk0x0053ea30(); // key_feedback_and_index.cpp
};

class CFormDebriefMission {
public:
    bool Unk0x0053e340(); // form_windows.cpp
};

class CUnk0x0054a400 {
public:
    void Unk0x0054a400(); // form_windows.cpp
};

class CUnkVolumeForm {
public:
    void Unk0x0054bbf0(); // volume_form.cpp
};

double Unk0x004e15a0(); // physics_and_race_steps.cpp
int Unk0x004814a0(int p_slot); // save_file_sizes.cpp

// The function is private where it is defined (form_windows.cpp), and that is part of its linker name.
class CFormDifficulty {
    friend class CFormOptionsSound;

    bool Unk0x0053e320();
};

class CAppCameraPropertyStaticKnightVision {
public:
    void Unk0x00405720(int p_unk);

    char m_unk0x00[0x20];
    CUnkHeardThing* m_thing; // 0x20
    int m_sound; // 0x24
};

// FUNCTION: KNIGHTRIDER 0x00405720
void CAppCameraPropertyStaticKnightVision::Unk0x00405720(int p_unk)
{
    m_thing->Unk0x005711b0(m_sound);
}

class CUnkNamePlayer {
public:
    void Unk0x00415120(int p_first, int p_second); // leaf_methods_three.cpp
};

int Unk0x00484500(); // trivial_methods.cpp

class CUnkFixedName {
public:
    void Unk0x004151b0();
};

// FUNCTION: KNIGHTRIDER 0x004151b0
void CUnkFixedName::Unk0x004151b0()
{
    reinterpret_cast<CUnkNamePlayer*>(this)->Unk0x00415120(5, 0);
}

class CUnkStateScreen {
public:
    void Unk0x00415180();
};

// FUNCTION: KNIGHTRIDER 0x00415180
void CUnkStateScreen::Unk0x00415180()
{
    char* place = *reinterpret_cast<char**>(reinterpret_cast<char*>(Unk0x00484500()) + 0x3ac) + 0xcc;
    reinterpret_cast<CUnkNamePlayer*>(this)->Unk0x00415120(*reinterpret_cast<int*>(place + 0xb8), *reinterpret_cast<int*>(place + 0xc0));
}

struct CUnkKeyedText {
    int m_unk0x00[2];
};

struct CUnkEmptyRow {
    CUnkKeyedText* m_items; // 0x00
};

class CUnkLazyRow {
public:
    CUnkEmptyRow* Unk0x004d1ef0(); // leaf_methods_three.cpp
};

class NiDaviPhysicsStreamable {
public:
    CUnkKeyedText* Unk0x004d2020(int p_index) const;
};

// FUNCTION: KNIGHTRIDER 0x004d2020
CUnkKeyedText* NiDaviPhysicsStreamable::Unk0x004d2020(int p_index) const
{
    return &reinterpret_cast<CUnkLazyRow*>(const_cast<NiDaviPhysicsStreamable*>(this))->Unk0x004d1ef0()->m_items[p_index];
}

class CUnkTwoFlags {
public:
    CUnkTwoFlags();

    char m_unk0x00;
    bool m_first;  // 0x01
    bool m_second; // 0x02
};

// FUNCTION: KNIGHTRIDER 0x00432320
CUnkTwoFlags::CUnkTwoFlags()
{
    m_first = true;
    m_second = false;
}

class CUnkSteered {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
};

#pragma auto_inline(off)

class CUnkSteeredHolder {
public:
    void Unk0x00433070();

    char m_unk0x00[0xbc];
    CUnkSteered* m_steered; // 0xbc
};

// FUNCTION: KNIGHTRIDER 0x00433070
void CUnkSteeredHolder::Unk0x00433070()
{
    if (m_steered) {
        m_steered->Unk0x08();
    }
}

#pragma auto_inline(on)

class CKRVehicleController {
public:
    void Unk0x00432e40();
};

// FUNCTION: KNIGHTRIDER 0x00432e40
void CKRVehicleController::Unk0x00432e40()
{
    reinterpret_cast<CUnkSteeredHolder*>(reinterpret_cast<CUnk0x00530cd0*>(this)->Unk0x00530cd0())->Unk0x00433070();
}

class CAppCameraPropertyStaticFadeOut {
public:
    void Unk0x00438f80(int p_unk0, int p_unk1);

    char m_unk0x00[0x0c];
    CUnk0x0056f730* m_effect; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00438f80
void CAppCameraPropertyStaticFadeOut::Unk0x00438f80(int p_unk0, int p_unk1)
{
    m_effect->Unk0x0056f730();
}

class CUnkSaveIndex {
public:
    ~CUnkSaveIndex();
};

// FUNCTION: KNIGHTRIDER 0x00481970
CUnkSaveIndex::~CUnkSaveIndex()
{
    reinterpret_cast<CUnkIndexOwner*>(this)->Unk0x00481980();
}

class CUnkSwitchedEffect {
public:
    void Unk0x0048b330();

    char m_unk0x00[0x20];
    CUnk0x0056f730* m_effect; // 0x20
    bool m_on; // 0x24
};

// FUNCTION: KNIGHTRIDER 0x0048b330
void CUnkSwitchedEffect::Unk0x0048b330()
{
    if (m_on) {
        m_effect->Unk0x0056f730();
    }
}

struct CUnkJoinedRow;

void* Unk0x0048eb50(CUnkJoinedRow* p_row, int p_value); // scene_shape_joining.cpp: makes one shape of a row of them

// Gives the new shape: the caller keeps it as a counted pointer (0x00607dfe).
// FUNCTION: KNIGHTRIDER 0x0048eb40
void* Unk0x0048eb40(void* p_unk)
{
    return Unk0x0048eb50(static_cast<CUnkJoinedRow*>(p_unk), -2);
}

class CUnkShownControl {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94(bool p_on);
};

class CDaviMenuControlInteractive {
public:
    bool Unk0x0049a040(int p_unk0, int p_unk1, int p_unk2);
};

// FUNCTION: KNIGHTRIDER 0x0049a040
bool CDaviMenuControlInteractive::Unk0x0049a040(int p_unk0, int p_unk1, int p_unk2)
{
    reinterpret_cast<CUnkShownControl*>(this)->Unk0x94(true);
    return true;
}

class CUnkTextProperty {
public:
    bool Unk0x004a7a00(DaviString p_text);
};

// FUNCTION: KNIGHTRIDER 0x004a7a00
bool CUnkTextProperty::Unk0x004a7a00(DaviString p_text)
{
    return true;
}

class CUnk0x005793e0 {
public:
    void Unk0x005793e0(int p_unk);
};

class CUnkLinkedNode {
public:
    void Unk0x004a9a70(int p_unk);

    char m_unk0x00[0x24];
    CUnk0x005793e0* m_node; // 0x24
};

// FUNCTION: KNIGHTRIDER 0x004a9a70
void CUnkLinkedNode::Unk0x004a9a70(int p_unk)
{
    if (m_node) {
        m_node->Unk0x005793e0(p_unk);
    }
}

class CKITTSteeringStrategy {
public:
    void Unk0x0042a7d0();
};

// FUNCTION: KNIGHTRIDER 0x0042a7d0
void CKITTSteeringStrategy::Unk0x0042a7d0()
{
    reinterpret_cast<CUnk0x0042a7e0*>(this)->Unk0x0042a7e0();
}

class CDaviInputDevice {
public:
    void Unk0x004c68a0();
};

// FUNCTION: KNIGHTRIDER 0x004c68a0
void CDaviInputDevice::Unk0x004c68a0()
{
    reinterpret_cast<CUnkTwoRows*>(this)->Unk0x004c67f0();
}

class CPhysicalVehicle {
public:
    void Unk0x004cdaf0();
};

// FUNCTION: KNIGHTRIDER 0x004cdaf0
void CPhysicalVehicle::Unk0x004cdaf0()
{
    reinterpret_cast<CUnkBodyUser*>(this)->Unk0x004cc770();
}

// Private where it is called (ray_cast_wheel_info.cpp), and that is part of its linker name.
class CRayCastWheelInfo {
private:
    void Unk0x004d1900();

    char m_unk0x00[0x10];
    bool m_on; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x004d1900
void CRayCastWheelInfo::Unk0x004d1900()
{
    m_on = true;
    reinterpret_cast<CUnkDirectionReader*>(this)->Unk0x004d1920();
    reinterpret_cast<CUnkWheelRotation*>(this)->Unk0x004d1980();
}

class CSndSource2d {
public:
    bool Unk0x004d37d0();

    char m_unk0x00[0x48];
    void* m_voice; // 0x48
    int m_unk0x4c;
};

// FUNCTION: KNIGHTRIDER 0x004d37d0
bool CSndSource2d::Unk0x004d37d0()
{
    m_voice = 0;
    m_unk0x4c = 0;
    return reinterpret_cast<CUnkVolume*>(this)->Unk0x004d34a0();
}

class CSndSource3d {
public:
    bool Unk0x004d3b00();

    char m_unk0x00[0x48];
    void* m_voice; // 0x48
};

// FUNCTION: KNIGHTRIDER 0x004d3b00
bool CSndSource3d::Unk0x004d3b00()
{
    m_voice = 0;
    return reinterpret_cast<CUnkVolume*>(this)->Unk0x004d34a0();
}

// The third of the four that the sound library reads files through.
// FUNCTION: KNIGHTRIDER 0x004d6b30
void __stdcall Unk0x004d6b30(int p_slot)
{
    Unk0x004814a0(p_slot);
}

class CSoundDef2d {
public:
    void Unk0x004d8fb0();
};

// FUNCTION: KNIGHTRIDER 0x004d8fb0
void CSoundDef2d::Unk0x004d8fb0()
{
    reinterpret_cast<CUnkNamedStream*>(this)->Unk0x004d8ea0();
}

class CDaviClock {
public:
    double Unk0x004de430();
};

// FUNCTION: KNIGHTRIDER 0x004de430
double CDaviClock::Unk0x004de430()
{
    return Unk0x004e15a0();
}

class CUnkDefaultAllocator {
public:
    void Unk0x004de5a0(void* p_memory);
};

// FUNCTION: KNIGHTRIDER 0x004de5a0
void CUnkDefaultAllocator::Unk0x004de5a0(void* p_memory)
{
    free(p_memory);
}

class NiParticleSystemNode {
public:
    void Unk0x004e3340();

    void Unk0x004e32f0(); // deleting_destructors.cpp
};

// FUNCTION: KNIGHTRIDER 0x004e3340
void NiParticleSystemNode::Unk0x004e3340()
{
    Unk0x004e32f0();
}

class CUnkTextSink {
public:
    void Unk0x004e3650(int p_unk, DaviString p_text);
};

// FUNCTION: KNIGHTRIDER 0x004e3650
void CUnkTextSink::Unk0x004e3650(int p_unk, DaviString p_text)
{
}

class CEffectParticleLaunchPadParticle {
public:
    void Unk0x004f1f50();
};

// FUNCTION: KNIGHTRIDER 0x004f1f50
void CEffectParticleLaunchPadParticle::Unk0x004f1f50()
{
    reinterpret_cast<CUnkResettable*>(this)->Unk0x004f1f60();
}

struct CUnkNodeOwner;

class CUnk0x004b7660 {
public:
    void Unk0x004b7660(CUnkNodeOwner* p_owner); // list_member_owner.cpp
};

class CUnkChildFinder {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual CUnk0x004b7660* Unk0x0c(); // vtable+0x0c

    void Unk0x0050a830(CUnkNodeOwner* p_owner);
};

// FUNCTION: KNIGHTRIDER 0x0050a830
void CUnkChildFinder::Unk0x0050a830(CUnkNodeOwner* p_owner)
{
    Unk0x0c()->Unk0x004b7660(p_owner);
}

class CUnkStateReader {
public:
    void Unk0x0050ea20(int p_unk0, int p_unk1);

    void Unk0x0050e680(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0050ea20
void CUnkStateReader::Unk0x0050ea20(int p_unk0, int p_unk1)
{
    Unk0x0050e680(p_unk1);
}

struct CUnkSireneOwner {
    char m_unk0x00[8];
    CUnkMuted* m_sound; // 0x08
};

class CVehicleSireneAdapter {
public:
    void Unk0x00514ba0();
    void Unk0x00514bb0();

    char m_unk0x00[0x1c];
    CUnkSireneOwner* m_owner; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00514ba0
void CVehicleSireneAdapter::Unk0x00514ba0()
{
    m_owner->m_sound->Unk0x00503080(true);
}

// FUNCTION: KNIGHTRIDER 0x00514bb0
void CVehicleSireneAdapter::Unk0x00514bb0()
{
    m_owner->m_sound->Unk0x00503080(false);
}

class CAIGoalComposite;
CAIGoalComposite* Unk0x005194d0(); // small_methods2.cpp

#pragma auto_inline(off)

class CUnkGoalFile {
public:
    void Unk0x00519a60(CAIGoalComposite* p_goal);

    char m_unk0x00[8];
    CAIGoalComposite* m_goal; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00519a60
void CUnkGoalFile::Unk0x00519a60(CAIGoalComposite* p_goal)
{
    reinterpret_cast<CDaviIniFileWriter*>(this)->CDaviIniFileWriter::Close();
    m_goal = p_goal;
}

#pragma auto_inline(on)

class CAIVehicleDriver {
public:
    void Unk0x00519eb0();

    void Unk0x00519fa0(CAIGoalComposite* p_goal);

    char m_unk0x00[0x10c];
    CUnkGoalFile m_file; // 0x10c
};

// FUNCTION: KNIGHTRIDER 0x00519eb0
void CAIVehicleDriver::Unk0x00519eb0()
{
    CAIGoalComposite* goal = Unk0x005194d0();
    Unk0x00519fa0(goal);
    m_file.Unk0x00519a60(goal);
}

class CUnkRaceWindow {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c(int p_unk);
};

class CRaceMenuWindowBase {
public:
    void Unk0x0051df20();
};

// FUNCTION: KNIGHTRIDER 0x0051df20
void CRaceMenuWindowBase::Unk0x0051df20()
{
    reinterpret_cast<CUnkRaceWindow*>(this)->Unk0x8c(0);
}

struct CUnkChain51e070 {
    char m_unk0x00[0x8c];
    int** m_unk0x8c;
};

// FUNCTION: KNIGHTRIDER 0x0051e070
int Unk0x0051e070(CUnkChain51e070* p_unk)
{
    return (*p_unk->m_unk0x8c)[2];
}

class CUnk0x0051e1b0 {
public:
    void Unk0x0051e1b0(int p_unk);
};

class CAppAIVehicleDriver {
public:
    void Unk0x0051e650(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0051e650
void CAppAIVehicleDriver::Unk0x0051e650(int p_unk)
{
    reinterpret_cast<CUnk0x0051e1b0*>(reinterpret_cast<CUnk0x0051e670*>(this)->Unk0x0051e670())->Unk0x0051e1b0(p_unk);
}

// The game's name (from its RTTI). That 0x0051f900 is a member of it is STRONGLY SUPPORTED: it passes its `this` on to
// 0x0051f3f0, and both use the member at 0x38.
class CAICheapTrafficGenerator {
public:
    int Unk0x0051f900(int p_unk0, int p_unk1);

    int Unk0x0051f3f0(int p_unk0, int p_unk1, int p_unk2); // leaf_methods_choices.cpp

    // Ours, and only for the match: through it the member is loaded before the arguments.
    int Count() const { return m_unk0x38; }

    char m_unk0x00[0x38];
    int m_unk0x38; // the number of cars in the row at 0x34, to which 0x0051f3f0 adds
};

// Gives what 0x0051f3f0 gives: its caller 0x00422f50 uses that as the car.
// FUNCTION: KNIGHTRIDER 0x0051f900
int CAICheapTrafficGenerator::Unk0x0051f900(int p_unk0, int p_unk1)
{
    return Unk0x0051f3f0(p_unk0, Count() + 1, p_unk1);
}

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x0052acd0(int p_unk);

    char m_unk0x00[0xf8];
    int m_index; // 0xf8
};

// FUNCTION: KNIGHTRIDER 0x0052acd0
void CDaviGameObjectSPOSimWait::Unk0x0052acd0(int p_unk)
{
    reinterpret_cast<CUnk0x0052ac20*>(this)->Unk0x0052ac20(m_index);
}

class CUnkRoundCounter {
public:
    void Unk0x00530b00();

    char m_unk0x00[0x2c];
    int m_rounds; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x00530b00
void CUnkRoundCounter::Unk0x00530b00()
{
    m_rounds++;
    reinterpret_cast<CLeaf0x00530aa0*>(this)->Unk0x00530aa0();
}

class CUnkMenuLeaver {
public:
    void Unk0x00533410();
};

// FUNCTION: KNIGHTRIDER 0x00533410
void CUnkMenuLeaver::Unk0x00533410()
{
    reinterpret_cast<CUnk0x0051da00*>(this)->Unk0x0051da00();
}

class CUnkMenuWindow {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94();
    virtual void Unk0x98();
    virtual void Unk0x9c();
    virtual void Unk0xa0();
    virtual void Unk0xa4();
    virtual void Unk0xa8();
    virtual void Unk0xac();
    virtual void Unk0xb0();
    virtual void Unk0xb4();
    virtual void Unk0xb8();
    virtual void Unk0xbc();
    virtual void Unk0xc0();
    virtual void Unk0xc4();
    virtual void Unk0xc8();
    virtual void Unk0xcc();
    virtual void Unk0xd0(int p_unk);
    virtual void Unk0xd4();
};

class CAppMenuWindowBase {
public:
    void Unk0x0053e290();
    void Unk0x0053e560(DaviString p_text);
    void Unk0x0053e5b0(int p_unk);
    void Unk0x0053e700(int p_unk);
    void Unk0x0053e720();

    char m_unk0x00[0x2ac];
    int m_unk0x2ac;
};

// FUNCTION: KNIGHTRIDER 0x0053e290
void CAppMenuWindowBase::Unk0x0053e290()
{
    reinterpret_cast<CUnkKeyedForm*>(this)->Unk0x0053ea30();
}

// FUNCTION: KNIGHTRIDER 0x0053e560
void CAppMenuWindowBase::Unk0x0053e560(DaviString p_text)
{
}

// FUNCTION: KNIGHTRIDER 0x0053e5b0
void CAppMenuWindowBase::Unk0x0053e5b0(int p_unk)
{
    reinterpret_cast<CUnkMenuWindow*>(this)->Unk0xd0(0);
}

// FUNCTION: KNIGHTRIDER 0x0053e700
void CAppMenuWindowBase::Unk0x0053e700(int p_unk)
{
    m_unk0x2ac = p_unk;
    reinterpret_cast<CUnkMenuWindow*>(this)->Unk0xd4();
}

// FUNCTION: KNIGHTRIDER 0x0053e720
void CAppMenuWindowBase::Unk0x0053e720()
{
    reinterpret_cast<CUnkMenuWindow*>(this)->Unk0xd4();
}

class CFormOptions {
public:
    bool Unk0x00547220();
};

// FUNCTION: KNIGHTRIDER 0x00547220
bool CFormOptions::Unk0x00547220()
{
    return reinterpret_cast<CFormDebriefMission*>(this)->Unk0x0053e340();
}

class CUnk0x0054a5d0 {
public:
    void Unk0x0054a5f0(int p_unk);

    char m_unk0x00[0x308];
    int m_choice; // 0x308
};

// FUNCTION: KNIGHTRIDER 0x0054a5f0
void CUnk0x0054a5d0::Unk0x0054a5f0(int p_unk)
{
    m_choice = 4;
    reinterpret_cast<CUnk0x0054a400*>(this)->Unk0x0054a400();
}

class CUnkUpdatedForm {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94();
    virtual void Unk0x98();
    virtual void Unk0x9c();
    virtual void Unk0xa0();
    virtual void Unk0xa4();
    virtual void Unk0xa8();
};

class CFormOptionsSound {
public:
    bool Unk0x0054bd20();
};

// FUNCTION: KNIGHTRIDER 0x0054bd20
bool CFormOptionsSound::Unk0x0054bd20()
{
    bool result = reinterpret_cast<CFormDifficulty*>(this)->Unk0x0053e320();
    reinterpret_cast<CUnkUpdatedForm*>(this)->Unk0xa8();
    reinterpret_cast<CUnkVolumeForm*>(this)->Unk0x0054bbf0();
    return result;
}

struct CUnkMarked {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
};

class CDaviNiDynamicShadowVolume {
public:
    void Unk0x00609ee0();

    char m_unk0x00[0x54];
    int m_unk0x54;
    char m_unk0x58[0x6c - 0x58];
    CUnkMarked* m_shape; // 0x6c
};

// FUNCTION: KNIGHTRIDER 0x00609ee0
void CDaviNiDynamicShadowVolume::Unk0x00609ee0()
{
    m_shape->m_flags |= 1;
    m_unk0x54 = 0;
}
