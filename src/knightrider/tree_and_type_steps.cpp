// Steps of vehicles and of a row of rows. CDaviGameState is the game's name (from its RTTI), the others are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkEngineNode;
struct CUnkLevelEvent;
class CDaviIniFile;

// The lighting of a vehicle, as far as it is needed here; vehicle_lighting.h has all of it.
class CVehicleLighting : public CDaviRC {
public:
    CVehicleLighting(CUnkEngineNode* p_node, CDaviIniFile* p_file, const CUnkLevelEvent* p_event);
    virtual ~CVehicleLighting();

    char m_unk0x08[0x0e - 0x08];
    bool m_unk0x0e; // 0x0e
    char m_unk0x0f[0xb0 - 0x0f];
};

struct CUnkDrivenType {
    char m_unk0x00[0x14];
    bool m_unk0x14;
};

class CUnkPartOwner {
public:
    void Unk0x00504730(CDaviIniFile* p_file, const CUnkLevelEvent* p_event);
    bool IsOn() const { return m_unk0x08 || m_type->m_unk0x14; }

    char m_unk0x00[8];
    bool m_unk0x08;
    char m_unk0x09[0x6c - 0x09];
    CUnkDrivenType* m_type; // 0x6c
    char m_unk0x70[0x174 - 0x70];
    CDaviRCPtr<CDaviRC> m_unk0x174;
    char m_unk0x178[0x1a8 - 0x178];
    CDaviRCPtr<CVehicleLighting> m_lighting; // 0x1a8
};

// FUNCTION: KNIGHTRIDER 0x00504730
void CUnkPartOwner::Unk0x00504730(CDaviIniFile* p_file, const CUnkLevelEvent* p_event)
{
    m_lighting = new CVehicleLighting(reinterpret_cast<CUnkEngineNode*>(m_unk0x174.Get()), p_file, p_event);
    m_lighting->m_unk0x0e = IsOn();
}

class CUnkNiObject {
public:
    virtual ~CUnkNiObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviGameState : public CUnkNiObject {
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

struct CUnkTriple32 {
    int m_unk0x00[3];
};

class CUnkTripleRow : public DaviArray<CUnkTriple32> {
};

// The functions that paint the points of a node, which have the node as another type.
class NiNode;
struct CUnkScaleRow;
struct CUnkPreviousScaleRow;
int Unk0x0048d960(CDaviRCPtr<NiNode> p_node, int p_kind, bool p_unk); // vertex_painting.cpp: makes it grey
int Unk0x0048da30( // vertex_painting_by_scales.cpp
    CDaviRCPtr<NiNode> p_node, const CUnkScaleRow& p_scales, int p_kind, bool p_unk);
int Unk0x0048db60( // vertex_painting_by_scales.cpp
    CDaviRCPtr<NiNode> p_node, const CUnkScaleRow& p_scales, const CUnkPreviousScaleRow& p_previousScales, int p_kind,
    bool p_unk);

typedef int (*PaintGrey)(CDaviRCPtr<CDaviGameState> p_node, int p_kind, bool p_unk);
typedef int (*PaintScales)(CDaviRCPtr<CDaviGameState> p_node, const CUnkTripleRow& p_row, int p_kind, bool p_unk);
typedef int (*PaintNewScales)(
    CDaviRCPtr<CDaviGameState> p_node, const CUnkTripleRow& p_row, const CUnkTripleRow& p_old, int p_kind, bool p_unk);

class CUnkTripleHolder {
public:
    void Unk0x005130a0(const CUnkTripleRow& p_other); // row_growth_and_walks.cpp
};

class CUnkRowUser {
public:
    int Unk0x0048d0e0(CDaviRCPtr<CDaviGameState> p_node, const CUnkTripleRow& p_row);

    CDaviRCPtr<CDaviGameState> m_node; // 0x00
    bool m_fresh;                      // 0x04: a node that was not painted yet
    CUnkTripleRow m_row;               // 0x08
    int m_kind;                        // 0x14
    char m_unk0x18[0x34 - 0x18];
};

#pragma auto_inline(off)
// Paints a node by a row of numbers and keeps the row; gives how many objects were changed.
// FUNCTION: KNIGHTRIDER 0x0048d0e0
int CUnkRowUser::Unk0x0048d0e0(CDaviRCPtr<CDaviGameState> p_node, const CUnkTripleRow& p_row)
{
    int changes;
    if (p_node.Get() != m_node.Get()) {
        m_node = p_node;
        m_fresh = true;
    }
    if (m_fresh) {
        reinterpret_cast<PaintGrey>(Unk0x0048d960)(m_node, m_kind, false);
        changes = reinterpret_cast<PaintScales>(Unk0x0048da30)(m_node, p_row, m_kind, false);
        m_fresh = false;
    }
    else {
        changes = reinterpret_cast<PaintNewScales>(Unk0x0048db60)(m_node, p_row, m_row, m_kind, false);
    }
    m_row = p_row;
    return changes;
}
#pragma auto_inline(on)

class CUnkCallee0x004ffad0 {
public:
    void Unk0x004ffad0(int p_unk);

    char m_unk0x00[0xcc];
    CUnkTripleRow* m_rows; // 0xcc
    int m_rowCount;        // 0xd0
    int m_unk0xd4;
    int m_row;          // 0xd8
    CUnkRowUser m_user; // 0xdc
    int m_unk0x110;
    int m_unk0x114;
    char m_holder[0x174 - 0x118];      // 0x118
    CDaviRCPtr<CDaviGameState> m_node; // 0x174
};

// FUNCTION: KNIGHTRIDER 0x004ffad0
void CUnkCallee0x004ffad0::Unk0x004ffad0(int p_unk)
{
    if (m_rowCount > 0 && m_row != p_unk) {
        m_user.Unk0x0048d0e0(m_node, m_rows[p_unk]);
        if (m_unk0x110 == 1) {
            reinterpret_cast<CUnkTripleHolder*>(m_holder)->Unk0x005130a0(m_rows[p_unk]);
        }
        m_row = p_unk;
    }
}
