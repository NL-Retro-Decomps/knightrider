// Two groups of nearly identical functions. All names here are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnkMenuNode;

class CUnkMenuObject : public CDaviRC {};

// As in name_lookups.cpp: the lookup by name.
class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name);
};

class CUnkMenuNode {
public:
    CUnkMenuNode* Unk0x004a5340(void* p_unk, CUnkMenuObject* p_object);
};

// FUNCTION: KNIGHTRIDER 0x00419440
CUnkMenuNode* Unk0x00419440(void* p_unk, CDaviRCPtr<CUnkMenuObject> p_object)
{
    CUnkMenuNode* node = static_cast<CUnkMenuNode*>(reinterpret_cast<CUnk0x004b5270*>(p_object.operator->())->Unk0x004b5270("M_MemoryMenu"));
    return node->Unk0x004a5340(p_unk, p_object.Get());
}

// FUNCTION: KNIGHTRIDER 0x0041b010
CUnkMenuNode* Unk0x0041b010(void* p_unk, CDaviRCPtr<CUnkMenuObject> p_object)
{
    CUnkMenuNode* node = static_cast<CUnkMenuNode*>(reinterpret_cast<CUnk0x004b5270*>(p_object.operator->())->Unk0x004b5270("WinRequesterInGame"));
    return node->Unk0x004a5340(p_unk, p_object.Get());
}

// FUNCTION: KNIGHTRIDER 0x0041b630
CUnkMenuNode* Unk0x0041b630(void* p_unk, CDaviRCPtr<CUnkMenuObject> p_object)
{
    CUnkMenuNode* node = static_cast<CUnkMenuNode*>(reinterpret_cast<CUnk0x004b5270*>(p_object.operator->())->Unk0x004b5270("M_LoadScreen"));
    return node->Unk0x004a5340(p_unk, p_object.Get());
}

// FUNCTION: KNIGHTRIDER 0x0053eff0
CUnkMenuNode* Unk0x0053eff0(void* p_unk, CDaviRCPtr<CUnkMenuObject> p_object)
{
    CUnkMenuNode* node = static_cast<CUnkMenuNode*>(reinterpret_cast<CUnk0x004b5270*>(p_object.operator->())->Unk0x004b5270("MenuNavigation"));
    return node->Unk0x004a5340(p_unk, p_object.Get());
}

class CUnkStateTarget : public CDaviRC {
public:
    void Unk0x0041de70(void* p_unk);

    char m_unk0x08[0x0c];
    bool m_unk0x14;
};

class CUnkStateOwner414100 {
public:
    void Unk0x00414100(void* p_unk);

private:
    CDaviRCPtr<CUnkStateTarget> Target() const { return m_unk0x0c; }
    void Unk0x00414200(void* p_unk);

    char m_unk0x00[0x0c];
    CDaviRCPtr<CUnkStateTarget> m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x00414100
void CUnkStateOwner414100::Unk0x00414100(void* p_unk)
{
    Target()->Unk0x0041de70(p_unk);
    if (Target()->m_unk0x14) {
        Unk0x00414200(p_unk);
    }
}

class CUnkStateOwner414180 {
public:
    void Unk0x00414180(void* p_unk);

private:
    CDaviRCPtr<CUnkStateTarget> Target() const { return m_unk0x0c; }
    void Unk0x004140c0(void* p_unk);

    char m_unk0x00[0x0c];
    CDaviRCPtr<CUnkStateTarget> m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x00414180
void CUnkStateOwner414180::Unk0x00414180(void* p_unk)
{
    Target()->Unk0x0041de70(p_unk);
    if (Target()->m_unk0x14) {
        Unk0x004140c0(p_unk);
    }
}

class CUnkStateOwner414420 {
public:
    void Unk0x00414420(void* p_unk);

private:
    CDaviRCPtr<CUnkStateTarget> Target() const { return m_unk0x0c; }
    void Unk0x004144a0(void* p_unk);

    char m_unk0x00[0x0c];
    CDaviRCPtr<CUnkStateTarget> m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x00414420
void CUnkStateOwner414420::Unk0x00414420(void* p_unk)
{
    Target()->Unk0x0041de70(p_unk);
    if (Target()->m_unk0x14) {
        Unk0x004144a0(p_unk);
    }
}

class CUnkStateOwner414840 {
public:
    void Unk0x00414840(void* p_unk);

private:
    CDaviRCPtr<CUnkStateTarget> Target() const { return m_unk0x0c; }
    void Unk0x004148c0(void* p_unk);

    char m_unk0x00[0x0c];
    CDaviRCPtr<CUnkStateTarget> m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x00414840
void CUnkStateOwner414840::Unk0x00414840(void* p_unk)
{
    Target()->Unk0x0041de70(p_unk);
    if (Target()->m_unk0x14) {
        Unk0x004148c0(p_unk);
    }
}

class CUnkStateOwner418300 {
public:
    void Unk0x00418300(void* p_unk);

private:
    CDaviRCPtr<CUnkStateTarget> Target() const { return m_unk0x0c; }
    void Unk0x00418380(void* p_unk);

    char m_unk0x00[0x0c];
    CDaviRCPtr<CUnkStateTarget> m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x00418300
void CUnkStateOwner418300::Unk0x00418300(void* p_unk)
{
    Target()->Unk0x0041de70(p_unk);
    if (Target()->m_unk0x14) {
        Unk0x00418380(p_unk);
    }
}

// Placeholders: these are not matched yet. They stay out of line, so that the calls above pair.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x004a5340
CUnkMenuNode* CUnkMenuNode::Unk0x004a5340(void* p_unk, CUnkMenuObject* p_object)
{
    return 0;
}

// STUB: KNIGHTRIDER 0x00414200
void CUnkStateOwner414100::Unk0x00414200(void* p_unk)
{
}

// STUB: KNIGHTRIDER 0x004140c0
void CUnkStateOwner414180::Unk0x004140c0(void* p_unk)
{
}

// STUB: KNIGHTRIDER 0x004144a0
void CUnkStateOwner414420::Unk0x004144a0(void* p_unk)
{
}

// STUB: KNIGHTRIDER 0x004148c0
void CUnkStateOwner414840::Unk0x004148c0(void* p_unk)
{
}

// STUB: KNIGHTRIDER 0x00418380
void CUnkStateOwner418300::Unk0x00418380(void* p_unk)
{
}

#pragma auto_inline(on)
