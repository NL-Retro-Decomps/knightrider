// Draws the chunks of the road as the camera sees them. The names are ours.

struct CUnkPlaneSet;
class CUnkBatchTarget;
struct CUnkCamera;

// Counts its own references.
class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();

    void AddRef() { m_refCount++; }
    void Release()
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    int m_refCount; // 0x04
};

struct CUnkStatePtr {
    CUnkStatePtr(const CUnkStatePtr& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkStatePtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    void operator=(CUnkOwnCounted* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkOwnCounted* m_object;
};

// What is drawn with: the renderer of the engine, LIKELY.
class CUnkDrawer {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void v38(), v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c();
    virtual void v70(), v74(), v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98(), v9c(), va0(), va4();
    virtual void va8(), vac(), vb0();
    virtual void Begin(); // 0xb4
    virtual void End();   // 0xb8
    virtual void SetCamera(void* p_place, void* p_turn, void* p_unk0, void* p_unk1, void* p_unk2, void* p_port); // 0xbc

    int m_unk0x04;
    CUnkStatePtr m_state; // 0x08
};

struct CUnkShowingCamera {
    char m_unk0x00[0x84];
    char m_place[0x130 - 0x84];     // 0x84
    char m_unk0x130[0x13c - 0x130]; // 0x130
    char m_unk0x13c[0x148 - 0x13c]; // 0x13c
    char m_unk0x148[0x154 - 0x148]; // 0x148
    char m_planes[0x16c - 0x154];   // 0x154
    char m_port[0x1b0 - 0x16c];     // 0x16c
    CUnkDrawer* m_drawer;           // 0x1b0
};

struct CUnkBatchCounts {
    CUnkBatchCounts() : m_states(0), m_batches(0), m_triangles(0) {}
    void operator=(const CUnkBatchCounts& p_other)
    {
        m_states = p_other.m_states;
        m_batches = p_other.m_batches;
        m_triangles = p_other.m_triangles;
    }

    int m_states;    // 0x00
    int m_batches;   // 0x04
    int m_triangles; // 0x08
};

class CUnkChunkSystem {
public:
    void Unk0x004ab0b0(CUnkCamera* p_camera); // chunk_system_sun.cpp: turns the light of the sun
    void Unk0x004aae60(const CUnkPlaneSet* p_view, CUnkBatchTarget* p_target, CUnkBatchCounts* p_counts); // chunk_system_drawing.cpp
};

class CUnkBatchEntries {
public:
    void Unk0x004aadc0(const CUnkPlaneSet* p_view, CUnkBatchTarget* p_target, CUnkBatchCounts* p_counts); // batch_drawing.cpp
};

struct CUnkShowFlags {
    char m_unk0x00[4];
    bool m_sorted; // 0x04
};

class CUnkPlayedVoice;

// The chunks, as leaf_methods_three.cpp knows them.
class CUnkVoiceTaker {
public:
    void Unk0x004ab210(CUnkPlayedVoice* p_camera);

    char m_unk0x00[0x2c];
    CUnkShowFlags* m_flags; // 0x2c
    int m_drawing;          // 0x30: the number of this drawing
    char m_unk0x34[0x38 - 0x34];
    CUnkBatchCounts* m_counts; // 0x38
};

// FUNCTION: KNIGHTRIDER 0x004ab210
void CUnkVoiceTaker::Unk0x004ab210(CUnkPlayedVoice* p_camera)
{
    CUnkShowingCamera* camera = reinterpret_cast<CUnkShowingCamera*>(p_camera);
    CUnkBatchCounts counts;
    m_drawing++;
    reinterpret_cast<CUnkChunkSystem*>(this)->Unk0x004ab0b0(reinterpret_cast<CUnkCamera*>(camera));
    CUnkDrawer* drawer = camera->m_drawer;
    drawer->Begin();
    drawer->SetCamera(camera->m_place, camera->m_unk0x130, camera->m_unk0x13c, camera->m_unk0x148, camera->m_planes, camera->m_port);
    {
        CUnkStatePtr state(drawer->m_state);
        drawer->m_state = 0;
        if (m_flags->m_sorted) {
            reinterpret_cast<CUnkChunkSystem*>(this)->Unk0x004aae60(
                reinterpret_cast<const CUnkPlaneSet*>(camera), reinterpret_cast<CUnkBatchTarget*>(drawer), &counts);
        }
        else {
            reinterpret_cast<CUnkBatchEntries*>(this)->Unk0x004aadc0(
                reinterpret_cast<const CUnkPlaneSet*>(camera), reinterpret_cast<CUnkBatchTarget*>(drawer), &counts);
        }
        drawer->m_state = state.m_object;
        drawer->End();
        *m_counts = counts;
    }
}
