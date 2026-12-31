// The picture that a texture grabs, the way a repeated animation takes its time, a comparison of planes and the steps
// of a spawner. All names are ours but CGOSpawner's, which is the game's (from its RTTI).

#include <math.h>

struct CUnkGrabType {
    const char* m_name;
    const CUnkGrabType* m_base; // 0x04
};

struct CUnkGrabRect {
    int m_left;
    int m_right;
    int m_top;
    int m_bottom;
};

class CUnkGrabbed {
public:
    virtual ~CUnkGrabbed();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkGrabTexture {
public:
    virtual void Delete(int p_flags);
    virtual const CUnkGrabType* GetType() const;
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
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual int Width();                             // 0x54
    virtual int Height();                            // 0x58
    virtual void V5c();
    virtual CUnkGrabbed* Grab(CUnkGrabRect* p_part); // 0x60

    bool IsType(const void* p_type) const
    {
        for (const CUnkGrabType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            Delete(1);
        }
    }

    int m_refs; // 0x04
};

template <class T>
struct CUnkGrabPtr {
    CUnkGrabPtr(T* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    CUnkGrabPtr(const CUnkGrabPtr<T>& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkGrabPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    T* m_object;
};

extern int g_unk0x0065d358; // video_surface.cpp: the type of a texture with a surface

inline CUnkGrabTexture* AsGrabTexture(CUnkGrabTexture* p_texture)
{
    return p_texture ? (p_texture->IsType(&g_unk0x0065d358) ? p_texture : 0) : 0;
}

class CUnkGrabber {
public:
    CUnkGrabPtr<CUnkGrabbed> Unk0x00485300() const;

    char m_unk0x00[0x0c];
    CUnkGrabTexture* m_texture; // 0x0c
};

// The whole picture of the texture.
// FUNCTION: KNIGHTRIDER 0x00485300
CUnkGrabPtr<CUnkGrabbed> CUnkGrabber::Unk0x00485300() const
{
    CUnkGrabTexture* found = AsGrabTexture(m_texture);
    if (found) {
        CUnkGrabPtr<CUnkGrabTexture> texture(found);
        int height = texture.m_object->Height();
        int width = texture.m_object->Width();
        CUnkGrabRect part;
        part.m_left = 0;
        part.m_right = width;
        part.m_top = 0;
        part.m_bottom = height;
        CUnkGrabPtr<CUnkGrabbed> picture(texture.m_object->Grab(&part));
        return picture;
    }
    return 0;
}

class CUnkRepeatedTime {
public:
    float Unk0x004b81c0(float p_time, bool* p_backward) const;

    char m_unk0x00[0x0c];
    float m_length; // 0x0c
    char m_unk0x10[0x1c - 0x10];
    int m_mode; // 0x1c: 0 starts again, 1 turns round, 2 stays
};

// Brings a time past either end back between them.
// Does not match yet: the original keeps the limit in a place of its own.
// FUNCTION: KNIGHTRIDER 0x004b81c0
float CUnkRepeatedTime::Unk0x004b81c0(float p_time, bool* p_backward) const
{
    float length = m_length;
    float limit = length;
    float result = p_time;
    if (p_time > length) {
        result = p_time - length;
        if (result > limit) {
            result = 0.0f;
        }
        switch (m_mode) {
        case 0:
            return result;
        case 1:
            *p_backward = false;
            return length - result;
        case 2:
            return length;
        }
    }
    else if (p_time < 0.0f) {
        result = -p_time;
        if (result > limit) {
            result = 0.0f;
        }
        switch (m_mode) {
        case 0:
            return length - result;
        case 1:
            *p_backward = true;
            return result;
        case 2:
            return 0.0f;
        }
        result = length - result;
    }
    return result;
}

struct CUnkPlane {
    float m_x;
    float m_y;
    float m_z;
    float m_distance;
};

struct CUnkPlaneRow {
    CUnkPlane* m_items; // 0x00
    int m_count;        // 0x04
};

inline const float& Larger(const float& p_a, const float& p_b)
{
    return p_a < p_b ? p_b : p_a;
}

inline float Size(float p_value)
{
    return static_cast<float>(fabs(p_value));
}

inline bool IsNear(float p_a, float p_b)
{
    float b = Size(p_b * 1.01f);
    float a = Size(p_a * 1.01f);
    return Larger(b, a) > Size(p_a - p_b);
}

// Whether a row has a plane that is almost this one.
// Does not match yet: the original compares the larger size with the difference, not the other way round.
// FUNCTION: KNIGHTRIDER 0x00482960
bool Unk0x00482960(const CUnkPlane& p_plane, const CUnkPlaneRow& p_row)
{
    for (int i = 0; i < p_row.m_count; i++) {
        const CUnkPlane& other = p_row.m_items[i];
        if (Size(p_plane.m_x - other.m_x) < 0.05f && Size(p_plane.m_y - other.m_y) < 0.05f
            && Size(p_plane.m_z - other.m_z) < 0.05f
            && (IsNear(p_plane.m_distance, other.m_distance) || Size(p_plane.m_distance - other.m_distance) < 1.0f)) {
            return true;
        }
    }
    return false;
}

struct CUnkSpawnPoint {
    CUnkSpawnPoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkSpawnNode {
    char m_unk0x00[0x50];
    CUnkSpawnPoint m_place; // 0x50
};

class CUnkSpawnBody {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c(bool p_on);
    virtual void V10();
    virtual void V14();
    virtual void V18(const CUnkSpawnPoint& p_place, const CUnkSpawnPoint& p_angles);
};

struct CUnkSpawnPhysics {
    char m_unk0x00[0x14];
    CUnkSpawnBody* m_body; // 0x14
};

struct CUnkSpawnCount {
    int m_unk0x00;
    int m_refs; // 0x04
    int Refs() const { return m_refs; }
};

class CUnkSpawned {
public:
    virtual void Delete(int p_flags);

    CUnkSpawnCount* m_proxy; // 0x04
    char m_unk0x08[0xc4 - 0x08];
    CUnkSpawnPhysics* m_physics; // 0xc4
};

class CUnkSpawnHolder {
public:
    virtual ~CUnkSpawnHolder();

    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs;            // 0x04
    CUnkSpawned* m_object; // 0x08
};

struct CUnkSpawnHandle {
    ~CUnkSpawnHandle() { Leave(); if (m_holder) m_holder->Release(); }
    void Leave()
    {
        if (m_holder && m_holder->m_object) {
            CUnkSpawned* object = m_holder->m_object;
            if (object->m_proxy && object->m_proxy->Refs() - 1 == 1) {
                object->Delete(1);
            }
        }
    }

    CUnkSpawnHolder* m_holder;
};

class CGOSpawner {
public:
    void Unk0x00426410(CUnkSpawnHandle p_object, int p_unk);

    CUnkSpawnNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_hasNode;        // 0x94
    CUnkSpawnNode* m_node; // 0x98
};

// Puts an object above the spawner.
// FUNCTION: KNIGHTRIDER 0x00426410
void CGOSpawner::Unk0x00426410(CUnkSpawnHandle p_object, int p_unk)
{
    CUnkSpawnPoint angles(0.0f, 0.0f, 0.0f);
    CUnkSpawnPoint at = Node()->m_place;
    CUnkSpawnPoint place(at.m_x, at.m_y, at.m_z + 100.0f);
    p_object.m_holder->m_object->m_physics->m_body->V18(place, angles);
    p_object.m_holder->m_object->m_physics->m_body->V0c(true);
}
