// The class name CDaviMenuProperty is the game's (from its template names). The other names are ours.

// A counted object of the menu system: deleted when its last reference goes.
// name guessed
class Unk0x004a82b0Counted {
public:
    virtual ~Unk0x004a82b0Counted() {}
    int m_refs; // 0x04
};

// The menu property object. name guessed: only this one function of the class
// is known, so the class is a placeholder until its other functions are matched.
class Unk0x004a82b0Property {
public:
    bool Unk0x004a82b0(Unk0x004a82b0Counted* p_obj);
};

// Releases a counted object: deletes it when its last reference goes. name guessed
// FUNCTION: KNIGHTRIDER 0x004a82b0
bool Unk0x004a82b0Property::Unk0x004a82b0(Unk0x004a82b0Counted* p_obj)
{
    if (p_obj) {
        if (--p_obj->m_refs == 0) {
            delete p_obj;
        }
    }
    return true;
}