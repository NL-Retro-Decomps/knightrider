// Draws one shape with its properties. MasterPropertyAccumulator is the game's name (from its RTTI), the others are
// ours.

class CUnkOwnCounted {
public:
    void AddRef() { m_refs++; }
    void Unk0x00403d90();
    void* m_vtable;
    int m_refs;
};

struct CUnkNiType {
    const char* m_name;
    const CUnkNiType* m_base;
};

extern int g_unk0x0065caa8;
extern int g_unk0x0065d0b0;

class CFixedPropIntList {
public:
    unsigned int Unk0x00556ea0();
};

class CUnkShapeProperty {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    char m_unk0x04[0x30];
    CUnkShapeProperty* m_next;
};

class CUnkShape {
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
    CUnkShapeProperty* First()
    {
        return reinterpret_cast<CUnkShapeProperty*>(reinterpret_cast<CFixedPropIntList*>(this)->Unk0x00556ea0());
    }
    char m_unk0x04[0x18];
    int m_place[17];
    int m_bound[34];
    int m_model;
    int m_skin;
};

class CUnkOwnPointer {
public:
    void operator=(CUnkOwnCounted* p)
    {
        if (p) {
            p->AddRef();
        }
        if (m_object) {
            m_object->Unk0x00403d90();
        }
        m_object = p;
    }
    CUnkOwnCounted* m_object;
};

class CUnkDrawer {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9c();
    virtual void Va0();
    virtual void Va4();
    virtual void Va8();
    virtual void Vac();
    virtual void Vb0();
    virtual void Vb4();
    virtual void Vb8();
    virtual void Vbc();
    virtual void Vc0(int p_model, int p_skin, void* p_bound, void* p_place);
    virtual void Vc4();
    virtual void Vc8();
    virtual void Vcc(int p_model, int p_skin, void* p_bound, void* p_place);
    int m_unk0x04[2];
    CUnkOwnPointer m_state;
    CUnkOwnPointer m_effect;
};

class CUnkPainter {
public:
    void Unk0x00570a80(CUnkShape* p_shape);
    char m_unk0x00[0x1b0];
    CUnkDrawer* m_drawer;
};

class MasterPropertyAccumulator {
public:
    bool Unk0x0060a150(CUnkShape* p_shape);
    int m_unk0x00[2];
    CUnkPainter* m_painter;
    CUnkOwnCounted* m_state;
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00570a80
// CUnkPainter::Unk0x00570a80
void CUnkPainter::Unk0x00570a80(CUnkShape* p_shape)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0060a150
bool MasterPropertyAccumulator::Unk0x0060a150(CUnkShape* p_shape)
{
    CUnkDrawer* drawer = m_painter->m_drawer;
    drawer->m_state = m_state;
    drawer->m_effect = 0;
    m_painter->Unk0x00570a80(p_shape);
    for (CUnkShapeProperty* property = p_shape->First(); property; property = property->m_next) {
        property->V44();
    }
    if (p_shape) {
        if (p_shape->IsKindOf(&g_unk0x0065d0b0)) {
            drawer->Vc0(p_shape->m_model, p_shape->m_skin, p_shape->m_bound, p_shape->m_place);
        }
        else if (p_shape->IsKindOf(&g_unk0x0065caa8)) {
            drawer->Vcc(p_shape->m_model, p_shape->m_skin, p_shape->m_bound, p_shape->m_place);
        }
    }
    return true;
}
