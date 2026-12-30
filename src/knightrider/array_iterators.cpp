// The two helpers that the compiler writes to build and destroy an array of objects. They are here once for the
// whole program. The class only makes the compiler write them, and its name is ours.

class CUnkArrayItem {
public:
    CUnkArrayItem();
    ~CUnkArrayItem();

    int m_unk0x00;
};

struct CUnkArrayOwner {
    CUnkArrayOwner();
    ~CUnkArrayOwner();

    CUnkArrayItem m_items[4];
};

// SYNTHETIC: KNIGHTRIDER 0x00401000
// `vector constructor iterator'

// SYNTHETIC: KNIGHTRIDER 0x00401060
// `vector destructor iterator'

CUnkArrayOwner::CUnkArrayOwner()
{
}

CUnkArrayOwner::~CUnkArrayOwner()
{
}
