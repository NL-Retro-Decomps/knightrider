// The destructor of the effect deformer. The class name is the game's (from its RTTI); the member and helper
// names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

// A counted object without the -1 on its release.
class CUnkPlainDeformer {
public:
    virtual ~CUnkPlainDeformer();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4];
};

struct CUnkHullPartPtr {
    ~CUnkHullPartPtr();

    void* m_object;
};

struct CUnkDeformerRecord {
    int m_unk0x00;
};

class CEffectDeformer : public CDaviGameObject {
public:
    virtual ~CEffectDeformer();

    DaviString m_unk0xc8;
    char m_unk0xcc[0xd0 - 0xc8 - sizeof(DaviString)];
    CDaviRCPtr<CDaviRC> m_unk0xd0;
    char m_unk0xd4[0x18];
    CDaviRCPtr<CUnkPlainDeformer> m_unk0xec;
    DaviArray<CUnkHullPartPtr> m_hulls;        // 0xf0
    DaviArray<CUnkDeformerRecord*> m_records; // 0xfc
};

// FUNCTION: KNIGHTRIDER 0x004ef460
CEffectDeformer::~CEffectDeformer()
{
    int count = m_records.Count();
    for (int i = 0; i < count; i++) {
        delete m_records[i];
        m_records[i] = 0;
    }
}

// SYNTHETIC: KNIGHTRIDER 0x004ef440
// CEffectDeformer::`scalar deleting destructor'
