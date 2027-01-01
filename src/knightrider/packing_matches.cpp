// The two searches of a packer for bytes that were seen before: 0x004e1920 reads the earlier bytes forwards, 0x004e1a20 reads
// them backwards. Both give how far back they begin, or -1, and the length through p_length. All names are ours.

// The object is the game's CDaviLzssCodec: 0x004e1b00 (packed_text_making.cpp), in the virtual table of that class, calls
// both with its own this.
class CUnkPacker {
public:
    int Unk0x004e1920(const char* p_data, int p_size, int p_position, int* p_length);
    int Unk0x004e1a20(const char* p_data, int p_size, int p_position, int* p_length);

    int m_unk0x00; // the virtual table
    int m_window;  // 0x04
};

// In both functions the order of the first values, and that the offset is the only variable of the loop, were found by trying.
// Neither loop looks at the first byte of the data: both stop before it, or at the window.

// FUNCTION: KNIGHTRIDER 0x004e1920
int CUnkPacker::Unk0x004e1920(const char* p_data, int p_size, int p_position, int* p_length)
{
    int distance = 0;
    char first = p_data[p_position];
    int offset = 3;
    *p_length = 0;
    int best = 0;
    for (; p_position - offset > 0; offset++) {
        if (offset >= m_window) {
            break;
        }
        if (first == p_data[p_position - offset]) {
            int limit = offset + p_position > p_size ? p_size - p_position : offset;
            int length = 0;
            while (p_data[p_position + length] == p_data[p_position - offset + length] && length < 255 && length < limit) {
                length++;
            }
            if (length > 3 && length > best) {
                distance = offset;
                best = length;
            }
        }
    }
    if (best > 0 && distance > 0) {
        *p_length = best;
        return distance;
    }
    return -1;
}

// FUNCTION: KNIGHTRIDER 0x004e1a20
int CUnkPacker::Unk0x004e1a20(const char* p_data, int p_size, int p_position, int* p_length)
{
    int offset = 1;
    char first = p_data[p_position];
    int distance = 0;
    int best = 0;
    *p_length = 0;
    for (; p_position - offset > 0; offset++) {
        if (offset >= m_window) {
            break;
        }
        const char* from = p_data + p_position - offset;
        if (first == *from) {
            int limit = offset + p_position > p_size ? p_size - p_position : offset;
            int length = 0;
            while (length < p_position - offset && length < limit && length < 255
                   && p_data[p_position + length] == from[-length]) {
                length++;
            }
            if (length + offset < m_window && length > 3 && length > best) {
                distance = offset;
                best = length;
            }
        }
    }
    if (best > 0 && distance > 0) {
        *p_length = best;
        return distance;
    }
    return -1;
}
