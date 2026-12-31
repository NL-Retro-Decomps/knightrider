// Making an effect for a node when nothing under it changes its texture. All the names here are ours.

bool Unk0x005025c0(void* p_unk); // sibling_shapes.cpp

// Counted in the engine's own way: it goes when the last pointer goes.
class CUnkEngineEffect {
public:
    virtual ~CUnkEngineEffect();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkEffectPointer {
public:
    ~CUnkEffectPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkEngineEffect* m_object; // 0x00
};

struct CUnkTextureNode;

struct CUnkTextureEntry {
    void* m_object;           // 0x00
    CUnkTextureEntry* m_next; // 0x04
};

// Only the place of the function in the table matters.
class CUnkEffectMaker {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual CUnkEffectPointer Unk0xa0(CUnkTextureNode* p_node);
};

struct CUnkTextureNode {
    void Unk0x00578d40();

    char m_unk0x00[0x18];
    CUnkEffectMaker* m_maker; // 0x18
    char m_unk0x1c[0xf0 - 0x1c];
    CUnkTextureEntry m_entries; // 0xf0
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00578d40
// CUnkTextureNode::Unk0x00578d40

void CUnkTextureNode::Unk0x00578d40()
{
}
#pragma auto_inline(on)

struct CUnkTwoFlags {
    bool m_first;
    bool m_second;
};

// Its caller (0x00506c10) passes the flags on, this function does not read them.
// FUNCTION: KNIGHTRIDER 0x00506e60
void Unk0x00506e60(CUnkTextureNode* p_node, const bool* p_check, CUnkTwoFlags p_flags)
{
    int count = 0;
    if (*p_check) {
        for (CUnkTextureEntry* entry = &p_node->m_entries; entry; entry = entry->m_next) {
            if (entry->m_object && Unk0x005025c0(entry->m_object)) {
                count++;
            }
        }
    }
    if (count <= 0) {
        p_node->Unk0x00578d40();
        p_node->m_maker->Unk0xa0(p_node);
    }
}
