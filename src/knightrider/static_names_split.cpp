// Global strings that the program builds before main: the names of classes. The original has a copy in
// each code file that uses one. The names of the variables are ours, and so is collecting them here.

#include "davi_string.h"

// The original calls the constructor and atexit in two functions of their own. This pragma makes
// our compiler do the same (LIKELY how those code files were built, not confirmed).
#pragma inline_depth(0)

// GLOBAL: KNIGHTRIDER 0x0065933c
// g_unk0x0065933c
DaviString g_unk0x0065933c("CFixedProperty");

// GLOBAL: KNIGHTRIDER 0x00659148
// g_unk0x00659148
DaviString g_unk0x00659148("CFixedPropInt");

// GLOBAL: KNIGHTRIDER 0x00659168
// g_unk0x00659168
DaviString g_unk0x00659168("CFixedPropIntList");

// GLOBAL: KNIGHTRIDER 0x00659244
// g_unk0x00659244
DaviString g_unk0x00659244("CFixedPropFloat");

// GLOBAL: KNIGHTRIDER 0x00659188
// g_unk0x00659188
DaviString g_unk0x00659188("CFixedPropFloatList");

// GLOBAL: KNIGHTRIDER 0x006593ec
// g_unk0x006593ec
DaviString g_unk0x006593ec("CFixedPropString");

// GLOBAL: KNIGHTRIDER 0x0065940c
// g_unk0x0065940c
DaviString g_unk0x0065940c("CFixedPropFK");

// GLOBAL: KNIGHTRIDER 0x006592a0
// g_unk0x006592a0
DaviString g_unk0x006592a0("CFixedPropFKList");

// GLOBAL: KNIGHTRIDER 0x0065910c
// g_unk0x0065910c
DaviString g_unk0x0065910c("<no value>");

// GLOBAL: KNIGHTRIDER 0x00659380
// g_unk0x00659380
DaviString g_unk0x00659380("MovieEffect");

// GLOBAL: KNIGHTRIDER 0x00659294
// g_unk0x00659294
DaviString g_unk0x00659294("KITT_Data.ini");

// GLOBAL: KNIGHTRIDER 0x006591c8
// g_unk0x006591c8
DaviString g_unk0x006591c8("GV_Data.ini");

// GLOBAL: KNIGHTRIDER 0x0065939c
// g_unk0x0065939c
DaviString g_unk0x0065939c("DOWNFORCE");

// GLOBAL: KNIGHTRIDER 0x006591e0
// g_unk0x006591e0
DaviString g_unk0x006591e0("OnGroundCenterDF");

// GLOBAL: KNIGHTRIDER 0x00659378
// g_unk0x00659378
DaviString g_unk0x00659378("OnGroundWheelDF");

// GLOBAL: KNIGHTRIDER 0x00659154
// g_unk0x00659154
DaviString g_unk0x00659154("OnGroundStretchDF");

// GLOBAL: KNIGHTRIDER 0x006591bc
// g_unk0x006591bc
DaviString g_unk0x006591bc("OffGroundCenterDF");

// GLOBAL: KNIGHTRIDER 0x0065929c
// g_unk0x0065929c
DaviString g_unk0x0065929c("OffGroundWheelDF");

// GLOBAL: KNIGHTRIDER 0x006592b0
// g_unk0x006592b0
DaviString g_unk0x006592b0("OnGroundCenterDF");

// GLOBAL: KNIGHTRIDER 0x0065914c
// g_unk0x0065914c
DaviString g_unk0x0065914c("OnGroundWheelDF");

// GLOBAL: KNIGHTRIDER 0x00659388
// g_unk0x00659388
DaviString g_unk0x00659388("OnGroundStretchDF");

// GLOBAL: KNIGHTRIDER 0x00659100
// g_unk0x00659100
DaviString g_unk0x00659100("OffGroundCenterDF");

// GLOBAL: KNIGHTRIDER 0x006592ac
// g_unk0x006592ac
DaviString g_unk0x006592ac("OffGroundWheelDF");

// GLOBAL: KNIGHTRIDER 0x0065923c
// g_unk0x0065923c
DaviString g_unk0x0065923c("PowerSlideForce");

// GLOBAL: KNIGHTRIDER 0x00659178
// g_unk0x00659178
DaviString g_unk0x00659178("PSSteerInfluenceFactor");

