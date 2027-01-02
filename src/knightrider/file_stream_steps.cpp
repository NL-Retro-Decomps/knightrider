// Functions that read and write files through the engine's NiFile, and some that work on the engine's objects.
// NiFile and CDaviGameState are the game's names (from its RTTI), the others are ours.

#include <stddef.h>

#include "davi_array.h"
#include "davi_list.h"
#include "davi_memory.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "ini_file_io.h"

struct CUnkStream;

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00568b80
// NiFile::NiFile

NiFile::NiFile(const char* p_name, Mode p_mode)
{
}

// LIBRARY: KNIGHTRIDER 0x00568d30
// NiFile::~NiFile

NiFile::~NiFile()
{
}

// LIBRARY: KNIGHTRIDER 0x00568f20
// NiFile::Read

unsigned int NiFile::Read(void* p_buffer, unsigned int p_size)
{
    return 0;
}

// LIBRARY: KNIGHTRIDER 0x00569220
// NiFile::Unk0x00569220

int NiFile::Unk0x00569220()
{
    return 0;
}
#pragma auto_inline(on)

inline CUnkStream* Stream(NiFile& p_file)
{
    return reinterpret_cast<CUnkStream*>(&p_file);
}

class CUnkStepLoader {
public:
    bool Unk0x00553560(const DaviString& p_path, DaviString* p_text);
};

// Reads a whole file as text.
// FUNCTION: KNIGHTRIDER 0x00553560
bool CUnkStepLoader::Unk0x00553560(const DaviString& p_path, DaviString* p_text)
{
    NiFile file(p_path.Text(), NiFile::c_read);
    int size = file.Unk0x00569220();
    char* text = new char[size + 1];
    file.Read(text, size);
    text[size] = 0;
    *p_text = text;
    delete text;
    return true;
}

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

int Unk0x00484500(); // the application

void Unk0x00439c80(CUnkStream* p_stream, int p_value); // tiny_calls.cpp
int Unk0x00439ca0(CUnkStream* p_stream);               // tiny_calls.cpp

class CUnkPose {
public:
    CUnkPose(CUnkStream* p_stream);                // pose_stream.cpp
    void Unk0x00439e30(CUnkStream* p_stream) const; // pose_stream.cpp

    char m_unk0x00[0x30];
};

class CUnkPlainItemA;

class CUnkPlainRowOwnerA {
public:
    void Unk0x00439bd0(CUnkPlainItemA* p_item); // round_robin_rows.cpp
};

class CVehicleMotionBuffer {
public:
    void Unk0x00439ce0(const DaviString& p_name);
    void Unk0x00439d80(const DaviString& p_name);

    CUnkPose* Pose(int p_index)
    {
        return static_cast<CUnkPose*>(reinterpret_cast<CUnk0x00439c70*>(this)->Unk0x00439c70(p_index));
    }

    char m_unk0x00[0x08];
    DaviArray<CUnkPose*> m_samples; // 0x08
};

// Writes the recorded places to a file.
// FUNCTION: KNIGHTRIDER 0x00439ce0
void CVehicleMotionBuffer::Unk0x00439ce0(const DaviString& p_name)
{
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(p_name, "Vehicle");
    NiFile file(path.Text(), NiFile::c_write);
    int count = m_samples.Count();
    Unk0x00439c80(Stream(file), count);
    for (int i = 0; i < count; i++) {
        Pose(i)->Unk0x00439e30(Stream(file));
    }
}

// Reads them back.
// FUNCTION: KNIGHTRIDER 0x00439d80
void CVehicleMotionBuffer::Unk0x00439d80(const DaviString& p_name)
{
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(p_name, "Vehicle");
    NiFile file(path.Text(), NiFile::c_read);
    int count = Unk0x00439ca0(Stream(file));
    for (int i = 0; i < count; i++) {
        reinterpret_cast<CUnkPlainRowOwnerA*>(this)->Unk0x00439bd0(
            reinterpret_cast<CUnkPlainItemA*>(new CUnkPose(Stream(file))));
    }
}

// The engine counts the references of its objects itself.
class CUnkEngineObject {
public:
    virtual ~CUnkEngineObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A text that hangs on an object of the engine, kept in the pools of the game.
class CUnkNodeText : public CUnkEngineObject {
public:
    CUnkNodeText(const char* p_text);

    void* operator new(size_t p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void operator delete(void* p_text) { DaviMemory::Get()->Free(p_text, sizeof(CUnkNodeText)); }

    char m_unk0x08[0x18 - 0x08];
};

class CUnkTextNode {
public:
    void Unk0x0058c4d0(CUnkNodeText* p_text);
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0059b240
// CUnkNodeText::CUnkNodeText

CUnkNodeText::CUnkNodeText(const char* p_text)
{
}

// LIBRARY: KNIGHTRIDER 0x0058c4d0
// CUnkTextNode::Unk0x0058c4d0

void CUnkTextNode::Unk0x0058c4d0(CUnkNodeText* p_text)
{
}

#pragma auto_inline(on)

int Unk0x0048dff0(CUnkTextNode* p_node, bool p_below); // scene_node_texts.cpp

// Hangs a text on a node.
// FUNCTION: KNIGHTRIDER 0x0048e0c0
int Unk0x0048e0c0(CUnkTextNode* p_node, const DaviString& p_text)
{
    int result = Unk0x0048dff0(p_node, false);
    CDaviRCPtr<CUnkNodeText> text = new CUnkNodeText(p_text.Text());
    p_node->Unk0x0058c4d0(text.Get());
    return result;
}

class CUnkPictureFormat {
public:
    CUnkPictureFormat(int p_unk);

