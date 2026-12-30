// Building the menu tree of the menu manager. The names are ours.

// The steps are kept under these names (row_growth_and_walks.cpp, menu_tree_add.cpp,
// leaf_methods_three.cpp, small_updates.cpp).
class CUnkItemKeeper {
public:
    void Unk0x0051c3a0(int p_unk0, int p_unk1);
};

class CUnkBranchList {
public:
    void Unk0x0051c4b0(int p_first, int p_second, int p_third);
};

class CUnkLastDropper {
public:
    void Unk0x0051c590();
};

class CRaceMenuWindowTree;

class CUnkTreeOwner {
public:
    CRaceMenuWindowTree* Unk0x0051c470(int p_unk0, int p_unk1, int p_unk2);
};

class CAppMenuManager {
public:
    void Unk0x0053ad80();

    void Root(int p_unk0, int p_unk1)
    {
        reinterpret_cast<CUnkItemKeeper*>(this)->Unk0x0051c3a0(p_unk0, p_unk1);
    }
    void Branch(int p_first, int p_second, int p_third)
    {
        reinterpret_cast<CUnkBranchList*>(this)->Unk0x0051c4b0(p_first, p_second, p_third);
    }
    void Leaf(int p_unk0, int p_unk1, int p_unk2)
    {
        reinterpret_cast<CUnkTreeOwner*>(this)->Unk0x0051c470(p_unk0, p_unk1, p_unk2);
    }
    void Up() { reinterpret_cast<CUnkLastDropper*>(this)->Unk0x0051c590(); }
};

// FUNCTION: KNIGHTRIDER 0x0053ad80
void CAppMenuManager::Unk0x0053ad80()
{
    Root(2, -1);
    Branch(4, 3, -1);
    Branch(5, 10, -1);
    Branch(4, 11, 0);
    Up();
    Branch(9, 7, 0);
    Branch(4, 8, 0);
    Branch(4, 11, 0);
    Up();
    Up();
    Up();
    Up();
    Branch(10, 7, 2);
    Branch(4, 8, 2);
    Branch(4, 11, 2);
    Up();
    Up();
    Up();
    Branch(6, 9, -1);
    Branch(4, 8, 1);
    Branch(4, 11, 2);
    Up();
    Up();
    Up();
    Branch(7, 5, -1);
    Up();
    Branch(8, 6, -1);
    Leaf(19, 16, -1);
    Leaf(20, 17, -1);
    Leaf(21, 18, -1);
    Up();
    Up();
}
