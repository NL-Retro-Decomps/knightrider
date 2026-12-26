// Between CAIVehicleDriver and CRaceMenuWindowTree. The name is ours.

// FUNCTION: KNIGHTRIDER 0x0051b510
int CompareFloat(float p_a, const float& p_b)
{
    if (p_a < p_b) {
        return -1;
    }
    if (p_b < p_a) {
        return 1;
    }
    return 0;
}
