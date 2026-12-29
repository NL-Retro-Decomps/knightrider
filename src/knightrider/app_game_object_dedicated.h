// The class name CAppGameObjectDedicated is the game's (from its RTTI). The other names are ours.
// The size is what the program passes to operator new.

#ifndef APP_GAME_OBJECT_DEDICATED_H
#define APP_GAME_OBJECT_DEDICATED_H

class CAppGameObjectDedicatedType;

// A node of an intrusive list, and whoever holds the head of one.
struct CUnkListNode {
    int m_unk0x00;
    CUnkListNode* m_next;     // 0x04
    CUnkListNode* m_previous; // 0x08
};

struct CUnkListHolder {
    void Put(CUnkListNode* p_node, bool p_add)
    {
        if (p_add) {
            if (!m_head) {
                p_node->m_next = 0;
                p_node->m_previous = 0;
                m_head = p_node;
                return;
            }
            p_node->m_next = m_head;
            p_node->m_previous = 0;
            m_head->m_previous = p_node;
            m_head = p_node;
        }
        else {
            CUnkListNode* previous = p_node->m_previous;
            CUnkListNode* next = p_node->m_next;
            if (previous) {
                previous->m_next = next;
            }
            if (next) {
                next->m_previous = previous;
            }
            if (p_node == m_head) {
                m_head = next;
            }
        }
    }

    char m_unk0x00[0x30];
    CUnkListNode* m_head; // 0x30
};

class CAppGameObjectDedicated {
public:
    CAppGameObjectDedicated(void* p_unk, CAppGameObjectDedicatedType* p_type);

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
    virtual bool V3c();

    void Unk0x00529e60();

    void Unk0x004b7b40(bool p_value);

private:

    char m_unk0x04[0x34 - 0x04];
    CUnkListHolder* m_fallback; // 0x34
    char m_unk0x38[0x48 - 0x38];
    CUnkListNode m_node; // 0x48
    char m_unk0x54[0xa0 - 0x54];
    CUnkListHolder* m_holder; // 0xa0
    char m_unk0xa4[0xac - 0xa4];
    bool m_listed; // 0xac
    char m_unk0xad[0x138 - 0xad];

public:
    virtual ~CAppGameObjectDedicated();
};

#endif
