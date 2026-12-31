#ifndef AI_GOAL_CUTOFF_H
#define AI_GOAL_CUTOFF_H

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// What a held target shares: counted, like CDaviRC. name guessed
struct CUnkSharedCutoff {
	virtual void Unk0x00();

	int m_refs; // 0x04
};

// What a goal holds through its counted pointer. name guessed
struct CUnkHeldTargetCutoff {
	virtual void Unk0x00(int p_others);

	CUnkSharedCutoff* m_shared; // 0x04
};

class CUnkHeldCutoff : public CDaviRC {
public:
	CUnkHeldTargetCutoff* m_target; // 0x08

	void LetGo()
	{
		if (m_target && m_target->m_shared) {
			if (m_target->m_shared->m_refs - 1 == 1) {
				m_target->Unk0x00(1);
			}
		}
	}
};

// The counted pointer, which lets go of the target first.
class CUnkCutoffPtr : public CDaviRCPtr<CUnkHeldCutoff> {
public:
	CUnkCutoffPtr() {}
	~CUnkCutoffPtr()
	{
		if (Get()) {
			(*this)->LetGo();
		}
	}

	void operator=(CUnkHeldCutoff* p_object) { CDaviRCPtr<CUnkHeldCutoff>::operator=(p_object); }
};

class CAIGoalComponent {
public:
	virtual ~CAIGoalComponent();
};

// SYNTHETIC: KNIGHTRIDER 0x00524b20
// CAIGoalCutoff::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00615d34
class CAIGoalCutoff : public CAIGoalComponent {
public:
	CAIGoalCutoff();

	// FUNCTION: KNIGHTRIDER 0x00524e60
	virtual const DaviString& Unk0x00524e60()
	{
		static DaviString s_name("GoalCutoff");
		return s_name;
	}

	char m_unk0x04[0x28 - 4];
	CUnkCutoffPtr m_unk0x28;
};

#endif
