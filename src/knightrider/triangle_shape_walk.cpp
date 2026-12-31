// Walks over a node and all below it, for a step that never does anything. The names are ours.

struct CUnkNiType {
    const char* m_name;
    const CUnkNiType* m_base;
};

class CUnkRtti;
extern int g_unk0x0065cdb0;
extern CUnkRtti g_unk0x0065cd78;
extern int g_unk0x0065caa8;
extern int g_unk0x0065d0b0;
extern bool g_unk0x00638380;

class CUnkNiObject {
public:
    virtual void V00();
    virtual const CUnkNiType* V04() const;
    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkNiType* type = V04(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
    char m_unk0x04[0xe4 - 4];
    CUnkNiObject** m_children;
    int m_unk0xe8;
    unsigned int m_count;
};

inline CUnkNiObject* Cast(const void* p_type, CUnkNiObject* p_object)
{
    return p_object ? (p_object->IsKindOf(p_type) ? p_object : 0) : 0;
}

inline bool Join(CUnkNiObject* p_object, void* p_unk)
{
    if (!g_unk0x00638380) {
        return false;
    }
    CUnkNiObject* found = Cast(&g_unk0x0065caa8, p_object);
    if (found) {
        return false;
    }
    if (p_object && p_object->IsKindOf(&g_unk0x0065d0b0)) {
        return false;
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x0048e970
int Unk0x0048e970(CUnkNiObject* p_node, void* p_unk)
{
    int count = 0;
    for (unsigned int i = 0; i < p_node->m_count; i++) {
        CUnkNiObject* node = Cast(&g_unk0x0065cdb0, p_node->m_children[i]);
        if (node) {
            count += Unk0x0048e970(node, p_unk);
        }
        else {
            CUnkNiObject* shape = Cast(&g_unk0x0065cd78, p_node->m_children[i]);
            if (shape) {
                if (Join(shape, p_unk)) {
                    count++;
                }
            }
        }
    }
    return count;
}
