// The start of what finds the edges of a shape for its shadow. All names are ours.

struct CUnkEdgeTriangle {
    int m_unk0x00;      // 0x00
    int m_unk0x04;      // 0x04
    int m_unk0x08;      // 0x08
    int m_points[3];    // 0x0c
    int m_unk0x18;      // 0x18
    int m_unk0x1c;      // 0x1c
    int m_unk0x20;      // 0x20
    bool m_unk0x24;     // 0x24
};

struct CUnkEdgeMesh {
    char m_unk0x00[0x34];
    unsigned short m_triangles; // 0x34: how many
};

class CUnkEdgeShape {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c(), v70(), v74();
    virtual void v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98(), v9c(), va0(), va4(), va8(), vac();
    virtual void vb0(), vb4(), vb8();
    virtual void Unk0xbc(int p_triangle, int& p_first, int& p_second, int& p_third); // the numbers of its points

    unsigned short Count() const { return m_mesh->m_triangles; }

    char m_unk0x04[0xe8 - 0x04];
    CUnkEdgeMesh* m_mesh; // 0xe8
};

class CUnkEdgeMaker {
public:
    CUnkEdgeMaker(CUnkEdgeShape* p_shape);

    void Unk0x006063f0(); // not written yet: LIKELY finds the neighbours of each triangle

    CUnkEdgeShape* m_shape;        // 0x00
    int* m_unk0x04;                // 0x04
    int m_unk0x08;                 // 0x08
    int m_unk0x0c;                 // 0x0c
    CUnkEdgeTriangle* m_triangles; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00605e60
CUnkEdgeMaker::CUnkEdgeMaker(CUnkEdgeShape* p_shape)
    : m_shape(p_shape), m_unk0x04(0), m_unk0x08(0), m_unk0x0c(0), m_triangles(0)
{
    m_shape->Unk0x38();
    m_shape->Unk0x3c();
    m_triangles = new CUnkEdgeTriangle[m_shape->Count()];
    for (unsigned int i = 0; i < m_shape->m_mesh->m_triangles; i++) {
        m_triangles[i].m_unk0x00 = 0;
        m_triangles[i].m_unk0x04 = 0;
        m_triangles[i].m_unk0x08 = 0;
        m_triangles[i].m_unk0x18 = 0;
        m_triangles[i].m_unk0x1c = 0;
        m_triangles[i].m_unk0x20 = 0;
        m_triangles[i].m_unk0x24 = false;
        m_shape->Unk0xbc(i, m_triangles[i].m_points[0], m_triangles[i].m_points[1], m_triangles[i].m_points[2]);
    }
    Unk0x006063f0();
    m_unk0x04 = new int[m_shape->Count() * 15 / 10];
}
