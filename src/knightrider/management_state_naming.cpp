// Naming the management state of an object. All names are ours; the texts of the states are the program's.

#include "davi_string.h"

class CUnkManaged {
public:
    virtual ~CUnkManaged();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Unk0x88(int* p_first, int* p_second);
    virtual void Unk0x8c(int* p_first, int* p_second, int* p_third, int* p_fourth, int* p_fifth, int* p_sixth);
    virtual int State();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A counted pointer whose release leaves the count at zero.
class CUnkManagedPtr {
public:
    ~CUnkManagedPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkManaged* m_object; // 0x00
};

class CUnkStateNamer {
public:
    void Unk0x004840f0(CUnkManagedPtr p_object);
};

// Nothing is done with the text: what showed it is no longer there.
// FUNCTION: KNIGHTRIDER 0x004840f0
void CUnkStateNamer::Unk0x004840f0(CUnkManagedPtr p_object)
{
    DaviString name;
    int first = -1;
    int second = -1;
    int third = -1;
    int fourth = -1;
    int fifth = -1;
    int sixth = -1;
    int seventh = -1;
    int eighth = 0;

    p_object.m_object->Unk0x88(&first, &second);
    p_object.m_object->Unk0x8c(&third, &fourth, &fifth, &sixth, &seventh, &eighth);
    switch (p_object.m_object->State()) {
    case 0:
        name = "NO_MANAGEMENT";
        break;
    case 1:
        name = "MANAGEMENT_ON";
        break;
    case 2:
        name = "COOPTED/HIJACKED";
        break;
    case 4:
        name = "REPLACED";
        break;
    case 8:
        name = "COOPTED_IN_FRAME";
        break;
    case 16:
        name = "PURGED_IN_FRAME";
        break;
    case 32:
        name = "FAILURE";
        break;
    default:
        name = "UNKNOWN";
        break;
    }
}
