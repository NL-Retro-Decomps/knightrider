// The class name CAppGameObjectDedicated is the game's (from its RTTI). The other names are ours.
// The size is what the program passes to operator new.

#ifndef APP_GAME_OBJECT_DEDICATED_H
#define APP_GAME_OBJECT_DEDICATED_H

class CAppGameObjectDedicatedType;

class CAppGameObjectDedicated {
public:
    CAppGameObjectDedicated(void* p_unk, CAppGameObjectDedicatedType* p_type);

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual bool V3c();

    void Unk0x00529e60();

    void Unk0x004b7b40(bool p_value);

private:

    char m_unk0x04[0x134];

public:
    virtual ~CAppGameObjectDedicated();
};

#endif
