// Asking an object of the scene graph what kind it is, by walking the chain of type records. The names are ours.

class CUnkKind {
public:
    const char* m_name;
    const CUnkKind* m_base; // 0x04
};

class CUnkKindObject {
public:
    virtual ~CUnkKindObject();
    virtual const CUnkKind* GetKind() const; // vtable+0x04

    bool IsKindOf(const void* p_kind) const
    {
        for (const CUnkKind* kind = GetKind(); kind; kind = kind->m_base) {
            if (kind == p_kind) {
                return true;
            }
        }
        return false;
    }

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
    unsigned short m_flags; // 0x14
};

inline CUnkKindObject* CastKind(const void* p_kind, CUnkKindObject* p_object)
{
    return p_object ? (p_object->IsKindOf(p_kind) ? p_object : 0) : 0;
}

class CUnkKindGroup : public CUnkKindObject {
public:
    char m_unk0x18[0xe4 - 0x18];
    CUnkKindObject** m_children; // 0xe4
    char m_unk0xe8[0xec - 0xe8];
    unsigned int m_size; // 0xec
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

// Clears the lowest flag of an object and of everything below it.
// FUNCTION: KNIGHTRIDER 0x005172a0
void Unk0x005172a0(CUnkKindObject* p_object)
{
    p_object->m_flags &= ~1;
    CUnkKindGroup* group = static_cast<CUnkKindGroup*>(CastKind(&g_unk0x0065cdb0, p_object));
    if (group) {
        for (unsigned int i = 0; i < group->m_size; i++) {
            if (group->m_children[i]) {
                Unk0x005172a0(group->m_children[i]);
            }
        }
    }
}
