// The destructor of CAppMissionCompiler. The class name is the game's (from its RTTI); the other names are ours.
// The class is declared here as far as the destructor reaches; see mission_compiler.h.

// Without a body, so that Release stays a call.
class CDaviRC {
public:
    void Release();

    virtual ~CDaviRC();

    int m_refs; // 0x04
};

class CFixedProperty;
template <class T>
class CDaviRCPtr;
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    void* m_object;
};

namespace Daemon {
class CCompiler {
public:
    virtual ~CCompiler();

    char m_unk0x04[0x7c - 4];
};
} // namespace Daemon

class CAppMissionCompiler;
extern CAppMissionCompiler* g_unk0x00659464; // mission_compiler.cpp

// The lists that are emptied through their own function, declared as a whole.
struct CUnkAttachedPtr {
    ~CUnkAttachedPtr();

    void* m_object;
};

template <class T>
class DaviArray;

template <>
class DaviArray<CUnkAttachedPtr> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    CUnkAttachedPtr* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

// As in davi_array.h: in a template the end of an item can stay a call of its deleting destructor.
template <class T>
inline void DestroyItems(T* p_from, T* p_end)
{
    for (; p_from != p_end; p_from++) {
        p_from->~T();
    }
}

// A list that destroys its elements itself.
struct CUnkAttachedRows {
    ~CUnkAttachedRows()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkAttachedPtr* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

struct CUnkChunkPart;
void Unk0x004b3f10(CUnkChunkPart* p_first, CUnkChunkPart* p_last); // race_chunk_destructor.cpp

struct CUnkPartRows {
    ~CUnkPartRows()
    {
        Unk0x004b3f10(reinterpret_cast<CUnkChunkPart*>(m_items), reinterpret_cast<CUnkChunkPart*>(m_items + m_count));
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    void** m_items; // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// The object behind a proxy, and what stands between them.
class CUnkCompilerTarget {
public:
    virtual void Delete(int p_flags);

    CDaviRC* m_proxy; // 0x04
};

class CUnkCompilerProxy : public CDaviRC {
public:
    CUnkCompilerTarget* m_object; // 0x08
};

// Has the object behind a proxy deleted when only one other still keeps it.
inline void DropLast(CUnkCompilerProxy* p_proxy)
{
    if (p_proxy && p_proxy->m_object) {
        CUnkCompilerTarget* object = p_proxy->m_object;
        if (object->m_proxy && object->m_proxy->m_refs - 1 == 1) {
            object->Delete(1);
        }
    }
}

struct CUnkCompilerTargetPointer {
    ~CUnkCompilerTargetPointer()
    {
        DropLast(m_proxy);
        if (m_proxy) {
            m_proxy->Release();
        }
    }

    CUnkCompilerProxy* m_proxy; // 0x00
};

struct CUnkCompilerFirstPointer {
    ~CUnkCompilerFirstPointer() { DropLast(reinterpret_cast<CUnkCompilerProxy*>(m_proxy.m_object)); }

    CDaviRCPtr<CFixedProperty> m_proxy; // 0x00
};

class CAppMissionCompiler : public Daemon::CCompiler {
public:
    virtual ~CAppMissionCompiler();

    DaviArray<CUnkAttachedPtr> m_attached; // 0x7c
    CUnkCompilerFirstPointer m_first;      // 0x88
    CUnkCompilerTargetPointer m_second;    // 0x8c
    CUnkCompilerTargetPointer m_third;     // 0x90
    CUnkAttachedRows m_fourth;             // 0x94
    CUnkAttachedRows m_fifth;              // 0xa0
    CUnkPartRows m_parts;                  // 0xac
};

// The depth was found by trying: with it the rows call the deleting destructor of their elements.
#pragma inline_depth(1)
// FUNCTION: KNIGHTRIDER 0x004374a0
CAppMissionCompiler::~CAppMissionCompiler()
{
    g_unk0x00659464 = 0;
}

// SYNTHETIC: KNIGHTRIDER 0x00437480
// CAppMissionCompiler::`scalar deleting destructor'
