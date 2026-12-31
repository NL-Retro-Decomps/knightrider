// Keeps count of the frames and of how long they take. All names are ours.

float Unk0x00568a50(); // the time of NetImmerse (game_state_forwards.cpp)

extern bool g_unk0x00637f14; // whether the rate is taken over the last frames

class CUnkFrameStatistics {
public:
    void Unk0x00480a50();

    char m_unk0x00[0xd8];
    int m_rate;    // 0xd8
    int m_frames;  // 0xdc
    double m_sum;  // 0xe0
    double m_sumOfSquares; // 0xe8
    bool m_first;  // 0xf0
    double m_start; // 0xf8
    double m_last;  // 0x100
    double m_times[20]; // 0x108
    int m_index;        // 0x1a8
    double m_shortest;  // 0x1b0
    double m_longest;   // 0x1b8
    int m_bucketCount;  // 0x1c0
    int* m_buckets;     // 0x1c4
};

// FUNCTION: KNIGHTRIDER 0x00480a50
void CUnkFrameStatistics::Unk0x00480a50()
{
    double now = Unk0x00568a50();
    if (m_first) {
        m_start = now;
        m_last = now;
        m_first = false;
        return;
    }
    m_frames++;
    m_times[m_index] = now;
    m_index = (m_index + 1) % 20;
    double taken = now - m_last;
    m_sum += taken;
    m_sumOfSquares += taken * taken;
    if (g_unk0x00637f14) {
        if (m_frames >= 20) {
            m_rate = static_cast<int>(19.0 / (now - m_times[m_index]) + 0.5);
        }
    }
    else {
        m_rate = static_cast<int>(1.0 / taken);
    }
    m_last = now;
    if (taken < m_shortest) {
        m_shortest = taken;
    }
    if (taken > m_longest) {
        m_longest = taken;
    }
    if (m_buckets) {
        int bucket = static_cast<int>(1.0 / taken);
        if (bucket >= m_bucketCount) {
            bucket = m_bucketCount - 1;
        }
        if (bucket < 0) {
            bucket = 0;
        }
        m_buckets[bucket]++;
    }
}
