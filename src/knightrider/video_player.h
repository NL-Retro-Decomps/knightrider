#ifndef VIDEO_PLAYER_H
#define VIDEO_PLAYER_H

// The video player. CDaviVideoPlayerPC is the game's name (from its RTTI), the others are ours.

#include "davi_rc.h"

class CUnkPixelTexture;
class DaviString;
struct CUnkComInterface;
struct CUnkDrawStream;
struct CUnkMediaStreams;
struct CUnkStreamSample;

// Its functions are in video_opening.cpp, small_vector_math.cpp, sibling_shapes.cpp, video_surface.cpp and
// trivial_methods.cpp, its constructor and destructor in deleting_destructors4.cpp. Those files, except the first, have
// descriptions of their own, with the same places. The RTTI has one more class, CDaviVideoPlayer, between this one and
// CDaviRC; it is left out here because nothing of it was seen.
// What the functions are given is the renderer (STRONGLY SUPPORTED: 0x004e20f0 takes it from the application, at 0x0c, where
// application_renderer_start.cpp has the renderer). Its class keeps the name CUnkPixelTexture, which other files share.
class CDaviVideoPlayerPC : public CDaviRC {
public:
    CDaviVideoPlayerPC();
    virtual ~CDaviVideoPlayerPC();                                             // vtable+0x00: 0x004e2400
    virtual bool Open(const DaviString& p_name, CUnkPixelTexture* p_renderer); // vtable+0x04: 0x004e2470
    virtual void Close();                                                      // vtable+0x08: 0x004e27d0
    virtual void Update();                                                     // vtable+0x0c: 0x004e2820
    virtual void Draw(CUnkPixelTexture* p_renderer);                           // vtable+0x10: 0x004e2880
    virtual bool HasEnded();                                                   // vtable+0x14: 0x004e2930

    // Release, put in place, with a call of DeleteThis and with that in place too (0x004e20f0).
    void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    void DropInPlace()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    bool m_ended;                 // 0x08
    bool m_running;               // 0x09
    int m_width;                  // 0x0c
    int m_height;                 // 0x10
    CUnkMediaStreams* m_streams;  // 0x14
    CUnkComInterface* m_picture;  // 0x18
    CUnkDrawStream* m_drawStream; // 0x1c
    CUnkStreamSample* m_sample;   // 0x20
};

#endif
