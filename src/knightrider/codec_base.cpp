// The base of the codecs. The class name is the game's (from its RTTI). It is a file of its own because the deleting
// destructor has the destructor put in place here, while CDaviLzssCodec (deleting_destructors4.cpp) calls it.

// SYNTHETIC: KNIGHTRIDER 0x004e2010
// CDaviCodec::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613c3c
class CDaviCodec {
public:
    CDaviCodec();
    virtual ~CDaviCodec();
};

// FUNCTION: KNIGHTRIDER 0x004e2000
CDaviCodec::CDaviCodec()
{
}

// FUNCTION: KNIGHTRIDER 0x004e2030
CDaviCodec::~CDaviCodec()
{
}
