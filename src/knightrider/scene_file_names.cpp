// A counted object that keeps two names and loads the first as a scene file. All names are ours.

#include <string.h>

#include "davi_rc.h"
#include "davi_string.h"

// Counts its references itself. Its release does not mark the count.
class CUnkSceneItem {
public:
    virtual ~CUnkSceneItem();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkSceneItemPointer {
public:
    CUnkSceneItemPointer() : m_object(0) {}
    ~CUnkSceneItemPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    void operator=(CUnkSceneItem* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkSceneItem* m_object; // 0x00
};

// A reader of scene files, of the engine. Its functions are only declared.
class CUnkStream {
public:
    CUnkStream();
    ~CUnkStream();
    bool Unk0x0059a450(const char* p_path);

    char m_unk0x00[0x54];
    CUnkSceneItem** m_objects; // 0x54
    char m_unk0x58[0x98 - 0x58];
};

// VTABLE: KNIGHTRIDER 0x0060e600
class CUnkNamedScene : public CDaviRC {
public:
    CUnkNamedScene(const DaviString& p_path, const DaviString& p_name);

    DaviString m_path;             // 0x08
    DaviString m_name;             // 0x0c
    CUnkSceneItemPointer m_scene;  // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00407350
CUnkNamedScene::CUnkNamedScene(const DaviString& p_path, const DaviString& p_name) : m_path(p_path), m_name(p_name)
{
    if (strcmpi(p_path.Text(), "") != 0) {
        CUnkStream stream;
        stream.Unk0x0059a450(p_path.Text());
        m_scene = stream.m_objects[0];
    }
}
