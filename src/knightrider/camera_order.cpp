// Between CDaviCameraController and CDaviCameraProperty. The names are ours.

// FUNCTION: KNIGHTRIDER 0x0041e350
int CompareToValue(void* p_unused, int p_value, const int* p_other)
{
    if (*p_other > p_value) {
        return -1;
    }
    return *p_other < p_value;
}