// GLOBAL: KNIGHTRIDER 0x006591ec
// g_unk0x006591ec
DaviString g_unk0x006591ec("PSFrontRearBalance");

// GLOBAL: KNIGHTRIDER 0x00659280
// g_unk0x00659280
DaviString g_unk0x00659280("PSRatioOfForceForwardDir");

// GLOBAL: KNIGHTRIDER 0x006593c0
// g_unk0x006593c0
DaviString g_unk0x006593c0("SPMCutOffRatio");

// GLOBAL: KNIGHTRIDER 0x006590fc
// g_unk0x006590fc
DaviString g_unk0x006590fc("SPMForce");

// GLOBAL: KNIGHTRIDER 0x0065937c
// g_unk0x0065937c
DaviString g_unk0x0065937c("MaxLeanAngle");

// GLOBAL: KNIGHTRIDER 0x006592b4
// g_unk0x006592b4
DaviString g_unk0x006592b4("MaxSkiAngleTorque");

// GLOBAL: KNIGHTRIDER 0x00659390
// g_unk0x00659390
DaviString g_unk0x00659390("MaxSteerTorque");

// GLOBAL: KNIGHTRIDER 0x0065911c
// g_unk0x0065911c
DaviString g_unk0x0065911c("MaxTimeActive");

// GLOBAL: KNIGHTRIDER 0x006592e0
// g_unk0x006592e0
DaviString g_unk0x006592e0("ActiveStableNum");

// GLOBAL: KNIGHTRIDER 0x006593ac
// g_unk0x006593ac
DaviString g_unk0x006593ac("SideForce");

// GLOBAL: KNIGHTRIDER 0x00659368
// g_unk0x00659368
DaviString g_unk0x00659368("ForwardForce");

// GLOBAL: KNIGHTRIDER 0x00659110
// g_unk0x00659110
DaviString g_unk0x00659110("LevelPosAngleRatio");

// GLOBAL: KNIGHTRIDER 0x00659374
// g_unk0x00659374
DaviString g_unk0x00659374("MaxTimeStrafing");

// GLOBAL: KNIGHTRIDER 0x0065918c
// g_unk0x0065918c
DaviString g_unk0x0065918c("MinTimeBetweenSki");

// GLOBAL: KNIGHTRIDER 0x00659164
// g_unk0x00659164
DaviString g_unk0x00659164("StartStableNum");

// GLOBAL: KNIGHTRIDER 0x006592fc
// g_unk0x006592fc
DaviString g_unk0x006592fc("MaxSkiSpeedRatio");

// GLOBAL: KNIGHTRIDER 0x006593e4
// g_unk0x006593e4
DaviString g_unk0x006593e4("MaxStrafeSpeed");

// GLOBAL: KNIGHTRIDER 0x00659360
// g_unk0x00659360
DaviString g_unk0x00659360("MaxOffGroundTime");

// GLOBAL: KNIGHTRIDER 0x006593fc
// g_unk0x006593fc
DaviString g_unk0x006593fc("STEERING");

// GLOBAL: KNIGHTRIDER 0x00659160
// g_unk0x00659160
DaviString g_unk0x00659160("MaxSteerSpeed");

// GLOBAL: KNIGHTRIDER 0x0065934c
// g_unk0x0065934c
DaviString g_unk0x0065934c("SteerDeadZone");

// GLOBAL: KNIGHTRIDER 0x006592f4
// g_unk0x006592f4
DaviString g_unk0x006592f4("PosDiffEpsilon");

// GLOBAL: KNIGHTRIDER 0x006593d4
// g_unk0x006593d4
DaviString g_unk0x006593d4("SteerBackFactor");

// GLOBAL: KNIGHTRIDER 0x006592c8
// g_unk0x006592c8
DaviString g_unk0x006592c8("CurrentConversionPower");

// GLOBAL: KNIGHTRIDER 0x006593f0
// g_unk0x006593f0
DaviString g_unk0x006593f0("MaxSteerAngleRatioHighSpeed");

// GLOBAL: KNIGHTRIDER 0x006593f4
// g_unk0x006593f4
DaviString g_unk0x006593f4("MaxSteerAngleRatioLowSpeed");

// GLOBAL: KNIGHTRIDER 0x0065912c
// g_unk0x0065912c
DaviString g_unk0x0065912c("SpeedRatioStartChange");

