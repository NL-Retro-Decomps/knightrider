// Taking the skid mark of a key and keeping its reference. CDaviObjectWithRefProp and CDaviObjectRefProp are the game's
// names (from its RTTI), the others are ours.

#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CFixedProperty;

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60();
};

struct CUnkMarkUses {
    int m_unk0x00;
    int m_count;
};

class CUnkMarkUsed {
public:
    virtual void Unk0x00(int p_flags);
    CUnkMarkUses* m_uses;
};

struct CUnkMarkProxy {
    int m_unk0x00[2];
    CUnkMarkUsed* m_used;
};

template <> class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();
    CFixedProperty* m_object;
};

struct CUnkMarkRef {
    __forceinline ~CUnkMarkRef()
    {
        CUnkMarkProxy* proxy = reinterpret_cast<CUnkMarkProxy*>(m_ref.m_object);
        if (proxy) {
            CUnkMarkUsed* used = proxy->m_used;
            if (used && used->m_uses) {
                if (used->m_uses->m_count - 1 == 1) {
                    used->Unk0x00(used->m_uses->m_count - 1);
                }
            }
        }
    }
    CDaviRCPtr<CFixedProperty> m_ref;
};

class CDaviObjectRefProp;

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710();
};

typedef CUnkMarkRef (CDaviObjectWithRefProp::*CUnkGetRef)();

class CUnkMark : public CDaviObjectWithRefProp {
public:
    char m_unk0x00[0x108];
    int m_first;
    int m_second;
};

class CUnkKeyedStore {
public:
    void Unk0x005003e0(int p_key, int p_value);
};

typedef CUnkMark* (CUnkKeyedStore::*CUnkGetMark)(int, int);
class CUnk0x004b5270;

class CUnk0x00509fe0 {
public:
    void* Unk0x00509fe0(CUnk0x004b5270* p_source);
};

struct CUnkSkidSource {
    int m_unk0x00[3];
    CUnk0x004b5270* m_source;
};

class CUnkKeyed {
public:
    virtual void V00();
    virtual int V04();
};

struct CUnkPairOfValues {
    int m_first;
    int m_second;
};

class CUnkSkidHold {
public:
    bool Unk0x00509d90(CUnkKeyed* p_key, CUnkPairOfValues* p_pair, CUnkSkidSource* p_source);
    CDaviRCPtr<CDaviRC> m_ref;
};

// Does not match yet: one register differs in the call of V04.
// FUNCTION: KNIGHTRIDER 0x00509d90
bool CUnkSkidHold::Unk0x00509d90(CUnkKeyed* p_key, CUnkPairOfValues* p_pair, CUnkSkidSource* p_source)
{
    CUnkKeyedStore* store = static_cast<CUnkKeyedStore*>(reinterpret_cast<CUnk0x00509fe0*>(this)->Unk0x00509fe0(p_source->m_source));
    int key = p_key->V04();
    CUnkMark* mark = (store->*reinterpret_cast<CUnkGetMark>(&CUnkKeyedStore::Unk0x005003e0))(key, (int) p_source);
    if (!mark) {
        m_ref = 0;
        return false;
    }
    mark->m_first = p_pair->m_first;
    mark->m_second = p_pair->m_second;
    CDaviRCPtr<CDaviRC> found(reinterpret_cast<CDaviRC*>((mark->*reinterpret_cast<CUnkGetRef>(&CDaviObjectWithRefProp::Unk0x004da710))().m_ref.m_object));
    m_ref = found;
    return true;
}
