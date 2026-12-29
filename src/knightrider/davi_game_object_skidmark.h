#ifndef DAVI_GAME_OBJECT_SKIDMARK_H
#define DAVI_GAME_OBJECT_SKIDMARK_H

// The deleting destructor of CDaviGameObjectSkidMark. The class name is the game's (from its RTTI);
// the member names are ours. The class declares no destructor of its own: the compiler's
// deleting destructor stores no table of its own, as in the original.

// A counted object: the reference count is at 0x04 and the last release deletes it. The name is ours.
class CUnkCountedSkidMark { // name guessed
public:
    virtual ~CUnkCountedSkidMark() {}

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A pointer to a counted object, released when the pointer goes. The name is ours.
class CUnkCountedSkidMarkPtr { // name guessed
public:
    ~CUnkCountedSkidMarkPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkCountedSkidMark* m_object; // 0x00
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

// VTABLE: KNIGHTRIDER 0x00614d0c
class CDaviGameObjectSkidMark : public CDaviGameObject {
public:
    CDaviGameObjectSkidMark(); // only so that the compiler writes the table

    char m_unk0x004[0xc4 - 4];
    CUnkCountedSkidMarkPtr m_unk0xc4; // 0xc4
    CUnkCountedSkidMarkPtr m_unk0xc8; // 0xc8
};

// SYNTHETIC: KNIGHTRIDER 0x00500a30
// CDaviGameObjectSkidMark::`scalar deleting destructor'

#endif
