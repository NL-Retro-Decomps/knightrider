// A list that keeps which entry is selected, in bytes. The names are ours.

#ifndef BYTE_LIST_H
#define BYTE_LIST_H

struct CUnkByteListView {
    char m_unk0x00[0x8c];
    char m_unk0x8c;
};

struct CUnkByteListOwner {
    char m_unk0x00[0x34];
    CUnkByteListView* m_unk0x34;
};

class CUnkByteList {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual bool V05(char p_index); // vtable+0x14
    virtual void V06(char p_index); // vtable+0x18
    virtual void V07(char p_index); // vtable+0x1c

    void Select(char p_index)
    {
        if (p_index != m_current) {
            if (m_unk0x10 && !m_unk0x08->m_unk0x34->m_unk0x8c) {
                V07(p_index);
                V06(p_index);
                m_current = p_index;
            }
            else {
                if (V05(p_index)) {
                    m_previous = m_last;
                    m_last = p_index;
                }
                V06(p_index);
                m_current = p_index;
            }
        }
    }

    char m_unk0x04[0x4];
    CUnkByteListOwner* m_unk0x08; // 0x08
    char m_unk0x0c[0x4];
    char m_unk0x10; // 0x10
    char m_unk0x11[0x1b];
    char m_previous; // 0x2c
    char m_last;     // 0x2d
    char m_current;  // 0x2e
};

#endif