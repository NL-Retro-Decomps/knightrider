// The constructors of a target, a standing camera and that camera's target. The class names are the game's (from its RTTI); the
// members are ours.

#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type);
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4 - 4];
};

extern const char* g_unk0x00631e40;
extern const char* g_unk0x00631e44;
extern const char* g_unk0x00631e50;

class CGOTargetType;
class CStaticCameraType;

class CGOTarget : public CDaviGameObject {
public:
    CGOTarget(void* p_name, CGOTargetType* p_type);
    virtual ~CGOTarget();

    DaviString m_unk0xc4;
    DaviString m_unk0xc8;
    int m_unk0xcc;
};

// FUNCTION: KNIGHTRIDER 0x004334f0
CGOTarget::CGOTarget(void* p_name, CGOTargetType* p_type)
    : CDaviGameObject(p_name, p_type), m_unk0xc4(g_unk0x00631e50), m_unk0xcc(0)
{
}

class CUnkHullObject {
public:
    void AddRef();
    void Release();
};

class CStaticCamera : public CDaviGameObject {
public:
    CStaticCamera(void* p_name, CStaticCameraType* p_type);
    virtual ~CStaticCamera();

    CDaviRCPtr<CUnkHullObject> m_unk0xc4;
    DaviString m_unk0xc8;
    DaviString m_unk0xcc;
};

// FUNCTION: KNIGHTRIDER 0x00432620
CStaticCamera::CStaticCamera(void* p_name, CStaticCameraType* p_type)
    : CDaviGameObject(p_name, p_type), m_unk0xc8(g_unk0x00631e40)
{
}

class CStaticCameraTargetType;

class CStaticCameraTarget : public CDaviGameObject {
public:
    CStaticCameraTarget(void* p_name, CStaticCameraTargetType* p_type);
    virtual ~CStaticCameraTarget();

    DaviString m_unk0xc4;
};

// FUNCTION: KNIGHTRIDER 0x00432970
CStaticCameraTarget::CStaticCameraTarget(void* p_name, CStaticCameraTargetType* p_type)
    : CDaviGameObject(p_name, p_type), m_unk0xc4(g_unk0x00631e44)
{
}
