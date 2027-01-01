// Opening a video. CDaviVideoPlayerPC is the game's name (from its RTTI), the others are ours. The interfaces are those of
// DirectShow's multimedia streams and of DirectDraw, as far as used here. STRONGLY SUPPORTED: their numbers are in the
// program (0x0061b500 to 0x0061b630), and the places in the tables and the arguments fit.

#include "davi_string.h"
#include "video_player.h"

#include <ctype.h>
#include <string.h>

struct CUnkInterfaceId {
    unsigned int m_words[4];
};

struct CUnkComInterface {
    virtual long __stdcall QueryInterface(const CUnkInterfaceId& p_id, void** p_found) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// DirectDraw's description of a surface.
struct CUnkSurfaceDescription {
    unsigned int m_bytes; // 0x00
    unsigned int m_flags; // 0x04
    int m_height;         // 0x08
    int m_width;          // 0x0c
    char m_unk0x10[0x6c - 0x10];
};

struct CUnkStreamSample : public CUnkComInterface {};

// IDirectDrawMediaStream
struct CUnkDrawStream : public CUnkComInterface {
    virtual long __stdcall V0c() = 0;
    virtual long __stdcall V10() = 0;
    virtual long __stdcall V14() = 0;
    virtual long __stdcall V18() = 0;
    virtual long __stdcall V1c() = 0;
    virtual long __stdcall V20() = 0;
    virtual long __stdcall GetFormat(CUnkSurfaceDescription* p_current, void* p_palette,
        CUnkSurfaceDescription* p_wanted, unsigned long* p_flags) = 0; // vtable+0x24
    virtual long __stdcall V28() = 0;
    virtual long __stdcall V2c() = 0;
    virtual long __stdcall V30() = 0;
    virtual long __stdcall CreateSample(
        void* p_surface, const void* p_part, unsigned long p_flags, CUnkStreamSample** p_sample) = 0; // vtable+0x34
};

// IAMMultiMediaStream
struct CUnkMediaStreams : public CUnkComInterface {
    virtual long __stdcall V0c() = 0;
    virtual long __stdcall GetMediaStream(const CUnkInterfaceId& p_purpose, CUnkComInterface** p_stream) = 0; // 0x10
    virtual long __stdcall V14() = 0;
    virtual long __stdcall V18() = 0;
    virtual long __stdcall V1c() = 0;
    virtual long __stdcall V20() = 0;
    virtual long __stdcall V24() = 0;
    virtual long __stdcall V28() = 0;
    virtual long __stdcall V2c() = 0;
    virtual long __stdcall V30() = 0;
    virtual long __stdcall V34() = 0;
    virtual long __stdcall V38() = 0;
    virtual long __stdcall AddMediaStream(
        void* p_object, const CUnkInterfaceId* p_purpose, unsigned long p_flags, void** p_stream) = 0; // vtable+0x3c
    virtual long __stdcall OpenFile(const unsigned short* p_name, unsigned long p_flags) = 0;          // vtable+0x40
};

// IAMMultiMediaStream (BEBE595C-9A6F-11D0-8FDE-00C04FD9189D)
// GLOBAL: KNIGHTRIDER 0x0061b500
extern const CUnkInterfaceId g_unk0x0061b500 = {{0xbebe595c, 0x11d09a6f, 0xc000de8f, 0x9d18d94f}};

// The class of its object, AMMultiMediaStream (49C47CE5-9BA4-11D0-8212-00C04FC32C45)
// GLOBAL: KNIGHTRIDER 0x0061b580
extern const CUnkInterfaceId g_unk0x0061b580 = {{0x49c47ce5, 0x11d09ba4, 0xc0001282, 0x452cc34f}};

// IDirectDrawMediaStream (F4104FCE-9A70-11D0-8FDE-00C04FD9189D)
// GLOBAL: KNIGHTRIDER 0x0061b5c0
extern const CUnkInterfaceId g_unk0x0061b5c0 = {{0xf4104fce, 0x11d09a70, 0xc000de8f, 0x9d18d94f}};

// The picture of a video (A35FF56A-9FDA-11D0-8FDF-00C04FD9189D)
// GLOBAL: KNIGHTRIDER 0x0061b620
extern const CUnkInterfaceId g_unk0x0061b620 = {{0xa35ff56a, 0x11d09fda, 0xc000df8f, 0x9d18d94f}};

// Its sound (A35FF56B-9FDA-11D0-8FDF-00C04FD9189D)
// GLOBAL: KNIGHTRIDER 0x0061b630
extern const CUnkInterfaceId g_unk0x0061b630 = {{0xa35ff56b, 0x11d09fda, 0xc000df8f, 0x9d18d94f}};

// The program calls functions of other libraries through one pointer.
extern void(__stdcall* g_unk0x006adec0)(void*); // deleting_destructors.cpp
#define IMPORT_CALL(type) (reinterpret_cast<type>(g_unk0x006adec0))

// LIKELY which functions those are, from the arguments.
typedef int(__stdcall* CUnkMultiByteToWideChar)(unsigned int, unsigned long, const char*, int, unsigned short*, int);
typedef long(__stdcall* CUnkCoInitialize)(void*);
typedef long(__stdcall* CUnkCoCreateInstance)(
    const CUnkInterfaceId*, void*, unsigned long, const CUnkInterfaceId*, CUnkMediaStreams**);

struct CUnkTextureType {
    const char* m_name;            // 0x00
    const CUnkTextureType* m_base; // 0x04
};

// The renderer (STRONGLY SUPPORTED, see video_player.h; application_renderer_start.cpp and camera_director_type_constructor.cpp
// have it under the same name). Here it is asked for its DirectDraw (LIKELY: the result is given to AddMediaStream).
class CUnkPixelTexture {
public:
    virtual void Delete(int p_flags);
    virtual const CUnkTextureType* GetType() const;
    void* Unk0x005c02a0();

