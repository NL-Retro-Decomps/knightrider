// The node of a track that says how its pieces are put together. All names are ours.

#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "ini_file.h"

DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp

// The engine counts the references of its objects itself.
class CUnkSceneThing {
public:
    virtual ~CUnkSceneThing();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkTrackNode : public CUnkSceneThing {
public:
    virtual void V04(); virtual void V08(); virtual void V0c(); virtual void V10(); virtual void V14();
    virtual void V18(); virtual void V1c(); virtual void V20(); virtual void V24();
    virtual void V28(); virtual void V2c(); virtual void V30(); virtual void V34();
    virtual void V38(); virtual void V3c(); virtual void V40(); virtual void V44();
    virtual void V48(); virtual void V4c(); virtual void V50(); virtual void V54();
    virtual void V58(); virtual void V5c(); virtual void V60(); virtual void V64();
    virtual void V68(); virtual void V6c(); virtual void V70(); virtual void V74();
    virtual void V78(); virtual void V7c(); virtual void V80(); virtual void V84();
    virtual void V88(); virtual void V8c(); virtual void V90(); virtual void V94();
    virtual void V98(); virtual void V9c();
    virtual CDaviRCPtr<CUnkSceneThing> Detach(CUnkSceneThing* p_child); // vtable+0xa0
};

CUnkSceneThing* Unk0x0048e6f0(CUnkTrackNode* p_node, const char* p_name, int p_unk0, int p_unk1);

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0048e6f0
CUnkSceneThing* Unk0x0048e6f0(CUnkTrackNode* p_node, const char* p_name, int p_unk0, int p_unk1)
{
    return 0;
}
#pragma auto_inline(on)

class CUnk0x004aa1c0 {
public:
    void Unk0x004aa1c0(CDaviIniFile* p_file); // settings_loaders.cpp
};

class CUnkBatchMaker {
public:
    bool Unk0x004aa660();

    char m_unk0x00[0x20];
    CUnkTrackNode* m_track; // 0x20
    char m_unk0x24[0x2c - 0x24];
    CUnk0x004aa1c0* m_settings; // 0x2c
    int m_unk0x30;
    CDaviRCPtr<CUnkSceneThing> m_root; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x004aa660
bool CUnkBatchMaker::Unk0x004aa660()
{
    CUnkTrackNode* track = m_track;
    m_root = Unk0x0048e6f0(track, "BatchRoot", 1, 1);
    if (m_root.Get()) {
        m_track->Detach(m_root.Get());
        DaviString text = Unk0x0048df10(m_root.Get());
        CDaviIniFakeFile file("batchRoot", text);
        m_settings->Unk0x004aa1c0(&file);
        return true;
    }
    return false;
}
