// Reading the values of an animated property. CDaviGameObjectAnimationPropertyFloatData is the game's name (from its
// RTTI), the others are ours.

#include "davi_array.h"
#include "davi_string.h"
#include "ini_file.h"

int Unk0x004dec40(const char* p_text, char p_separator);                     // tiny_methods2.cpp: the number of parts
DaviString Unk0x004dec70(const char* p_text, char p_separator, int p_index); // text_field.cpp: one part

class CUnkSeparatedText {
public:
    CUnkSeparatedText(const DaviString& p_text); // sibling_shapes.cpp

    int Count() const { return Unk0x004dec40(m_text.Text(), m_separator); }
    DaviString Part(int p_index) const { return Unk0x004dec70(m_text.Text(), m_separator, p_index); }

    DaviString m_text; // 0x00
    char m_separator;  // 0x04
};

class CDaviMenuAnimationRef;

// 0x0060a2f0: the copy of CopyItems for pointers, annotated in davi_menu_animation.cpp.
CDaviMenuAnimationRef** CopyPointers(
    CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end, CDaviMenuAnimationRef** p_to);

// The row of values. The linker kept the growing of a row under other item types (ini_file.cpp).
class CUnkValueRow : public DaviArray<float> {
public:
    void GrowTo(int p_capacity) { reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(p_capacity); }

    void MakeSpace(int p_capacity)
    {
        if (p_capacity > m_capacity) {
            GrowTo(p_capacity);
        }
    }

    // The same, written out.
    void MakeSpaceInPlace(int p_capacity)
    {
        if (p_capacity > m_capacity) {
            float* items = (float*) operator new(p_capacity * sizeof(float));
            CopyPointers(reinterpret_cast<CDaviMenuAnimationRef**>(m_items),
                reinterpret_cast<CDaviMenuAnimationRef**>(m_items + m_count),
                reinterpret_cast<CDaviMenuAnimationRef**>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = p_capacity;
        }
    }

    void Push(const float& p_value)
    {
        if (m_count + 1 > m_capacity) {
            GrowTo(reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) float(p_value);
        m_count++;
    }

    // The same, with the new capacity worked out in place.
    void PushInPlace(const float& p_value)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            GrowTo(capacity);
        }
        new (m_items + m_count) float(p_value);
        m_count++;
    }
};

// batched_deleting_destructors.cpp has the class with its base and its destructor; the layouts agree.
class CDaviGameObjectAnimationPropertyFloatData {
public:
    void VUnk0x04(IniSection* p_section, int p_unk);

    char m_unk0x00[0x20];
    CUnkValueRow m_values; // 0x20
};

// Reads the values from the letters of ValuesAZ, where a to z and A to Z stand for 0 to 1 in steps of 0.04, and then from
// the numbers of Values. Parts of Values that are no number are skipped.
// Quirk of the original: the row is emptied before Values is read, also when that setting is not there, so what the
// letters gave is always lost.
// That both halves are blocks was found by trying forms: it gives the places on the stack of the original.
// FUNCTION: KNIGHTRIDER 0x004b8800
void CDaviGameObjectAnimationPropertyFloatData::VUnk0x04(IniSection* p_section, int p_unk)
{
    {
        DaviString letters = p_section->ReadString("ValuesAZ", "");
        if (letters.Length() != 0) {
            m_values.Clear(false);
            m_values.MakeSpace(letters.Length());
            for (unsigned int i = 0; i < letters.Length(); i++) {
                unsigned char letter = letters.At(i);
                if (letter >= 'a' && letter <= 'z') {
                    m_values.Push((letter - 'a') * 0.04f);
                }
                else if (letter >= 'A' && letter <= 'Z') {
                    m_values.Push((letter - 'A') * 0.04f);
                }
            }
        }
    }
    {
        DaviString text = p_section->ReadString("Values", "");
        CUnkSeparatedText parts(text);
        m_values.Clear(false);
        m_values.MakeSpaceInPlace(parts.Count());
        for (int i = 0; i < parts.Count(); i++) {
            if (parts.Part(i).IsFloat()) {
                m_values.PushInPlace(parts.Part(i).ToFloat());
            }
        }
    }
}
