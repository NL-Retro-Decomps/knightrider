// Reads the sections material1, material2, ... into the shelf of physical materials. CPhysicalMaterial is the
// game's name (from its RTTI); the other names, the members and the functions are ours.

#include "davi_string.h"
#include "ini_file.h"

class CPhysicalMaterial;

class CUnk0x004d0f80 {
public:
    void* Unk0x004d0f80(const DaviString& p_name);
};

class CUnkMaterialShelf {
public:
    void Unk0x004d1070(CPhysicalMaterial* p_material);
};

class CUnkMaterialReader {
public:
    virtual void Unk0();
    virtual CPhysicalMaterial* MakeMaterial(
        CDaviIniFile* p_file,
        const DaviString& p_name,
        float p_friction,
        float p_elasticity);

    void Unk0x004b5a70(CDaviIniFile* p_file);

    int m_unk0x04;
    CUnk0x004d0f80* m_shelf; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004b5a70
void CUnkMaterialReader::Unk0x004b5a70(CDaviIniFile* p_file)
{
    int number = 1;
    IniSection* section;
    do {
        DaviString key = DaviString::Format("material%d", number);
        section = p_file->FindSection(key.Text());
        if (section) {
            DaviString name = section->ReadString("name", "");
            float friction = section->GetFloat("friction", 0.0f);
            float elasticity = section->GetFloat("elasticity", 0.0f);
            void* found = m_shelf->Unk0x004d0f80(name.Text());
            if (!found) {
                reinterpret_cast<CUnkMaterialShelf*>(m_shelf)->Unk0x004d1070(
                    MakeMaterial(p_file, name, friction, elasticity));
            }
            number++;
        }
    } while (section);
}
