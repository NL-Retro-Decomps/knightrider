// Unpacking what the packer of packed_text_making.cpp made. CDaviCodec and CDaviLzssCodec are the game's names (from its
// RTTI), the others are ours.

class CDaviCodec {
public:
    CDaviCodec();
    virtual ~CDaviCodec();
};

// Not declared virtual here, as in packed_text.cpp: the calls are direct ones.
class CDaviLzssCodec : public CDaviCodec {
public:
    CDaviLzssCodec(); // deleting_destructors4.cpp
    virtual ~CDaviLzssCodec();
    int Unk0x004e1d40(char* p_to, const char* p_from, int p_size);

    int m_window;   // 0x04
    bool m_reports; // 0x08
};

// What a group of packed bytes begins with, as in packed_text_making.cpp. Other bytes stand for themselves.
enum {
    c_backwardsFar = 0xf8,  // distance (2 bytes) and length: bytes from before, read backwards
    c_backwardsNear = 0xf9, // the same, distance of 1 byte
    c_three = 0xfa,         // one byte, three times
    c_earlierNear = 0xfb,   // distance (1 byte) and length: bytes from before
    c_earlierFar = 0xfc,    // the same, distance of 2 bytes
    c_runLong = 0xfd,       // a byte and how often it comes (2 bytes)
    c_runShort = 0xfe,      // the same, 1 byte
    c_plain = 0xff          // a byte that is one of these itself
};

// Unpacks a text and gives its size. How far it is, is worked out but not shown.
// FUNCTION: KNIGHTRIDER 0x004e1d40
int CDaviLzssCodec::Unk0x004e1d40(char* p_to, const char* p_from, int p_size)
{
    const unsigned char* from = reinterpret_cast<const unsigned char*>(p_from);
    int at = 0;
    int written = 0;
    int shown = 0;
    int distance;
    int length;
    int start;
    int i;
    while (at < p_size) {
        unsigned char value = from[at];
        if (value < c_backwardsFar) {
            p_to[written++] = value;
            at++;
        }
        else {
            switch (value) {
            case c_backwardsFar:
                at++;
                distance = from[at];
                at++;
                distance |= from[at] << 8;
                at++;
                length = from[at];
                start = written;
                for (i = 0; i < length; i++) {
                    p_to[written++] = p_to[start - distance - i];
                }
                at++;
                break;
            case c_backwardsNear:
                at++;
                distance = from[at];
                at++;
                length = from[at];
                start = written;
                for (i = 0; i < length; i++) {
                    p_to[written++] = p_to[start - distance - i];
                }
                at++;
                break;
            case c_three:
                at++;
                value = from[at];
                p_to[written++] = value;
                p_to[written++] = value;
                p_to[written++] = value;
                at++;
                break;
            case c_earlierNear:
                at++;
                distance = from[at];
                at++;
                length = from[at];
                start = written;
                for (i = 0; i < length; i++) {
                    p_to[written++] = p_to[start - distance + i];
                }
                at++;
                break;
            case c_earlierFar:
                at++;
                distance = from[at];
                at++;
                distance |= from[at] << 8;
                at++;
                length = from[at];
                start = written;
                for (i = 0; i < length; i++) {
                    p_to[written++] = p_to[start - distance + i];
                }
                at++;
                break;
            case c_runLong:
                at++;
                value = from[at];
                at++;
                length = from[at];
                at++;
                length |= from[at] << 8;
                for (i = 0; i < length; i++) {
                    p_to[written++] = value;
                }
                at++;
                break;
            case c_runShort:
                at++;
                value = from[at];
                at++;
                length = from[at];
                for (i = 0; i < length; i++) {
                    p_to[written++] = value;
                }
                at++;
                break;
            case c_plain:
                at++;
                value = from[at];
                p_to[written++] = value;
                at++;
                break;
            }
        }
        int percent = at * 100 / p_size;
        if (shown != percent) {
            shown = percent;
        }
    }
    return written;
}
