// Bytes are read through two buffers: one for what comes in and one for what has been decoded from it. The names are
// ours.

#include <string.h>

class CUnkDecodingStream {
public:
    virtual int Fill(char* p_to, int p_size);

    int Read(char* p_to, int p_size);
    bool Decode();

    bool Finished() const { return m_ended && m_inUsed >= m_inFill; }

    int m_keep;     // 0x04
    char* m_in;     // 0x08
    int m_inSize;   // 0x0c
    int m_inFill;   // 0x10
    int m_inUsed;   // 0x14
    bool m_ended;   // 0x18
    char* m_out;    // 0x1c
    int m_outSize;  // 0x20
    int m_outFill;  // 0x24
    int m_outUsed;  // 0x28
};

#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x0060aad0
bool CUnkDecodingStream::Decode()
{
    return false;
}

#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0060a960
int CUnkDecodingStream::Read(char* p_to, int p_size)
{
    int done = 0;
    char* to = p_to;
    for (;;) {
        bool moved = false;
        int ready = m_outFill - m_outUsed;
        if (!Finished()) {
            ready -= m_keep;
        }
        if (ready > p_size - done) {
            ready = p_size - done;
        }
        if (ready > 0) {
            memcpy(to, m_out + m_outUsed, ready);
            done += ready;
            moved = true;
            to += ready;
            m_outUsed += ready;
        }
        if (done == p_size) {
            return done;
        }

        int limit = m_outFill;
        if (!Finished()) {
            limit -= m_keep;
        }
        if (m_outUsed >= limit && m_outFill >= m_outSize - m_keep) {
            memmove(m_out, m_out + m_outUsed, m_outFill - m_outUsed);
            m_outFill -= m_outUsed;
            m_outUsed = 0;
            moved = true;
        }
        if (Decode()) {
            moved = true;
        }
        if (m_inUsed > 0) {
            memmove(m_in, m_in + m_inUsed, m_inFill - m_inUsed);
            m_inFill -= m_inUsed;
            m_inUsed = 0;
            moved = true;
        }
        if (!m_ended) {
            int room = m_inSize - m_inFill;
            if (room > 0) {
                int got = Fill(m_in + m_inFill, room);
                if (got < room) {
                    m_ended = true;
                }
                m_inFill += got;
                continue;
            }
        }
        if (!moved) {
            return done;
        }
    }
}
