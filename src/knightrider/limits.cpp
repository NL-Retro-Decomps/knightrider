// Between CStaticCameraTarget and CKRVehicleController. The names are ours.

// GLOBAL: KNIGHTRIDER 0x00631e48
unsigned int g_unk0x00631e48 = 4096;

// GLOBAL: KNIGHTRIDER 0x00631e4c
unsigned int g_unk0x00631e4c = 4096;

// FUNCTION: KNIGHTRIDER 0x00432a00
bool IsOverLimit(unsigned int p_a, unsigned int p_b)
{
    if (p_a > g_unk0x00631e48 || p_b > g_unk0x00631e4c) {
        return true;
    }
    return false;
}
