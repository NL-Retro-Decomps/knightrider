// An update of a part that follows the two values of an input. The names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

extern const float g_unk0x0060e420; // 1.0
extern unsigned short g_unk0x006133fe;

int Unk0x00484500(); // the application

class CUnkNumberedOwner {
public:
    void Unk0x004c9320(float* p_first, float* p_second); // leaf_methods_forms.cpp
};

class CDaviInputManager {
public:
    bool Unk0x004c71a0(unsigned short p_unk1, unsigned short p_unk2);
    class CDaviInputDevice* Unk0x004c71f0(unsigned short p_unk1, int p_unk2);
};

struct CUnkApplicationInput {
    char m_unk0x00[0x7c];
    CDaviInputManager m_input; // 0x7c
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // maker_factory_methods.cpp
};

class CUnkVehiclePart : public CDaviRC {
public:
    void Unk0x00490e50(void* p_unk);
};

class CDaviGameObjectGraphicalVehicle {
public:
    void Unk0x004b74a0(void* p_unk);
};

class CUnkSteeredObject {
public:
    void Unk0x004a0690(void* p_unk);

    CDaviRCPtr<CUnkVehiclePart> Body() const { return m_body; }

    char m_unk0x00[0xc4];
    CDaviRCPtr<CUnkVehiclePart> m_body; // 0xc4
    char m_unk0xc8[0xe8 - 0xc8];
    float m_first;          // 0xe8
    float m_second;         // 0xec
    CUnkSceneNode* m_left;  // 0xf0
    CUnkSceneNode* m_right; // 0xf4
};

// FUNCTION: KNIGHTRIDER 0x004a0690
void CUnkSteeredObject::Unk0x004a0690(void* p_unk)
{
    float& first = m_first;
    float& second = m_second;
    first = 0.0f;
    second = 0.0f;
    CDaviInputManager* input = &reinterpret_cast<CUnkApplicationInput*>(Unk0x00484500())->m_input;
    if (input->Unk0x004c71a0(g_unk0x006133fe, 0)) {
        reinterpret_cast<CUnkNumberedOwner*>(input->Unk0x004c71f0(g_unk0x006133fe, 0))
            ->Unk0x004c9320(&first, &second);
    }
    if (m_left) {
        m_left->Unk0x0056af70((first + g_unk0x0060e420) * (1.0f / 60.0f), true);
    }
    if (m_right) {
        m_right->Unk0x0056af70((g_unk0x0060e420 - second) * (1.0f / 60.0f), true);
    }
    Body()->Unk0x00490e50(p_unk);
    reinterpret_cast<CDaviGameObjectGraphicalVehicle*>(this)->Unk0x004b74a0(p_unk);
}
