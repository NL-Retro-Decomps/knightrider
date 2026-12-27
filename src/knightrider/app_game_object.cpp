// The class name CAppGameObjectDedicated is the game's (from its RTTI). The other names are ours.

class CAppGameObjectDedicated {
public:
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
    virtual int V3c();

    void Unk0x00529e60();

private:
    void Unk0x004b7b40(int p_value);
};

// FUNCTION: KNIGHTRIDER 0x00529e60
void CAppGameObjectDedicated::Unk0x00529e60()
{
    Unk0x004b7b40(V3c());
}
