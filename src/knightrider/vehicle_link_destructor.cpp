// The destructor of a vehicle's link to an object. The names are ours.

#pragma auto_inline(off)

// CDaviRC, with its DeleteThis only declared: the original calls it in one place.
class CDaviRC {
public:
    virtual ~CDaviRC();

    void DeleteThis();
    void Release()
    {
        if (--m_refs == 0) {
            Destroy();
        }
    }
    void Destroy()
    {
        m_refs = -1;
        delete this;
    }

    int m_refs; // 0x04
};

struct CUnkLinkCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkLinkUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkLinkCount* m_uses; // 0x04
};

class CUnkLinked : public CDaviRC {
public:
    void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    CUnkLinkUsed* m_used; // 0x08
};

class CUnkEntryUsed;
class CDaviObjectWithRefProp;

class CUnkShadowHolders {
public:
    void Unk0x004ab780(CUnkEntryUsed* p_used); // shadow_entries.cpp
};

class CUnkHolderSet {
public:
    void Unk0x004ab6a0(CDaviObjectWithRefProp* p_object); // shadow_holder_add.cpp
};

// The object handed to a link, released like the link does it.
struct CUnkLinkHandle {
    __forceinline ~CUnkLinkHandle()
    {
        if (m_object && m_object->m_used && m_object->m_used->m_uses && m_object->m_used->m_uses->m_count - 1 == 1) {
            m_object->m_used->Unk0x00(1);
        }
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkLinked* m_object; // 0x00
};

class CUnkVehicleLink {
public:
    ~CUnkVehicleLink();

    void Unk0x005167b0(CUnkLinkHandle p_value);

    void Unk0x00516870(void* p_target);

    CUnkLinked* m_object; // 0x00
    void* m_unk0x04;

    CUnkLinkUsed* Used() const
    {
        if (!m_object) {
            return 0;
        }
        return m_object->m_used;
    }
};

// FUNCTION: KNIGHTRIDER 0x00516870
void CUnkVehicleLink::Unk0x00516870(void* p_target)
{
    if (m_object && m_object->m_used && m_unk0x04 != p_target) {
        if (m_unk0x04) {
            static_cast<CUnkShadowHolders*>(m_unk0x04)->Unk0x004ab780(
                reinterpret_cast<CUnkEntryUsed*>(m_object->m_used));
        }
        m_unk0x04 = p_target;
        if (p_target) {
            static_cast<CUnkHolderSet*>(p_target)->Unk0x004ab6a0(reinterpret_cast<CDaviObjectWithRefProp*>(Used()));
        }
    }
}

// Takes another object, and links that one to what the old one was linked to.
// FUNCTION: KNIGHTRIDER 0x005167b0
void CUnkVehicleLink::Unk0x005167b0(CUnkLinkHandle p_value)
{
    void* target = m_unk0x04;
    Unk0x00516870(0);
    if (reinterpret_cast<void*>(&p_value) != this) {
        if (!p_value.m_object || !p_value.m_object->m_used) {
            if (m_object) {
                m_object->Release();
            }
            m_object = 0;
        }
        else {
            p_value.m_object->m_refs++;
            if (m_object) {
                m_object->Release();
            }
            m_object = p_value.m_object;
        }
    }
    Unk0x00516870(target);
}

// FUNCTION: KNIGHTRIDER 0x00516730
CUnkVehicleLink::~CUnkVehicleLink()
{
    if (m_object && m_object->m_used) {
        m_object->Drop();
        m_object = 0;
        Unk0x00516870(0);
    }
    if (m_object && m_object->m_used && m_object->m_used->m_uses && m_object->m_used->m_uses->m_count - 1 == 1) {
        m_object->m_used->Unk0x00(1);
    }
    CUnkLinked* object = m_object;
    if (object) {
        object->Release();
    }
}

void Unk0x00518390(CUnkVehicleLink* p_first, CUnkVehicleLink* p_last);

// FUNCTION: KNIGHTRIDER 0x00518390
void Unk0x00518390(CUnkVehicleLink* p_first, CUnkVehicleLink* p_last)
{
    for (; p_first != p_last; ++p_first) {
        p_first->~CUnkVehicleLink();
    }
}
