// Passing one of the lines of a race, by the name of the line. All names are ours.

#include "davi_string.h"

#include <string.h>

struct CUnkTick;
struct CUnkTimeStamp;

class CUnkScroller {
public:
    void Unk0x00509490(const CUnkTick& p_tick); // leaf_methods_three.cpp
};

class CUnkTimeRecorder {
public:
    void Unk0x00509570(int p_step, const CUnkTimeStamp* p_now); // timed_places.cpp
};

class CUnkLapTimer {
public:
    void Unk0x005094e0(float* p_time); // lap_timer.cpp
};

class CUnkRaceLines {
public:
    void Unk0x00509050(int p_step, DaviString p_line, float* p_time);
};

// FUNCTION: KNIGHTRIDER 0x00509050
void CUnkRaceLines::Unk0x00509050(int p_step, DaviString p_line, float* p_time)
{
    DaviString start("Start");
    DaviString finish("Finish");
    DaviString startFinish("StartFinish");
    DaviString checkPoint("CheckPoint");
    if (!_stricmp(p_line.Text(), start.Text())) {
        reinterpret_cast<CUnkScroller*>(this)->Unk0x00509490(*reinterpret_cast<const CUnkTick*>(p_time));
    }
    else if (!_stricmp(p_line.Text(), finish.Text())) {
        reinterpret_cast<CUnkLapTimer*>(this)->Unk0x005094e0(p_time);
    }
    else if (!_stricmp(p_line.Text(), startFinish.Text())) {
        reinterpret_cast<CUnkLapTimer*>(this)->Unk0x005094e0(p_time);
        reinterpret_cast<CUnkScroller*>(this)->Unk0x00509490(*reinterpret_cast<const CUnkTick*>(p_time));
    }
    else if (!_stricmp(p_line.Text(), checkPoint.Text())) {
        reinterpret_cast<CUnkTimeRecorder*>(this)->Unk0x00509570(
            p_step, reinterpret_cast<const CUnkTimeStamp*>(p_time));
    }
}