// GLOBAL: KNIGHTRIDER 0x006593e8
// g_unk0x006593e8
DaviString g_unk0x006593e8("SpeedRatioStopChange");

// GLOBAL: KNIGHTRIDER 0x006590c4
// g_unk0x006590c4
DaviString g_unk0x006590c4("MinBoostStrength");

// GLOBAL: KNIGHTRIDER 0x006590f8
// g_unk0x006590f8
DaviString g_unk0x006590f8("MaxBuildStrengthTime");

// GLOBAL: KNIGHTRIDER 0x006591dc
// g_unk0x006591dc
DaviString g_unk0x006591dc("DirectionRatio");

// GLOBAL: KNIGHTRIDER 0x00659170
// g_unk0x00659170
DaviString g_unk0x00659170("TurboDuration");

// GLOBAL: KNIGHTRIDER 0x006590c8
// g_unk0x006590c8
DaviString g_unk0x006590c8("LevelOutTime");

// GLOBAL: KNIGHTRIDER 0x00659304
// g_unk0x00659304
DaviString g_unk0x00659304("MaxBoostSpeed");

// GLOBAL: KNIGHTRIDER 0x00659238
// g_unk0x00659238
DaviString g_unk0x00659238("KeyTapTimeRatio");

// GLOBAL: KNIGHTRIDER 0x006591f0
// g_unk0x006591f0
DaviString g_unk0x006591f0("KeyTapBoostRatio");

// GLOBAL: KNIGHTRIDER 0x00659120
// g_unk0x00659120
DaviString g_unk0x00659120("StableWheelNum");

// GLOBAL: KNIGHTRIDER 0x006593d8
// g_unk0x006593d8
DaviString g_unk0x006593d8("MinTimeBetweenBoost");

// GLOBAL: KNIGHTRIDER 0x006592f8
// g_unk0x006592f8
DaviString g_unk0x006592f8("ReduceBoostDuration");

// GLOBAL: KNIGHTRIDER 0x00659364
// g_unk0x00659364
DaviString g_unk0x00659364("ReduceBoostRayLength");

// GLOBAL: KNIGHTRIDER 0x00659240
// g_unk0x00659240
DaviString g_unk0x00659240("ReduceBoostSpeed");

// GLOBAL: KNIGHTRIDER 0x00659174
// g_unk0x00659174
DaviString g_unk0x00659174("LandingWheelNum");

// GLOBAL: KNIGHTRIDER 0x006591c4
// g_unk0x006591c4
DaviString g_unk0x006591c4("OnGroundStableTime");

// GLOBAL: KNIGHTRIDER 0x00659124
// g_unk0x00659124
DaviString g_unk0x00659124("ZeroSpeedLengthRatio");

// GLOBAL: KNIGHTRIDER 0x0065938c
// g_unk0x0065938c
DaviString g_unk0x0065938c("SpeedRatioPower");

// GLOBAL: KNIGHTRIDER 0x006591b8
// g_unk0x006591b8
DaviString g_unk0x006591b8("RayOffsetUp");

// GLOBAL: KNIGHTRIDER 0x00659298
// g_unk0x00659298
DaviString g_unk0x00659298("StablePosRayLength");

// GLOBAL: KNIGHTRIDER 0x006592e4
// g_unk0x006592e4
DaviString g_unk0x006592e4("SpeedReductionFactor");

// GLOBAL: KNIGHTRIDER 0x006593c4
// g_unk0x006593c4
DaviString g_unk0x006593c4("TURBOBOOST");

// GLOBAL: KNIGHTRIDER 0x00659340
// g_unk0x00659340
DaviString g_unk0x00659340("SKIMODE");

// GLOBAL: KNIGHTRIDER 0x00659104
// g_unk0x00659104
DaviString g_unk0x00659104("DOWNFORCE");

// GLOBAL: KNIGHTRIDER 0x00659384
// g_unk0x00659384
DaviString g_unk0x00659384("ROT_COL_CLIPPING");

// GLOBAL: KNIGHTRIDER 0x00659408
// g_unk0x00659408
DaviString g_unk0x00659408("UseRotVelColClipping");

// GLOBAL: KNIGHTRIDER 0x006592f0
// g_unk0x006592f0
DaviString g_unk0x006592f0("RotVelColClippingX");

// GLOBAL: KNIGHTRIDER 0x006592ec
// g_unk0x006592ec
DaviString g_unk0x006592ec("RotVelColClippingY");

