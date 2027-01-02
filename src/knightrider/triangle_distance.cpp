// How far a triangle is. All names are ours.

#include <math.h>

struct CUnkTriple3 {
    float SquaredLength() const { return m_x * m_x + m_y * m_y + m_z * m_z; }
    float Dot(const CUnkTriple3& p_other) const { return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z; }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// The square of the distance between the origin and the nearest point of a triangle, which has a corner and the two
// sides from there. The nearest point is the corner + *p_first * the first side + *p_second * the second side. That
// point is first looked for in the whole plane; the signs of its two numbers, and whether their sum is above one, tell
// which side or corner of the triangle is the nearest when the point is outside it.
// FUNCTION: KNIGHTRIDER 0x006085b0
float Unk0x006085b0(const CUnkTriple3* p_triangle, float* p_first, float* p_second)
{
    CUnkTriple3 corner = p_triangle[0];
    CUnkTriple3 first = p_triangle[1];
    CUnkTriple3 second = p_triangle[2];
    float firstFirst = first.SquaredLength();
    float firstSecond = second.Dot(first);
    float secondSecond = second.SquaredLength();
    float cornerFirst = corner.Dot(first);
    float cornerSecond = corner.Dot(second);
    float square = corner.Dot(corner);
    float whole = (float) fabs(firstFirst * secondSecond - firstSecond * firstSecond);
    *p_first = firstSecond * cornerSecond - secondSecond * cornerFirst;
    *p_second = firstSecond * cornerFirst - firstFirst * cornerSecond;

    if (*p_first + *p_second <= whole) {
        if (*p_first < 0.0f) {
            if (*p_second < 0.0f) {
                if (cornerFirst < 0.0f) {
                    *p_second = 0.0f;
                    if (-cornerFirst >= firstFirst) {
                        *p_first = 1.0f;
                        return (float) fabs(firstFirst + 2.0f * cornerFirst + square);
                    }
                    else {
                        *p_first = -cornerFirst / firstFirst;
                        return (float) fabs(cornerFirst * *p_first + square);
                    }
                }
                else {
                    *p_first = 0.0f;
                    if (cornerSecond >= 0.0f) {
                        *p_second = 0.0f;
                    }
                    else if (-cornerSecond >= secondSecond) {
                        *p_second = 1.0f;
                        return (float) fabs(secondSecond + 2.0f * cornerSecond + square);
                    }
                    else {
                        *p_second = -cornerSecond / secondSecond;
                        return (float) fabs(cornerSecond * *p_second + square);
                    }
                }
            }
            else {
                *p_first = 0.0f;
                if (cornerSecond >= 0.0f) {
                    *p_second = 0.0f;
                }
                else if (-cornerSecond >= secondSecond) {
                    *p_second = 1.0f;
                    return (float) fabs(secondSecond + 2.0f * cornerSecond + square);
                }
                else {
                    *p_second = -cornerSecond / secondSecond;
                    return (float) fabs(cornerSecond * *p_second + square);
                }
            }
        }
        else if (*p_second < 0.0f) {
            *p_second = 0.0f;
            if (cornerFirst >= 0.0f) {
                *p_first = 0.0f;
            }
            else if (-cornerFirst >= firstFirst) {
                *p_first = 1.0f;
                return (float) fabs(firstFirst + 2.0f * cornerFirst + square);
            }
            else {
                *p_first = -cornerFirst / firstFirst;
                return (float) fabs(cornerFirst * *p_first + square);
            }
        }
        else {
            float scale = 1.0f / whole;
            *p_first *= scale;
            *p_second *= scale;
            return (float) fabs(*p_first * (firstFirst * *p_first + firstSecond * *p_second + 2.0f * cornerFirst)
                + *p_second * (firstSecond * *p_first + secondSecond * *p_second + 2.0f * cornerSecond) + square);
        }
    }
    else {
        float from;
        float to;
        float above;
        float below;
        if (*p_first < 0.0f) {
            from = firstSecond + cornerFirst;
            to = secondSecond + cornerSecond;
            if (to > from) {
                above = to - from;
                below = firstFirst - 2.0f * firstSecond + secondSecond;
                if (above >= below) {
                    *p_first = 1.0f;
                    *p_second = 0.0f;
                    return (float) fabs(firstFirst + 2.0f * cornerFirst + square);
                }
                else {
                    *p_first = above / below;
                    *p_second = 1.0f - *p_first;
                    return (float) fabs(secondSecond + 2.0f * cornerSecond + square - above * *p_first);
                }
            }
            else {
                *p_first = 0.0f;
                if (to <= 0.0f) {
                    *p_second = 1.0f;
                    return (float) fabs(secondSecond + 2.0f * cornerSecond + square);
                }
                else if (cornerSecond >= 0.0f) {
                    *p_second = 0.0f;
                }
                else {
                    *p_second = -cornerSecond / secondSecond;
                    return (float) fabs(cornerSecond * *p_second + square);
                }
            }
        }
        else if (*p_second < 0.0f) {
            from = firstSecond + cornerSecond;
            to = firstFirst + cornerFirst;
            if (to > from) {
                above = to - from;
                below = firstFirst - 2.0f * firstSecond + secondSecond;
                if (above >= below) {
                    *p_second = 1.0f;
                    *p_first = 0.0f;
                    return (float) fabs(secondSecond + 2.0f * cornerSecond + square);
                }
                else {
                    *p_second = above / below;
                    *p_first = 1.0f - *p_second;
                    return (float) fabs(firstFirst + 2.0f * cornerFirst + square - above * *p_second);
                }
            }
            else {
                *p_second = 0.0f;
                if (to <= 0.0f) {
                    *p_first = 1.0f;
                    return (float) fabs(firstFirst + 2.0f * cornerFirst + square);
                }
                else if (cornerFirst >= 0.0f) {
                    *p_first = 0.0f;
                }
                else {
                    *p_first = -cornerFirst / firstFirst;
                    return (float) fabs(cornerFirst * *p_first + square);
                }
            }
        }
        else {
            above = (secondSecond + cornerSecond) - (firstSecond + cornerFirst);
            if (above <= 0.0f) {
                *p_first = 0.0f;
                *p_second = 1.0f;
                return (float) fabs(secondSecond + 2.0f * cornerSecond + square);
            }
            else {
                below = firstFirst - 2.0f * firstSecond + secondSecond;
                if (above >= below) {
                    *p_first = 1.0f;
                    *p_second = 0.0f;
                    square = firstFirst + 2.0f * cornerFirst + square;
                }
                else {
                    *p_first = above / below;
                    *p_second = 1.0f - *p_first;
                    return (float) fabs(secondSecond + 2.0f * cornerSecond + square - above * *p_first);
                }
            }
        }
    }
    return (float) fabs(square);
}