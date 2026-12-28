// The class names and the member names in this file are ours: the program only shows the shape
// of these functions. The map of the program's type information is
// NiTMap<unsigned int, NiPointer<NiTexturingProperty>>; this file holds its functions.

// An object that the program counts with a reference at 0x04 and deletes when the last
// reference goes. The name is ours.
class CNiCounted0x004fafb0 {
public:
    virtual ~CNiCounted0x004fafb0() {} // name guessed

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A pair of pointers: the program stores the first one directly and counts the second one.
// The name is ours.
class CUnkPair0x004fafb0 {
public:
    // In the table of the map at slot 3 (0x0c). A thiscall function that does not use this:
    // the three arguments come from the stack. The name is ours.
    void VTable0x0c(CUnkPair0x004fafb0* p_pair, void* p_thing, CNiCounted0x004fafb0* p_object);

    void* m_unk0x00;
    CNiCounted0x004fafb0* m_unk0x04; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004fafb0
void CUnkPair0x004fafb0::VTable0x0c(CUnkPair0x004fafb0* p_pair, void* p_thing,
                                    CNiCounted0x004fafb0* p_object)
{
    p_pair->m_unk0x00 = p_thing;
    if (p_object) {
        p_object->AddRef();
    }
    CNiCounted0x004fafb0* old = p_pair->m_unk0x04;
    if (old) {
        old->Release();
    }
    p_pair->m_unk0x04 = p_object;
    if (p_object) {
        if (--p_object->m_refs == 0) {
            delete p_object;
        }
    }
}