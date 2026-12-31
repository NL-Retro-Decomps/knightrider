// Taking the properties of one kind off the objects of a scene. CDaviNiObjectIteratorRemoveProperty is a name of
// the game; the members and the other names are ours.

struct CUnkRtti {
    const char* m_name; // 0x00
    CUnkRtti* m_base;   // 0x04
};

// An object of the engine: counted, and the release leaves the count alone before the delete.
class CUnkEngineObject {
public:
    virtual ~CUnkEngineObject();
    virtual const CUnkRtti* GetKind() const; // 0x04

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkEnginePtr {
public:
    CUnkEnginePtr() : m_object(0) {}
    CUnkEnginePtr& operator=(const CUnkEnginePtr& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_other.m_object;
        return *this;
    }
    CUnkEnginePtr(CUnkEngineObject* p_object)
    {
        m_object = p_object;
        if (m_object) {
            m_object->AddRef();
        }
    }
    CUnkEnginePtr(const CUnkEnginePtr& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        m_object = p_other.m_object;
    }
    ~CUnkEnginePtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkEngineObject* m_object; // 0x00
};

class CUnkSceneObject : public CUnkEngineObject {
public:
    CUnkEnginePtr Unk0x0056aed0(int p_type);
};

extern int g_unk0x0065cea8; // the type of a scene object

static inline bool IsKindIn(const CUnkEngineObject* p_object, const void* p_kind)
{
    for (const CUnkRtti* kind = p_object->GetKind(); kind; kind = kind->m_base) {
        if (kind == p_kind) {
            return true;
        }
    }
    return false;
}

class CDaviNiObjectIteratorRemoveProperty {
public:
    void Unk0x00489eb0(CUnkSceneObject* p_object, void* p_unused);

    char m_unk0x00[0x14];
    int m_type;    // 0x14
    int m_removed; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x00489eb0
void CDaviNiObjectIteratorRemoveProperty::Unk0x00489eb0(CUnkSceneObject* p_object, void* p_unused)
{
    if (p_object && IsKindIn(p_object, &g_unk0x0065cea8)) {
        CUnkEnginePtr removed;
        removed = p_object->Unk0x0056aed0(m_type);
        if (removed.m_object) {
            m_removed++;
        }
    }
}