// GLOBAL: KNIGHTRIDER 0x006592e8
// g_unk0x006592e8
DaviString g_unk0x006592e8("RotVelColClippingZ");

// GLOBAL: KNIGHTRIDER 0x006592a8
// g_unk0x006592a8
DaviString g_unk0x006592a8("UseRotAccelColClipping");

// GLOBAL: KNIGHTRIDER 0x006593b8
// g_unk0x006593b8
DaviString g_unk0x006593b8("RotAccelColClippingX");

// GLOBAL: KNIGHTRIDER 0x006593b4
// g_unk0x006593b4
DaviString g_unk0x006593b4("RotAccelColClippingY");

// GLOBAL: KNIGHTRIDER 0x006593bc
// g_unk0x006593bc
DaviString g_unk0x006593bc("RotAccelColClippingZ");

// GLOBAL: KNIGHTRIDER 0x0065942c
// g_unk0x0065942c
DaviString g_unk0x0065942c("BURN_OUT");

// GLOBAL: KNIGHTRIDER 0x00659358
// g_unk0x00659358
DaviString g_unk0x00659358("SpeedRatioStartChange");

// GLOBAL: KNIGHTRIDER 0x0065936c
// g_unk0x0065936c
DaviString g_unk0x0065936c("SpeedRatioStopChange");

// GLOBAL: KNIGHTRIDER 0x006591b0
// g_unk0x006591b0
DaviString g_unk0x006591b0("PowerRatioAtLowSpeed");

// GLOBAL: KNIGHTRIDER 0x006590f0
// g_unk0x006590f0
DaviString g_unk0x006590f0("PowerRatioAtHighSpeed");

// GLOBAL: KNIGHTRIDER 0x0065932c
// g_unk0x0065932c
DaviString g_unk0x0065932c("LowestFrictionRatio");

// GLOBAL: KNIGHTRIDER 0x006590f4
// g_unk0x006590f4
DaviString g_unk0x006590f4("ExtraBrakeFactor");

// GLOBAL: KNIGHTRIDER 0x006593d0
// g_unk0x006593d0
DaviString g_unk0x006593d0("EXTRA");

// GLOBAL: KNIGHTRIDER 0x006593e0
// g_unk0x006593e0
DaviString g_unk0x006593e0("RearFricFactor");

// GLOBAL: KNIGHTRIDER 0x0065924c
// g_unk0x0065924c
DaviString g_unk0x0065924c("FrontFricFactor");

// GLOBAL: KNIGHTRIDER 0x006593b0
// g_unk0x006593b0
DaviString g_unk0x006593b0("EnginePower");

// GLOBAL: KNIGHTRIDER 0x00659428
// g_unk0x00659428
DaviString g_unk0x00659428("ExtraSpeed");

// GLOBAL: KNIGHTRIDER 0x00659354
// g_unk0x00659354
DaviString g_unk0x00659354("0");

// GLOBAL: KNIGHTRIDER 0x006591c0
// g_unk0x006591c0
DaviString g_unk0x006591c0("1.0");

// GLOBAL: KNIGHTRIDER 0x0065916c
// g_unk0x0065916c
DaviString g_unk0x0065916c("1.0");

// GLOBAL: KNIGHTRIDER 0x006591e8
// g_unk0x006591e8
DaviString g_unk0x006591e8("0");

// GLOBAL: KNIGHTRIDER 0x006590e8
// g_unk0x006590e8
DaviString g_unk0x006590e8("StaticCamera01");

// GLOBAL: KNIGHTRIDER 0x00659344
// g_unk0x00659344
DaviString g_unk0x00659344("100");

// GLOBAL: KNIGHTRIDER 0x006591b4
// g_unk0x006591b4
DaviString g_unk0x006591b4("90.0");

// GLOBAL: KNIGHTRIDER 0x00659330
// g_unk0x00659330
DaviString g_unk0x00659330("NoName");

// GLOBAL: KNIGHTRIDER 0x00659348
// g_unk0x00659348
DaviString g_unk0x00659348("Kitt");

// GLOBAL: KNIGHTRIDER 0x00659248
// g_unk0x00659248
DaviString g_unk0x00659248("IntroCamera");

// GLOBAL: KNIGHTRIDER 0x00659350
// g_unk0x00659350
DaviString g_unk0x00659350("IntroCamera.Target");
