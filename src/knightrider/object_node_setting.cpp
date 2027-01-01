// Gives a game object its node in the scene. The node gets extra data that points back to the object.
// CDaviGameObjectNiNodeExtraData, CDaviGameObjectSPOSimWait and CDaviGameState are the game's names (from its RTTI),
// NiExtraData is the engine's, the others are ours. SPECULATIVE: that this is a method of CDaviGameObjectSPOSimWait. All kinds
// of game objects call it, so it is LIKELY one of their base.

struct CUnkWalked {
    int m_unk0x00;
    CUnkWalked* m_next; // 0x04
};

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065ad38; // name_links.cpp: the type of the extra data of a game object
extern int g_unk0x0065cdb0;            // name_links.cpp: the type of a group

static inline bool IsIn(const CUnkWalked* p_kind, const void* p_sought)
{
    for (; p_kind; p_kind = p_kind->m_next) {
        if (p_kind == p_sought) {
            return true;
        }
    }
    return false;
}

class CUnkWalker {
public:
    virtual void Unk0x00();
    virtual CUnkWalked* Unk0x04();

    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: whether it is of this type
};

// The engine's own, so only declared to be called.
class NiExtraData {
public:
    NiExtraData(); // 0x005796a0
    virtual ~NiExtraData();

    char m_unk0x04[0x0c];
    NiExtraData* m_next; // 0x10
};

class CDaviGameObjectSPOSimWait;

class CDaviGameObjectNiNodeExtraData : public NiExtraData {
public:
    CDaviGameObjectNiNodeExtraData(int p_value); // twin_copies.cpp
    // The same once more: the original calls it once and has it in place once.
    CDaviGameObjectNiNodeExtraData(CDaviGameObjectSPOSimWait* p_object) : m_value(reinterpret_cast<int>(p_object)) {}
    virtual ~CDaviGameObjectNiNodeExtraData();

    CDaviGameObjectNiNodeExtraData* Next() const { return static_cast<CDaviGameObjectNiNodeExtraData*>(m_next); }

    int m_value; // 0x14: the object
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // trivial_methods.cpp: the first extra data
};

class CUnkNodeText;

class CUnkTextNode {
public:
    void Unk0x0058c4d0(CUnkNodeText* p_text); // file_stream_steps.cpp: adds extra data
};

class CDaviGameState {
public:
    virtual ~CDaviGameState();
    virtual CUnkWalked* GetKind(); // vtable+0x04

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    CDaviGameObjectNiNodeExtraData* FirstData()
    {
        return reinterpret_cast<CDaviGameObjectNiNodeExtraData*>(
            reinterpret_cast<CUnk0x00530cd0*>(this)->Unk0x00530cd0());
    }
    void AddData(CDaviGameObjectNiNodeExtraData* p_data)
    {
        reinterpret_cast<CUnkTextNode*>(this)->Unk0x0058c4d0(reinterpret_cast<CUnkNodeText*>(p_data));
    }

    int m_refs; // 0x04
};

static inline void ForgetObject(CDaviGameState* p_node)
{
    CDaviGameObjectNiNodeExtraData* data = p_node->FirstData();
    while (data) {
        if (reinterpret_cast<CUnkWalker*>(data)->Unk0x0043abd0(reinterpret_cast<const CUnkWalked*>(&g_unk0x0065ad38))) {
            break;
        }
        data = data->Next();
    }
    if (data) {
        data->m_value = 0;
    }
    else {
        p_node->AddData(new CDaviGameObjectNiNodeExtraData(0));
    }
}

static inline void KeepObject(CDaviGameState* p_node, CDaviGameObjectSPOSimWait* p_object)
{
    CDaviGameObjectNiNodeExtraData* data = p_node->FirstData();
    while (data) {
        if (IsIn(reinterpret_cast<CUnkWalker*>(data)->Unk0x04(), &g_unk0x0065ad38)) {
            break;
        }
        data = data->Next();
    }
    if (data) {
        data->m_value = reinterpret_cast<int>(p_object);
    }
    else {
        p_node->AddData(new CDaviGameObjectNiNodeExtraData(p_object));
    }
}

struct CUnkPieceFull;

class CUnkPieceSink {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24(void* p_piece);
    virtual void Unk0x28(void* p_piece);
    virtual void Unk0x2c(void* p_piece);

    void Unk0x004b6db0(CUnkPieceFull* p_piece); // tiny_calls2.cpp: lets go of an object
};

struct CUnkPieceWorld {
    char m_unk0x00[0x64];
    CUnkPieceSink* m_sink; // 0x64
};

// Points to a node and counts that.
struct CUnkNodeReference {
    void operator=(CDaviGameState* p_node)
    {
        if (p_node) {
            p_node->AddRef();
        }
        if (m_node) {
            m_node->Release();
        }
        m_node = p_node;
    }

    CDaviGameState* m_node;
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk);

    char m_unk0x00[0x34];
    CUnkPieceWorld* m_world; // 0x34
    CUnkPieceSink* m_sink;   // 0x38
    int m_kind;              // 0x3c
    char m_unk0x40[0x94 - 0x40];
    bool m_isGroup;           // 0x94
    CUnkNodeReference m_node; // 0x98
};

// Sets the node and how the object takes part, and tells the world of the change.
// FUNCTION: KNIGHTRIDER 0x004b7820
void CDaviGameObjectSPOSimWait::Unk0x004b7820(CDaviGameState* p_node, int p_unk)
{
    if (m_kind != p_unk || m_node.m_node != p_node) {
        if (m_sink) {
            m_sink->Unk0x004b6db0(reinterpret_cast<CUnkPieceFull*>(this));
        }
        CDaviGameState* old = m_node.m_node;
        if (old != p_node) {
            if (old) {
                ForgetObject(old);
            }
            m_node = p_node;
            m_isGroup = p_node ? IsIn(p_node->GetKind(), &g_unk0x0065cdb0) : false;
            if (m_node.m_node) {
                KeepObject(m_node.m_node, this);
            }
        }
        m_kind = p_unk;
        if (m_world) {
            CUnkPieceSink* sink = m_world->m_sink;
            if (sink) {
                m_sink = sink;
                if (m_node.m_node && p_unk) {
                    sink->Unk0x28(this);
                }
            }
        }
    }
}
