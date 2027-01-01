// Which of the colours a painted object of the scene takes: the text of its node has the number. The words "CarLook" and
// "ColorIndex" are the game's, the names are ours.

#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnk0x00530cd0;
const char* Unk0x0048df90(CUnk0x00530cd0* p_from); // leaf_methods_eleven.cpp: the text of a node

class CUnkTextRange {
public:
    CUnkTextRange(const char* p_text); // tiny_methods2.cpp

    const char* m_begin;
    const char* m_at;
    int m_unk0x08;
};

class CUnkTextPart {
public:
    bool Unk0x004dff40(const char* p_section, unsigned int p_key, const char* p_default, DaviString& p_part); // medium_passers.cpp
};

// As 0x0048e3d0 (scene_node_texts.cpp).
static inline DaviString ReadNode(CUnk0x00530cd0* p_node, const char* p_section, const char* p_key, const char* p_default)
{
    const char* text = Unk0x0048df90(p_node);
    if (text && *text) {
        CUnkTextRange range(text);
        DaviString part;
        reinterpret_cast<CUnkTextPart*>(&range)->Unk0x004dff40(
            p_section, reinterpret_cast<unsigned int>(p_key), p_default, part);
        return part;
    }
    return p_default;
}

class CUnkSceneObject {
public:
    virtual ~CUnkSceneObject();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkScaler {
public:
    int Unk0x0048d2e0(CDaviRCPtr<CUnkSceneObject> p_object);

    char m_unk0x00[0x24];
    void* m_scales; // 0x24
    int m_count;    // 0x28
};

// The number in the text counts from 1. One that is too high stands for the first colour, and -1 is none.
// FUNCTION: KNIGHTRIDER 0x0048d2e0
int CUnkScaler::Unk0x0048d2e0(CDaviRCPtr<CUnkSceneObject> p_object)
{
    DaviString text = ReadNode(reinterpret_cast<CUnk0x00530cd0*>(p_object.Get()), "CarLook", "ColorIndex", "");
    if (text.Length() > 0) {
        int index = text.ToInt() - 1;
        if (index == -1) {
            return index;
        }
        if (index >= 0 && index < m_count) {
            return index;
        }
        if (m_count == 0) {
            return -1;
        }
        return 0;
    }
    return -1;
}
