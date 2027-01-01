// Keeps the objects that are partly transparent for later. NiAlphaAccumulator is the game's name (from its RTTI); the
// texts of the checks and the paths of their files come from the program. The other names are ours.

#include "davi_memory.h"

// The runtime's _assert, under the name of ours that matrix_columns.cpp explains.
void Unk0x00557ae7(const char* p_text, const char* p_file, unsigned int p_line);

// An object in a list, in memory of the pool.
struct CUnkSortedNode {
    void* m_item;               // 0x00
    CUnkSortedNode* m_next;     // 0x04
    CUnkSortedNode* m_previous; // 0x08
};

struct CUnkSortedList {
    void AddTail(void* p_item)
    {
        CUnkSortedNode* node = static_cast<CUnkSortedNode*>(DaviMemory::Get()->Allocate(sizeof(CUnkSortedNode)));
        node->m_item = p_item;
        node->m_next = 0;
        node->m_previous = m_tail;
        if (m_tail) {
            m_tail->m_next = node;
        }
        else {
            m_head = node;
        }
        m_tail = node;
        m_count++;
    }

    int m_count;            // 0x00
    CUnkSortedNode* m_head; // 0x04
    CUnkSortedNode* m_tail; // 0x08
};

struct CUnkAlphaState {
    bool Blends() const { return (m_flags & 1) != 0; }
    // LIKELY: 0x0041a030 keeps an object with this bit out of the lists.
    bool NotSorted() const { return ((m_flags & 0x2000) >> 13) != 0; }

    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14: bit 0 blends (LIKELY: without it 0x0041a030 does nothing), bit 13 see above
    char m_unk0x16[0x1c - 0x16];
    unsigned int m_list; // 0x1c: the list it goes to
};

struct CUnkPropertyState {
    char m_unk0x00[0x08];
    CUnkAlphaState* m_alpha; // 0x08
};

struct CUnkAlphaRenderer {
    CUnkPropertyState* GetPropertyState() const { return m_state; }

    char m_unk0x00[0x0c];
    CUnkPropertyState* m_state; // 0x0c
};

// Sixteen bytes that go from the camera to the object. What they hold is not known.
struct CUnkSixteenBytes {
    int m_unk0x00[4];
};

struct CUnkAlphaObject {
    char m_unk0x00[0xc4];
    CUnkSixteenBytes m_unk0xc4; // 0xc4
};

struct CUnkAlphaCamera {
    void CopyTo(CUnkAlphaObject* p_object) const
    {
        if (!p_object || !m_renderer) {
            Unk0x00557ae7("pkObject && m_spRenderer",
                          "..\\..\\..\\..\\..\\Release\\Libraries\\NiSdk\\Win32\\NiCamera.inl", 0xd2);
        }
        p_object->m_unk0xc4 = m_unk0x230;
    }

    char m_unk0x00[0x1b0];
    CUnkAlphaRenderer* m_renderer; // 0x1b0
    char m_unk0x1b4[0x230 - 0x1b4];
    CUnkSixteenBytes m_unk0x230; // 0x230
};

#define ALPHA_FILE "..\\..\\..\\..\\..\\Release\\Libraries\\NiSdk\\Win32\\NiAlphaAccumulator.inl"

// Only what this function uses; the class with its constructor and bases is in application_renderer_start.cpp.
class NiAlphaAccumulator {
public:
    bool Unk0x0041a030(CUnkAlphaObject* p_object); // virtual: slot 13 of 0x0060ebbc; not declared so here

    char m_unk0x00[0x08];
    CUnkAlphaCamera* m_camera; // 0x08
    CUnkSortedList* m_first;   // 0x0c
    CUnkSortedList* m_second;  // 0x10
    CUnkSortedList* m_third;   // 0x14
    CUnkSortedList* m_fourth;  // 0x18
    char m_unk0x1c[0xfc - 0x1c];
    bool m_unk0xfc; // 0xfc: set by the constructor; bit 13 of the flags only counts when it is set
};

// Puts an object in one of the four lists when the alpha state of the renderer blends. Gives false when it does not, or
// when bit 13 counts and is set.
// FUNCTION: KNIGHTRIDER 0x0041a030
bool NiAlphaAccumulator::Unk0x0041a030(CUnkAlphaObject* p_object)
{
    if (!m_camera) {
        Unk0x00557ae7("m_pkCamera", ALPHA_FILE, 0x25);
    }
    CUnkAlphaRenderer* renderer = m_camera->m_renderer;
    if (!renderer) {
        Unk0x00557ae7("pkRend", ALPHA_FILE, 0x2a);
    }
    if (!renderer->GetPropertyState()) {
        Unk0x00557ae7("pkRend->GetPropertyState()", ALPHA_FILE, 0x2d);
    }
    CUnkAlphaState* alpha = renderer->GetPropertyState()->m_alpha;
    if (alpha && alpha->Blends() && (!m_unk0xfc || !alpha->NotSorted())) {
        m_camera->CopyTo(p_object);
        // A number above 3 puts it in no list, and still gives true.
        switch (alpha->m_list) {
        case 0:
            m_first->AddTail(p_object);
            break;
        case 1:
            m_second->AddTail(p_object);
            break;
        case 2:
            m_third->AddTail(p_object);
            break;
        case 3:
            m_fourth->AddTail(p_object);
            break;
        }
        return true;
    }
    return false;
}
