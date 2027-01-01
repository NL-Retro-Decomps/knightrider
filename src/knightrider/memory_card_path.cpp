// Looks for an entry of the memory card by its path. All names are ours.

#include <string.h>

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

class CUnkPathNode {
public:
    virtual void Unk0x00();
    virtual int Unk0x04(); // 0 for a folder

    const char* Name()
    {
        return reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(this)->Unk0x004820c0());
    }

    CUnkPathNode* Unk0x004820d0(const char* p_path, bool p_deep);

    char m_unk0x04[0x14 - 0x04];
    CUnkPathNode** m_entries; // 0x14: only a folder has these
    int m_count;              // 0x18
};

// With p_deep the path may go through folders.
// Does not match yet: the original keeps this, the path and the counter in other registers.
// FUNCTION: KNIGHTRIDER 0x004820d0
CUnkPathNode* CUnkPathNode::Unk0x004820d0(const char* p_path, bool p_deep)
{
    char name[256];
    int i;
    if (p_deep) {
        memset(name, 0, sizeof(name));
        for (i = 0; p_path[i]; i++) {
            if (p_path[i] == '\\' || p_path[i] == '/') {
                p_path = p_path + i + 1;
                for (i = 0; i < m_count; i++) {
                    if (!_strcmpi(name, m_entries[i]->Name()) && !m_entries[i]->Unk0x04()) {
                        return m_entries[i]->Unk0x004820d0(p_path, p_deep);
                    }
                }
                return 0;
            }
            name[i] = p_path[i];
        }
    }
    for (i = 0; i < m_count; i++) {
        if (!_strcmpi(p_path, m_entries[i]->Name())) {
            return m_entries[i];
        }
    }
    return 0;
}
