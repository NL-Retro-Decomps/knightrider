// The names of the kinds of goal, each built on the first call. The class names are the game's (from its
// RTTI), the other names are ours.
//
// Each is a virtual function that is defined in its class. That gives the static object, its guard byte
// and the function that atexit calls names that stay the same, which the annotations under each class use.
// The constructors are there so that the compiler makes the tables, and with them the functions.

#include "davi_string.h"

class CAIGoal {
public:
	CAIGoal();

	// FUNCTION: KNIGHTRIDER 0x00519200
	virtual const DaviString& Unk0x00519200()
	{
		static DaviString s_name("Goal");
		return s_name;
	}
};

CAIGoal::CAIGoal()
{
}

// GLOBAL: KNIGHTRIDER 0x0065bcf8
// ?s_name@?1??Unk0x00519200@CAIGoal@@UAEABVDaviString@@XZ@4V3@A

// GLOBAL: KNIGHTRIDER 0x0065bd00
// ??_B?1??Unk0x00519200@CAIGoal@@UAEABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00519240
// ?s_name@?1??Unk0x00519200@CAIGoal@@UAEABVDaviString@@XZ@$AV2@A

class CAIGoalDrive {
public:
	CAIGoalDrive();

	// FUNCTION: KNIGHTRIDER 0x00519840
	virtual const DaviString& Unk0x00519840()
	{
		static DaviString s_name("GoalDrive");
		return s_name;
	}
};

CAIGoalDrive::CAIGoalDrive()
{
}

// GLOBAL: KNIGHTRIDER 0x0065bcec
// ?s_name@?1??Unk0x00519840@CAIGoalDrive@@UAEABVDaviString@@XZ@4V3@A

// GLOBAL: KNIGHTRIDER 0x0065bd39
// ??_B?1??Unk0x00519840@CAIGoalDrive@@UAEABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00519880
// ?s_name@?1??Unk0x00519840@CAIGoalDrive@@UAEABVDaviString@@XZ@$AV2@A

class CAIGoalBackup {
public:
	CAIGoalBackup();

	// FUNCTION: KNIGHTRIDER 0x00522450
	virtual const DaviString& Unk0x00522450()
	{
		static DaviString s_name("GoalBackup");
		return s_name;
	}
};

CAIGoalBackup::CAIGoalBackup()
{
}

// GLOBAL: KNIGHTRIDER 0x0065bd74
// ?s_name@?1??Unk0x00522450@CAIGoalBackup@@UAEABVDaviString@@XZ@4V3@A

// GLOBAL: KNIGHTRIDER 0x0065bd70
// ??_B?1??Unk0x00522450@CAIGoalBackup@@UAEABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00522490
// ?s_name@?1??Unk0x00522450@CAIGoalBackup@@UAEABVDaviString@@XZ@$AV2@A

class CAIGoalBash {
public:
	CAIGoalBash();

	// FUNCTION: KNIGHTRIDER 0x00522ab0
	virtual const DaviString& Unk0x00522ab0()
	{
		static DaviString s_name("GoalBash");
		return s_name;
	}
};

CAIGoalBash::CAIGoalBash()
{
}

// GLOBAL: KNIGHTRIDER 0x0065bdb8
// ?s_name@?1??Unk0x00522ab0@CAIGoalBash@@UAEABVDaviString@@XZ@4V3@A

// GLOBAL: KNIGHTRIDER 0x0065bd7b
// ??_B?1??Unk0x00522ab0@CAIGoalBash@@UAEABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00522af0
// ?s_name@?1??Unk0x00522ab0@CAIGoalBash@@UAEABVDaviString@@XZ@$AV2@A

class CAIGoalBashByOpponent {
public:
	CAIGoalBashByOpponent();

	// FUNCTION: KNIGHTRIDER 0x00522f80
	virtual const DaviString& Unk0x00522f80()
	{
		static DaviString s_name("GoalBashByOpponent");
		return s_name;
	}
};

CAIGoalBashByOpponent::CAIGoalBashByOpponent()
{
}

// GLOBAL: KNIGHTRIDER 0x0065bd90
// ?s_name@?1??Unk0x00522f80@CAIGoalBashByOpponent@@UAEABVDaviString@@XZ@4V3@A

// GLOBAL: KNIGHTRIDER 0x0065bd48
// ??_B?1??Unk0x00522f80@CAIGoalBashByOpponent@@UAEABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00522fc0
// ?s_name@?1??Unk0x00522f80@CAIGoalBashByOpponent@@UAEABVDaviString@@XZ@$AV2@A

class CAIGoalBreakFree {
public:
	CAIGoalBreakFree();

	// FUNCTION: KNIGHTRIDER 0x00523620
	virtual const DaviString& Unk0x00523620()
	{
		static DaviString s_name("GoalBreakFree");
		return s_name;
	}
};

CAIGoalBreakFree::CAIGoalBreakFree()
{
}

