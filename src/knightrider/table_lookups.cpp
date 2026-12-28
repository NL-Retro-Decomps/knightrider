// Lookups in tables, and objects that only keep what they are given. All names are ours.

// GLOBAL: KNIGHTRIDER 0x0065a848
char** g_unk0x0065a848;

// GLOBAL: KNIGHTRIDER 0x0065a888
char** g_unk0x0065a888;

// GLOBAL: KNIGHTRIDER 0x00618478
int g_unk0x00618478[5] = {5, 7, 8, 10, 11};

// GLOBAL: KNIGHTRIDER 0x0061848c
int g_unk0x0061848c[4] = {0, 1, 2, 3};

// FUNCTION: KNIGHTRIDER 0x0048fad0
char* Unk0x0048fad0(int p_index)
{
    return g_unk0x0065a848[p_index] + 6;
}

// FUNCTION: KNIGHTRIDER 0x0048fb70
char* Unk0x0048fb70(int p_index)
{
    return g_unk0x0065a888[p_index] + 6;
}

// FUNCTION: KNIGHTRIDER 0x0054ce50
int __stdcall Unk0x0054ce50(int p_index)
{
    return g_unk0x00618478[p_index];
}

// FUNCTION: KNIGHTRIDER 0x0054ce80
int __stdcall Unk0x0054ce80(int p_index)
{
    return g_unk0x0061848c[p_index];
}

class CUnk0x004c5880 {
public:
    CUnk0x004c5880(int p_value);

private:
    int m_unk0x00;
};

// FUNCTION: KNIGHTRIDER 0x004c5880
CUnk0x004c5880::CUnk0x004c5880(int p_value)
{
    m_unk0x00 = p_value;
}

class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value);

private:
    void* m_unk0x00;
};

// FUNCTION: KNIGHTRIDER 0x004cbf90
CUnk0x004cbf90::CUnk0x004cbf90(void* p_value)
{
    m_unk0x00 = p_value;
}

// GLOBAL: KNIGHTRIDER 0x006593a0
int g_unk0x006593a0;

// GLOBAL: KNIGHTRIDER 0x006593a4
int g_unk0x006593a4;

// GLOBAL: KNIGHTRIDER 0x006593a8
int g_unk0x006593a8;

// FUNCTION: KNIGHTRIDER 0x00432a50
void Unk0x00432a50()
{
    g_unk0x006593a0 = 0;
    g_unk0x006593a4 = 0;
    g_unk0x006593a8 = 0;
}

// GLOBAL: KNIGHTRIDER 0x0065a730
int g_unk0x0065a730;

// GLOBAL: KNIGHTRIDER 0x0065a734
int g_unk0x0065a734;

// GLOBAL: KNIGHTRIDER 0x0065a738
int g_unk0x0065a738;

// FUNCTION: KNIGHTRIDER 0x00480d60
void Unk0x00480d60()
{
    g_unk0x0065a730 = 0;
    g_unk0x0065a734 = 0;
    g_unk0x0065a738 = 0;
}

// GLOBAL: KNIGHTRIDER 0x00675738
int g_unk0x00675738;

// GLOBAL: KNIGHTRIDER 0x0067573c
int g_unk0x0067573c;

// GLOBAL: KNIGHTRIDER 0x00675740
int g_unk0x00675740;

// FUNCTION: KNIGHTRIDER 0x00602b60
void Unk0x00602b60()
{
    g_unk0x00675738 = 0;
    g_unk0x0067573c = 0;
    g_unk0x00675740 = 0;
}

// GLOBAL: KNIGHTRIDER 0x006133fc
extern const unsigned short g_unk0x006133fc = 1;
