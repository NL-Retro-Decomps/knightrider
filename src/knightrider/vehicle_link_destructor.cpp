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

class CUnkVehicleLink {
public:
    ~CUnkVehicleLink();

    void Unk0x00516870(void* p_target);

    CUnkLinked* m_object; // 0x00
    void* m_unk0x04;
};

// STUB: KNIGHTRIDER 0x00516870
void CUnkVehicleLink::Unk0x00516870(void* p_target)
{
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
