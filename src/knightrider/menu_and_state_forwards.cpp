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
    void Unk0x004140c0(void* p_unk);

private:
    CDaviRCPtr<CUnkStateTarget> Target() const { return m_unk0x0c; }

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

class CUnkHeld : public CDaviRC {
};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // small_methods2.cpp
};

class CAppGameStateMCMessage : public CUnkHeld {
public:
    CAppGameStateMCMessage(); // game_state_constructors.cpp

    char m_unk0x08[0x84 - 8];
};

class CAppSaveGame : public CUnkHeld {
public:
    CAppSaveGame(int p_owner); // leaf_methods_four.cpp

    char m_unk0x08[0x20 - 8];
};

class CMemoryCardGameState : public CUnkHeld {
public:
    CMemoryCardGameState(int p_unk0, CUnkHeld* p_unk1, CUnkHeld* p_unk2, int p_unk3); // game_state_constructors.cpp

    char m_unk0x08[0x4c - 8];
};

struct CUnkSavedProfile {
    char m_unk0x00[0x3ac];
    int m_slot; // 0x3ac
};

struct CUnkSaveRequest {
    int m_unk0x00[2];
    CUnkSavedProfile* m_profile; // 0x08
};

// Placeholders: these are not matched yet. They stay out of line, so that the calls above pair.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x004a5340
CUnkMenuNode* CUnkMenuNode::Unk0x004a5340(void* p_unk, CUnkMenuObject* p_object)
{
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00414200
void CUnkStateOwner414100::Unk0x00414200(void* p_unk)
{
    CUnkSavedProfile* profile = static_cast<CUnkSaveRequest*>(p_unk)->m_profile;
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(
        5, new CMemoryCardGameState(0, new CAppSaveGame(profile->m_slot), new CAppGameStateMCMessage,
                                    profile->m_slot + 0x7c));
}

class CAppGameStateLegalText : public CUnkHeld {
public:
    CAppGameStateLegalText(int p_unk); // game_state_constructors.cpp

    char m_unk0x08[0x38 - 0x08];
};

// FUNCTION: KNIGHTRIDER 0x004140c0
void CUnkStateOwner414180::Unk0x004140c0(void* p_unk)
{
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(3, new CAppGameStateLegalText(reinterpret_cast<int>(p_unk)));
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