    char m_unk0x00[0x20];
};

class CUnkPictureMaker {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual CUnkEngineObject* Unk0x10(void* p_source, CUnkPictureFormat* p_format, int p_unk0, int p_unk1);
};

struct CUnkRgba;

// As in frame_graph.h: the picture, of NetImmerse.
class CUnkPixelData {
public:
    CUnkRgba* At(unsigned int p_x, unsigned int p_y, unsigned int p_level); // 0x0058dcc0

    char m_unk0x00[0x08];
    int m_kind; // 0x08: what is in a pixel. 1 has an alpha channel, 0 has not
    char m_unk0x0c[0x30 - 0x0c];
    unsigned int* m_widths;  // 0x30: of each level
    unsigned int* m_heights; // 0x34
};

CUnkPictureMaker* Unk0x0057d800();

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0058ea80
// CUnkPictureFormat::CUnkPictureFormat

CUnkPictureFormat::CUnkPictureFormat(int p_unk)
{
}

// LIBRARY: KNIGHTRIDER 0x0057d800
// Unk0x0057d800

CUnkPictureMaker* Unk0x0057d800()
{
    return 0;
}

// LIBRARY: KNIGHTRIDER 0x0058dcc0
// CUnkPixelData::At

CUnkRgba* CUnkPixelData::At(unsigned int p_x, unsigned int p_y, unsigned int p_level)
{
    return 0;
}
#pragma auto_inline(on)

// What a picture is written to. SPECULATIVE: a stream of the engine.
class CUnkByteSink {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual unsigned int Write(const void* p_data, unsigned int p_size); // vtable+0x0c

    void WriteByte(unsigned char p_byte) { Write(&p_byte, 1); }
};

// The start of a TGA file. The last byte is kept as its four parts here.
struct CUnkTgaHeader {
    unsigned char m_idLength;      // 0x00
    unsigned char m_hasPalette;    // 0x01
    unsigned char m_type;          // 0x02: 2 is a picture without a palette and without compression
    unsigned char m_palette[5];    // 0x03
    unsigned char m_left[2];       // 0x08
    unsigned char m_top[2];        // 0x0a
    unsigned char m_width[2];      // 0x0c
    unsigned char m_height[2];     // 0x0e
    unsigned char m_bits;          // 0x10: for each pixel
    unsigned char m_attributeBits; // 0x11
    unsigned char m_reserved;      // 0x12
    unsigned char m_fromTop;       // 0x13
    unsigned char m_interleaving;  // 0x14
};

// Writes a picture as a TGA file. The original leaves two things without a value: whether there is an alpha channel in a
// picture of kind 2, and the reserved bit of the header.
// FUNCTION: KNIGHTRIDER 0x0048ce40
bool Unk0x0048ce40(void* p_to, CUnkEngineObject* p_picture)
{
    CUnkPixelData* picture = reinterpret_cast<CUnkPixelData*>(p_picture);
    CUnkByteSink* to = static_cast<CUnkByteSink*>(p_to);
    bool alpha;
    switch (picture->m_kind) {
    default:
        return false;
    case 1:
        alpha = true;
        break;
    case 0:
        alpha = false;
        break;
    case 2:
        break;
    }
    int width = picture->m_widths[0];
    int height = picture->m_heights[0];
    CUnkTgaHeader header;
    header.m_idLength = 0;
    header.m_hasPalette = 0;
    header.m_type = 2;
    header.m_palette[0] = 0;
    header.m_palette[1] = 0;
    header.m_palette[2] = 0;
    header.m_palette[3] = 0;
    header.m_palette[4] = 0;
    header.m_left[0] = 0;
    header.m_left[1] = 0;
    header.m_top[0] = 0;
    header.m_top[1] = 0;
    header.m_width[0] = width;
    header.m_width[1] = width >> 8;
    header.m_height[0] = height;
    header.m_height[1] = height >> 8;
    header.m_bits = alpha ? 32 : 24;
    header.m_attributeBits = 0;
    header.m_fromTop = 1;
    header.m_interleaving = 0;
    to->Write(&header, 0x11);
    to->WriteByte(((((((header.m_interleaving & 3) << 1) + (header.m_fromTop & 1)) << 1) + (header.m_reserved & 1)) << 4)
                  + (header.m_attributeBits & 0xf));
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int bits = header.m_bits;
            unsigned char* pixel = reinterpret_cast<unsigned char*>(picture->At(x, y, 0));
            switch (bits) {
            case 32:
                to->WriteByte(pixel[2]);
                to->WriteByte(pixel[1]);
                to->WriteByte(pixel[0]);
                to->WriteByte(pixel[3]);
                break;
            case 24:
                to->WriteByte(pixel[2]);
                to->WriteByte(pixel[1]);
                to->WriteByte(pixel[0]);
                break;
            }
        }
    }
    return true;
}

// Converts a picture and passes the result on.
// FUNCTION: KNIGHTRIDER 0x0048d040
bool Unk0x0048d040(void* p_to, void* p_source)
{
    if (!p_source) {
        return false;
    }
    CUnkPictureFormat format(0);
    CDaviRCPtr<CUnkEngineObject> picture = Unk0x0057d800()->Unk0x10(p_source, &format, 0, 0);
    return Unk0x0048ce40(p_to, picture.Get());
}

class CDaviGameState : public CUnkEngineObject {
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

int Unk0x005136e0(int p_unk0, CDaviRCPtr<CDaviGameState> p_node, int p_unk1, int p_unk2); // node_iterators.cpp

// FUNCTION: KNIGHTRIDER 0x00513690
int Unk0x00513690(CDaviRCPtr<CDaviGameState> p_node, int p_unk0, int p_unk1)
{
    return Unk0x005136e0(0, p_node, p_unk0, p_unk1);
}
