// Two walks over the children of an object that take out those of one type, when a child of another type is
// among them. The names are ours.

class CFixedPropIntList {
public:
    unsigned int Unk0x00556ea0(); // the first child, whatever the return type says
};

class CUnkChildType {
public:
    const char* m_name;
    const CUnkChildType* m_base; // 0x04
};

class CUnkChild {
public:
    virtual void Unk0x00();
    virtual const CUnkChildType* GetType() const; // vtable+0x04

    bool IsKindOf(const CUnkChildType* p_type) const
    {
        for (const CUnkChildType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x04[0x34 - 0x04];
    CUnkChild* m_next; // 0x34
};

class CUnkParent {
public:
    CUnkChild* First() { return reinterpret_cast<CUnkChild*>(reinterpret_cast<CFixedPropIntList*>(this)->Unk0x00556ea0()); }
    void Unk0x0058c610(CUnkChild* p_child);
};

// GLOBAL: KNIGHTRIDER 0x0065a210
CUnkChildType g_unk0x0065a210;

// GLOBAL: KNIGHTRIDER 0x00659fd8
CUnkChildType g_unk0x00659fd8;

// FUNCTION: KNIGHTRIDER 0x004e9f20
bool Unk0x004e9f20(CUnkParent* p_parent)
{
    CUnkChild* child = p_parent->First();
    bool found = false;
    bool removed = false;
    for (; child; child = child->m_next) {
        if (child->IsKindOf(&g_unk0x0065a210)) {
            found = true;
        }
    }
    child = p_parent->First();
    while (child) {
        CUnkChild* take = 0;
        if (child && child->IsKindOf(&g_unk0x00659fd8) && found) {
            take = child;
            removed = true;
        }
        child = child->m_next;
        if (take) {
            p_parent->Unk0x0058c610(take);
        }
    }
    return removed;
}

// FUNCTION: KNIGHTRIDER 0x0052d2c0
bool Unk0x0052d2c0(CUnkParent* p_parent)
{
    CUnkChild* child = p_parent->First();
    bool found = false;
    bool removed = false;
    for (; child; child = child->m_next) {
        if (child->IsKindOf(&g_unk0x0065a210)) {
            found = true;
        }
    }
    child = p_parent->First();
    while (child) {
        CUnkChild* take = 0;
        if (child && child->IsKindOf(&g_unk0x00659fd8) && found) {
            take = child;
            removed = true;
        }
        child = child->m_next;
        if (take) {
            p_parent->Unk0x0058c610(take);
        }
    }
    return removed;
}