    bool IsType(const void* p_type) const
    {
        for (const CUnkTextureType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
};

extern int g_unk0x0065d358; // video_surface.cpp

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x005c02a0
// CUnkPixelTexture::Unk0x005c02a0

void* CUnkPixelTexture::Unk0x005c02a0()
{
    return 0;
}
#pragma auto_inline(on)

// As camera_director_type_constructor.cpp has it: 0 when the renderer is of another type.
inline CUnkPixelTexture* AsRenderer(CUnkPixelTexture* p_renderer)
{
    return p_renderer ? (p_renderer->IsType(&g_unk0x0065d358) ? p_renderer : 0) : 0;
}

// The parts of a path, each in memory of its own. The engine's (scene_environment_effect.cpp).
class CUnkSplitPath {
public:
    CUnkSplitPath(const char* p_path); // 0x005692d0
    ~CUnkSplitPath();                  // 0x00569360

    char* m_folder;    // 0x00
    char* m_drive;     // 0x04
    char* m_extension; // 0x08
    char* m_name;      // 0x0c
    char* m_all;       // 0x10
};

inline DaviString WithExtension(const DaviString& p_name, const char* p_extension)
{
    CUnkSplitPath path(p_name.Text());
    return DaviString::Format("%s%s%s%s", path.m_drive, path.m_folder, path.m_name, p_extension);
}

bool Unk0x004815d0(const char* p_path, char* p_found, unsigned int p_size); // numbered_backup_file.cpp: finds the file

template <class T>
inline void ReleaseAndClear(T*& p_object)
{
    if (p_object) {
        p_object->Release();
        p_object = 0;
    }
}

// Opens the .avi file of this name and gets its picture ready for the DirectDraw of the renderer.
// FUNCTION: KNIGHTRIDER 0x004e2470
bool CDaviVideoPlayerPC::Open(const DaviString& p_name, CUnkPixelTexture* p_renderer)
{
    DaviString name(WithExtension(p_name, ".avi"));
    char path[0x200];
    const char* text = name.Text();
    // 0x004815d0 looks the file up in the folders of the prefix of the path ("Prefix not defined." when there is none). The only
    // one seen is "file:", which 0x00419820 defines with the present folder and a number of drives. A path that has a prefix
    // stays as it is. One without a colon, or that begins with a drive and a slash, gets "file:" in front.
    const char* colon = strchr(text, ':');
    if (colon
        && !(colon == text + 1 && isalpha(static_cast<unsigned char>(*text)) && (text[2] == '\\' || text[2] == '/'))) {
        strcpy(path, text);
    }
    else {
        strcpy(path, "file:");
        strcat(path, text);
    }
    char found[0x200];
    if (!Unk0x004815d0(path, found, sizeof(found))) {
        return false;
    }
    unsigned short wide[0x104];
    IMPORT_CALL(CUnkMultiByteToWideChar)(0, 0, found, -1, wide, 0x104);
    IMPORT_CALL(CUnkCoInitialize)(0);
    CUnkMediaStreams* streams = 0;
    if (IMPORT_CALL(CUnkCoCreateInstance)(&g_unk0x0061b580, 0, 1, &g_unk0x0061b500, &streams)) {
        return false;
    }
    // Without a renderer, or with one of another type, this calls a function of a null object: the original does not check.
    void* draw = AsRenderer(p_renderer)->Unk0x005c02a0();
    if (streams->AddMediaStream(draw, &g_unk0x0061b620, 0, 0)) {
        ReleaseAndClear(streams);
        return false;
    }
    if (streams->AddMediaStream(0, &g_unk0x0061b630, 1, 0)) {
        ReleaseAndClear(streams);
        return false;
    }
    if (streams->OpenFile(wide, 0)) {
        ReleaseAndClear(streams);
        return false;
    }
    m_streams = streams;
    if (m_streams->GetMediaStream(g_unk0x0061b620, &m_picture)) {
        ReleaseAndClear(m_streams);
        return false;
    }
    if (m_picture->QueryInterface(g_unk0x0061b5c0, reinterpret_cast<void**>(&m_drawStream))) {
        ReleaseAndClear(m_picture);
        ReleaseAndClear(m_streams);
        return false;
    }
    CUnkSurfaceDescription description;
    description.m_bytes = sizeof(description);
    if (m_drawStream->GetFormat(&description, 0, 0, 0)) {
        ReleaseAndClear(m_drawStream);
        ReleaseAndClear(m_picture);
        ReleaseAndClear(m_streams);
        return false;
    }
    m_width = description.m_width;
    m_height = description.m_height;
    if (m_drawStream->CreateSample(0, 0, 0, &m_sample)) {
        ReleaseAndClear(m_drawStream);
        ReleaseAndClear(m_picture);
        ReleaseAndClear(m_streams);
        return false;
    }
    m_running = false;
    m_ended = false;
    return true;
}
