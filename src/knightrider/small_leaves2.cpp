// Small leaf functions (batch 2). All class names, function names and
// members are ours, marked guessed. Layouts are only as far as each
// function shows them.

class CUnk0x00413e40 { // name guessed
public:
    bool Unk0x00413e40(int p_unk1, int p_unk2); // name guessed

    char m_unk0x00[0x44]; // name guessed
    unsigned char m_unk0x44; // name guessed
    unsigned char m_unk0x45; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00413e40
bool CUnk0x00413e40::Unk0x00413e40(int p_unk1, int p_unk2)
{
    if (m_unk0x44)
        m_unk0x45 = 1;
    return true;
}

class CUnk0x0052c420 { // name guessed
public:
    void Unk0x0052c420(float* p_value); // name guessed

    char m_unk0x00[0xe4]; // name guessed
    float m_unk0xe4; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0052c420
void CUnk0x0052c420::Unk0x0052c420(float* p_value)
{
    float value = *p_value;
    m_unk0xe4 = value;
}

class CUnk0x0053ba90 { // name guessed
public:
    bool Unk0x0053ba90(); // name guessed

    char m_unk0x00[0x0c]; // name guessed
    void* m_unk0x0c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0053ba90
bool CUnk0x0053ba90::Unk0x0053ba90()
{
    return 0 < *(unsigned short*)((char*)m_unk0x0c + 2);
}

class CAIVehicleDriver { // name from the program
public:
    void Unk0x0051ad50(void* p_unk); // name guessed
};

class CUnk0x0051e640 { // name guessed
public:
    void Unk0x0051e640(void* p_unk); // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0051e640
void CUnk0x0051e640::Unk0x0051e640(void* p_unk)
{
    reinterpret_cast<CAIVehicleDriver*>(this)->Unk0x0051ad50(p_unk);
}

class CUnk0x0053bba0 { // name guessed
public:
    void Unk0x0053bba0(); // name guessed
};

class CUnk0x00542f70 { // name guessed
public:
    void Unk0x00542f70(int p_unk); // name guessed

    char m_unk0x00[0x2c8]; // name guessed
    CUnk0x0053bba0* m_unk0x2c8; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00542f70
void CUnk0x00542f70::Unk0x00542f70(int p_unk)
{
    m_unk0x2c8->Unk0x0053bba0();
}


class CUnk0x004b6c70Base { // name guessed
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
};

class CUnk0x004b6c70 : public CUnk0x004b6c70Base { // name guessed
public:
    void Unk0x004b6c70();

    char m_unk0x04[0x0a]; // name guessed
    unsigned char m_unk0x0e; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004b6c70
void CUnk0x004b6c70::Unk0x004b6c70()
{
    Unk0x08();
    m_unk0x0e = 1;
}

class CUnk0x0049a030Base { // name guessed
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
    virtual void Unk0x94(int p_unk);
};

class CUnk0x0049a030 : public CUnk0x0049a030Base { // name guessed
public:
    bool Unk0x0049a030(int p_unk1, int p_unk2, int p_unk3);
};

// FUNCTION: KNIGHTRIDER 0x0049a030
bool CUnk0x0049a030::Unk0x0049a030(int p_unk1, int p_unk2, int p_unk3)
{
    Unk0x94(1);
    return false;
}

class CUnk0x004bc640Target { // name guessed
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c(int p_unk);
};

class CUnk0x004bc640 { // name guessed
public:
    void Unk0x004bc640(int p_unk);

    char m_unk0x00[0x14]; // name guessed
    CUnk0x004bc640Target* m_unk0x14; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x004bc640
void CUnk0x004bc640::Unk0x004bc640(int p_unk)
{
    m_unk0x14->Unk0x0c(p_unk);
}