// GLOBAL: KNIGHTRIDER 0x0065bd5c
// ?s_name@?1??Unk0x00523620@CAIGoalBreakFree@@UAEABVDaviString@@XZ@4V3@A

// GLOBAL: KNIGHTRIDER 0x0065bd94
// ??_B?1??Unk0x00523620@CAIGoalBreakFree@@UAEABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00523660
// ?s_name@?1??Unk0x00523620@CAIGoalBreakFree@@UAEABVDaviString@@XZ@$AV2@A

class CAIGoalCruise {
public:
	CAIGoalCruise();

	// FUNCTION: KNIGHTRIDER 0x00523f00
	virtual const DaviString& Unk0x00523f00()
	{
		static DaviString s_name("GoalCruise");
		return s_name;
	}
};

CAIGoalCruise::CAIGoalCruise()
{
}

// GLOBAL: KNIGHTRIDER 0x0065bd68
// ?s_name@?1??Unk0x00523f00@CAIGoalCruise@@UAEABVDaviString@@XZ@4V3@A

// GLOBAL: KNIGHTRIDER 0x0065bd60
// ??_B?1??Unk0x00523f00@CAIGoalCruise@@UAEABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00523f40
// ?s_name@?1??Unk0x00523f00@CAIGoalCruise@@UAEABVDaviString@@XZ@$AV2@A

class CAIGoalCutoff {
public:
	CAIGoalCutoff();

	// FUNCTION: KNIGHTRIDER 0x00524e60
	virtual const DaviString& Unk0x00524e60()
	{
		static DaviString s_name("GoalCutoff");
		return s_name;
	}
};

CAIGoalCutoff::CAIGoalCutoff()
{
}

// GLOBAL: KNIGHTRIDER 0x0065bd44
// ?s_name@?1??Unk0x00524e60@CAIGoalCutoff@@UAEABVDaviString@@XZ@4V3@A

// GLOBAL: KNIGHTRIDER 0x0065bd95
// ??_B?1??Unk0x00524e60@CAIGoalCutoff@@UAEABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00524ea0
// ?s_name@?1??Unk0x00524e60@CAIGoalCutoff@@UAEABVDaviString@@XZ@$AV2@A

class CAIGoalDriveWithCatchup {
public:
	CAIGoalDriveWithCatchup();

	// FUNCTION: KNIGHTRIDER 0x005257c0
	virtual const DaviString& Unk0x005257c0()
	{
		static DaviString s_name("GoalDrive");
		return s_name;
	}
};

CAIGoalDriveWithCatchup::CAIGoalDriveWithCatchup()
{
}

// GLOBAL: KNIGHTRIDER 0x0065bdac
// ?s_name@?1??Unk0x005257c0@CAIGoalDriveWithCatchup@@UAEABVDaviString@@XZ@4V3@A

// GLOBAL: KNIGHTRIDER 0x0065bd8c
// ??_B?1??Unk0x005257c0@CAIGoalDriveWithCatchup@@UAEABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00525800
// ?s_name@?1??Unk0x005257c0@CAIGoalDriveWithCatchup@@UAEABVDaviString@@XZ@$AV2@A

class CAIGoalHinder {
public:
	CAIGoalHinder();

	// FUNCTION: KNIGHTRIDER 0x00525e70
	virtual const DaviString& Unk0x00525e70()
	{
		static DaviString s_name("GoalHinder");
		return s_name;
	}
};

CAIGoalHinder::CAIGoalHinder()
{
}

// GLOBAL: KNIGHTRIDER 0x0065bd4c
// ?s_name@?1??Unk0x00525e70@CAIGoalHinder@@UAEABVDaviString@@XZ@4V3@A

// GLOBAL: KNIGHTRIDER 0x0065bd78
// ??_B?1??Unk0x00525e70@CAIGoalHinder@@UAEABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x00525eb0
// ?s_name@?1??Unk0x00525e70@CAIGoalHinder@@UAEABVDaviString@@XZ@$AV2@A

class CAIGoalWithTarget {
public:
	CAIGoalWithTarget();

	// FUNCTION: KNIGHTRIDER 0x005262b0
	virtual const DaviString& Unk0x005262b0()
	{
		static DaviString s_name("GoalWithTarget");
		return s_name;
	}
};

CAIGoalWithTarget::CAIGoalWithTarget()
{
}

// GLOBAL: KNIGHTRIDER 0x0065bd64
// ?s_name@?1??Unk0x005262b0@CAIGoalWithTarget@@UAEABVDaviString@@XZ@4V3@A

// GLOBAL: KNIGHTRIDER 0x0065bd7a
// ??_B?1??Unk0x005262b0@CAIGoalWithTarget@@UAEABVDaviString@@XZ@51

// SYNTHETIC: KNIGHTRIDER 0x005262f0
// ?s_name@?1??Unk0x005262b0@CAIGoalWithTarget@@UAEABVDaviString@@XZ@$AV2@A
