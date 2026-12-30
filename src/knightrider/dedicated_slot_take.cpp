// Taking the first object of a row that is not in use yet, and putting it to work. All names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CAppGameObjectDedicated {
public:
    void Unk0x004b7b40(bool p_value); // small_defaults.cpp
};

class CLeaf0x004a6a80 {
public:
    int* Unk0x004a6a80(int p_index); // leaf_getters_50.cpp: the item of a row
};

struct CUnkDedicatedBody {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
    char m_unk0x16[0xac - 0x16];
    bool m_inUse;           // 0xac
};

struct CUnkDedicatedObject {
    char m_unk0x00[0x94];
    bool m_hasBody;            // 0x94
    CUnkDedicatedBody* m_body; // 0x98
    char m_unk0x9c[0xac - 0x9c];
    bool m_inUse;              // 0xac
};

class CUnkDedicatedRef : public CDaviRC {
public:
    CUnkDedicatedObject* m_object; // 0x08
};

struct CUnkDedicatedRow {
    CUnkDedicatedRef** m_items;
    int m_count;
    int m_capacity;
};

class CUnkDedicatedPool {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38();
    virtual void Unk0x3c(CDaviRCPtr<CDaviRC> p_item, void* p_unk); // 0x3c

    void Unk0x00426370(void* p_unk);

    char m_unk0x04[0xd8 - 4];
    CUnkDedicatedRow m_row; // 0xd8
};

// FUNCTION: KNIGHTRIDER 0x00426370
void CUnkDedicatedPool::Unk0x00426370(void* p_unk)
{
    for (int i = 0; i < m_row.m_count; i++) {
        CUnkDedicatedRef* ref = m_row.m_items[i];
        if (ref && ref->m_object && !ref->m_object->m_inUse) {
            reinterpret_cast<CAppGameObjectDedicated*>(m_row.m_items[i]->m_object)->Unk0x004b7b40(true);
            CUnkDedicatedObject* object = m_row.m_items[i]->m_object;
            CUnkDedicatedBody* body = object->m_hasBody ? object->m_body : 0;
            body->m_flags &= ~1;
            Unk0x3c(*reinterpret_cast<CDaviRCPtr<CDaviRC>*>(
                        reinterpret_cast<CLeaf0x004a6a80*>(&m_row)->Unk0x004a6a80(i)),
                p_unk);
            return;
        }
    }
}
