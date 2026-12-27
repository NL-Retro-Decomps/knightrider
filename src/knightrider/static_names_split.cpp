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

// GLOBAL: KNIGHTRIDER 0x0065949c
// g_unk0x0065949c
DaviString g_unk0x0065949c("CFixedProperty");

// GLOBAL: KNIGHTRIDER 0x00659474
// g_unk0x00659474
DaviString g_unk0x00659474("CFixedPropInt");

// GLOBAL: KNIGHTRIDER 0x0065947c
// g_unk0x0065947c
DaviString g_unk0x0065947c("CFixedPropIntList");

// GLOBAL: KNIGHTRIDER 0x00659488
// g_unk0x00659488
DaviString g_unk0x00659488("CFixedPropFloat");

// GLOBAL: KNIGHTRIDER 0x00659480
// g_unk0x00659480
DaviString g_unk0x00659480("CFixedPropFloatList");

// GLOBAL: KNIGHTRIDER 0x006594a4
// g_unk0x006594a4
DaviString g_unk0x006594a4("CFixedPropString");

// GLOBAL: KNIGHTRIDER 0x006594a8
// g_unk0x006594a8
DaviString g_unk0x006594a8("CFixedPropFK");

// GLOBAL: KNIGHTRIDER 0x00659490
// g_unk0x00659490
DaviString g_unk0x00659490("CFixedPropFKList");

// GLOBAL: KNIGHTRIDER 0x0065946c
// g_unk0x0065946c
DaviString g_unk0x0065946c("<no value>");

// GLOBAL: KNIGHTRIDER 0x006594a0
// g_unk0x006594a0
DaviString g_unk0x006594a0("MovieEffect");

// GLOBAL: KNIGHTRIDER 0x0065948c
// g_unk0x0065948c
DaviString g_unk0x0065948c("KITT_Data.ini");

// GLOBAL: KNIGHTRIDER 0x006594dc
// g_unk0x006594dc
DaviString g_unk0x006594dc("CFixedProperty");

// GLOBAL: KNIGHTRIDER 0x006594b4
// g_unk0x006594b4
DaviString g_unk0x006594b4("CFixedPropInt");

// GLOBAL: KNIGHTRIDER 0x006594bc
// g_unk0x006594bc
DaviString g_unk0x006594bc("CFixedPropIntList");

// GLOBAL: KNIGHTRIDER 0x006594c8
// g_unk0x006594c8
DaviString g_unk0x006594c8("CFixedPropFloat");

// GLOBAL: KNIGHTRIDER 0x006594c0
// g_unk0x006594c0
DaviString g_unk0x006594c0("CFixedPropFloatList");

// GLOBAL: KNIGHTRIDER 0x006594e4
// g_unk0x006594e4
DaviString g_unk0x006594e4("CFixedPropString");

// GLOBAL: KNIGHTRIDER 0x006594e8
// g_unk0x006594e8
DaviString g_unk0x006594e8("CFixedPropFK");

// GLOBAL: KNIGHTRIDER 0x006594d0
// g_unk0x006594d0
DaviString g_unk0x006594d0("CFixedPropFKList");

// GLOBAL: KNIGHTRIDER 0x006594ac
// g_unk0x006594ac
DaviString g_unk0x006594ac("<no value>");

// GLOBAL: KNIGHTRIDER 0x006594e0
// g_unk0x006594e0
DaviString g_unk0x006594e0("MovieEffect");

// GLOBAL: KNIGHTRIDER 0x006594cc
// g_unk0x006594cc
DaviString g_unk0x006594cc("KITT_Data.ini");

// GLOBAL: KNIGHTRIDER 0x00659640
// g_unk0x00659640
DaviString g_unk0x00659640("CFixedProperty");

// GLOBAL: KNIGHTRIDER 0x0065962c
// g_unk0x0065962c
DaviString g_unk0x0065962c("CFixedPropInt");

// GLOBAL: KNIGHTRIDER 0x00659630
// g_unk0x00659630
DaviString g_unk0x00659630("CFixedPropIntList");

// GLOBAL: KNIGHTRIDER 0x00659638
// g_unk0x00659638
DaviString g_unk0x00659638("CFixedPropFloat");

// GLOBAL: KNIGHTRIDER 0x00659634
// g_unk0x00659634
DaviString g_unk0x00659634("CFixedPropFloatList");

// GLOBAL: KNIGHTRIDER 0x00659644
// g_unk0x00659644
DaviString g_unk0x00659644("CFixedPropString");

// GLOBAL: KNIGHTRIDER 0x00659648
// g_unk0x00659648
DaviString g_unk0x00659648("CFixedPropFK");

// GLOBAL: KNIGHTRIDER 0x0065963c
// g_unk0x0065963c
DaviString g_unk0x0065963c("CFixedPropFKList");

// GLOBAL: KNIGHTRIDER 0x00659628
// g_unk0x00659628
DaviString g_unk0x00659628("<no value>");

// GLOBAL: KNIGHTRIDER 0x0065bc08
// g_unk0x0065bc08
DaviString g_unk0x0065bc08("Smoke.tga");

// GLOBAL: KNIGHTRIDER 0x0065bc8c
// g_unk0x0065bc8c
DaviString g_unk0x0065bc8c("General");

// GLOBAL: KNIGHTRIDER 0x0065bcb0
// g_unk0x0065bcb0
DaviString g_unk0x0065bcb0("Route");

// GLOBAL: KNIGHTRIDER 0x0065bc60
// g_unk0x0065bc60
DaviString g_unk0x0065bc60("normalrace");

// GLOBAL: KNIGHTRIDER 0x0065bc78
// g_unk0x0065bc78
DaviString g_unk0x0065bc78("None");

// GLOBAL: KNIGHTRIDER 0x0065bc40
// g_unk0x0065bc40
DaviString g_unk0x0065bc40("function");

// GLOBAL: KNIGHTRIDER 0x0065bc74
// g_unk0x0065bc74
DaviString g_unk0x0065bc74("0");

// GLOBAL: KNIGHTRIDER 0x0065bca8
// g_unk0x0065bca8
DaviString g_unk0x0065bca8("1");

// GLOBAL: KNIGHTRIDER 0x0065bc84
// g_unk0x0065bc84
DaviString g_unk0x0065bc84("Physics");

// GLOBAL: KNIGHTRIDER 0x0065bc90
// g_unk0x0065bc90
DaviString g_unk0x0065bc90("RemoveGraphics");

// GLOBAL: KNIGHTRIDER 0x0065c3bc
// g_unk0x0065c3bc
DaviString g_unk0x0065c3bc("CFixedProperty");

// GLOBAL: KNIGHTRIDER 0x0065c3a4
// g_unk0x0065c3a4
DaviString g_unk0x0065c3a4("CFixedPropInt");

// GLOBAL: KNIGHTRIDER 0x0065c3ac
// g_unk0x0065c3ac
DaviString g_unk0x0065c3ac("CFixedPropIntList");

// GLOBAL: KNIGHTRIDER 0x0065c3b4
// g_unk0x0065c3b4
DaviString g_unk0x0065c3b4("CFixedPropFloat");

// GLOBAL: KNIGHTRIDER 0x0065c3b0
// g_unk0x0065c3b0
DaviString g_unk0x0065c3b0("CFixedPropFloatList");

// GLOBAL: KNIGHTRIDER 0x0065c3c0
// g_unk0x0065c3c0
DaviString g_unk0x0065c3c0("CFixedPropString");

// GLOBAL: KNIGHTRIDER 0x0065c3c4
// g_unk0x0065c3c4
DaviString g_unk0x0065c3c4("CFixedPropFK");

// GLOBAL: KNIGHTRIDER 0x0065c3b8
// g_unk0x0065c3b8
DaviString g_unk0x0065c3b8("CFixedPropFKList");

// GLOBAL: KNIGHTRIDER 0x0065c3a0
// g_unk0x0065c3a0
DaviString g_unk0x0065c3a0("<no value>");

// GLOBAL: KNIGHTRIDER 0x0065c3ec
// g_unk0x0065c3ec
DaviString g_unk0x0065c3ec("CFixedProperty");

// GLOBAL: KNIGHTRIDER 0x0065c3d0
// g_unk0x0065c3d0
DaviString g_unk0x0065c3d0("CFixedPropInt");

// GLOBAL: KNIGHTRIDER 0x0065c3d8
// g_unk0x0065c3d8
DaviString g_unk0x0065c3d8("CFixedPropIntList");

// GLOBAL: KNIGHTRIDER 0x0065c3e0
// g_unk0x0065c3e0
DaviString g_unk0x0065c3e0("CFixedPropFloat");

// GLOBAL: KNIGHTRIDER 0x0065c3dc
// g_unk0x0065c3dc
DaviString g_unk0x0065c3dc("CFixedPropFloatList");

// GLOBAL: KNIGHTRIDER 0x0065c3f0
// g_unk0x0065c3f0
DaviString g_unk0x0065c3f0("CFixedPropString");

// GLOBAL: KNIGHTRIDER 0x0065c3f4
// g_unk0x0065c3f4
DaviString g_unk0x0065c3f4("CFixedPropFK");

// GLOBAL: KNIGHTRIDER 0x0065c3e8
// g_unk0x0065c3e8
DaviString g_unk0x0065c3e8("CFixedPropFKList");

// GLOBAL: KNIGHTRIDER 0x0065c3cc
// g_unk0x0065c3cc
DaviString g_unk0x0065c3cc("<no value>");

// GLOBAL: KNIGHTRIDER 0x0065c414
// g_unk0x0065c414
DaviString g_unk0x0065c414("CFixedProperty");

// GLOBAL: KNIGHTRIDER 0x0065c3fc
// g_unk0x0065c3fc
DaviString g_unk0x0065c3fc("CFixedPropInt");

// GLOBAL: KNIGHTRIDER 0x0065c404
// g_unk0x0065c404
DaviString g_unk0x0065c404("CFixedPropIntList");

// GLOBAL: KNIGHTRIDER 0x0065c40c
// g_unk0x0065c40c
DaviString g_unk0x0065c40c("CFixedPropFloat");

// GLOBAL: KNIGHTRIDER 0x0065c408
// g_unk0x0065c408
DaviString g_unk0x0065c408("CFixedPropFloatList");

// GLOBAL: KNIGHTRIDER 0x0065c418
// g_unk0x0065c418
DaviString g_unk0x0065c418("CFixedPropString");

// GLOBAL: KNIGHTRIDER 0x0065c41c
// g_unk0x0065c41c
DaviString g_unk0x0065c41c("CFixedPropFK");

// GLOBAL: KNIGHTRIDER 0x0065c410
// g_unk0x0065c410
DaviString g_unk0x0065c410("CFixedPropFKList");

// GLOBAL: KNIGHTRIDER 0x0065c3f8
// g_unk0x0065c3f8
DaviString g_unk0x0065c3f8("<no value>");

// GLOBAL: KNIGHTRIDER 0x0065c43c
// g_unk0x0065c43c
DaviString g_unk0x0065c43c("CFixedProperty");

// GLOBAL: KNIGHTRIDER 0x0065c424
// g_unk0x0065c424
DaviString g_unk0x0065c424("CFixedPropInt");

// GLOBAL: KNIGHTRIDER 0x0065c42c
// g_unk0x0065c42c
DaviString g_unk0x0065c42c("CFixedPropIntList");

// GLOBAL: KNIGHTRIDER 0x0065c434
// g_unk0x0065c434
DaviString g_unk0x0065c434("CFixedPropFloat");

// GLOBAL: KNIGHTRIDER 0x0065c430
// g_unk0x0065c430
DaviString g_unk0x0065c430("CFixedPropFloatList");

// GLOBAL: KNIGHTRIDER 0x0065c440
// g_unk0x0065c440
DaviString g_unk0x0065c440("CFixedPropString");

// GLOBAL: KNIGHTRIDER 0x0065c444
// g_unk0x0065c444
DaviString g_unk0x0065c444("CFixedPropFK");

// GLOBAL: KNIGHTRIDER 0x0065c438
// g_unk0x0065c438
DaviString g_unk0x0065c438("CFixedPropFKList");

// GLOBAL: KNIGHTRIDER 0x0065c420
// g_unk0x0065c420
DaviString g_unk0x0065c420("<no value>");

// GLOBAL: KNIGHTRIDER 0x0065c464
// g_unk0x0065c464
DaviString g_unk0x0065c464("CFixedProperty");

// GLOBAL: KNIGHTRIDER 0x0065c44c
// g_unk0x0065c44c
DaviString g_unk0x0065c44c("CFixedPropInt");

// GLOBAL: KNIGHTRIDER 0x0065c454
// g_unk0x0065c454
DaviString g_unk0x0065c454("CFixedPropIntList");

// GLOBAL: KNIGHTRIDER 0x0065c45c
// g_unk0x0065c45c
DaviString g_unk0x0065c45c("CFixedPropFloat");

// GLOBAL: KNIGHTRIDER 0x0065c458
// g_unk0x0065c458
DaviString g_unk0x0065c458("CFixedPropFloatList");

// GLOBAL: KNIGHTRIDER 0x0065c468
// g_unk0x0065c468
DaviString g_unk0x0065c468("CFixedPropString");

// GLOBAL: KNIGHTRIDER 0x0065c46c
// g_unk0x0065c46c
DaviString g_unk0x0065c46c("CFixedPropFK");

// GLOBAL: KNIGHTRIDER 0x0065c460
// g_unk0x0065c460
DaviString g_unk0x0065c460("CFixedPropFKList");

// GLOBAL: KNIGHTRIDER 0x0065c448
// g_unk0x0065c448
DaviString g_unk0x0065c448("<no value>");

// GLOBAL: KNIGHTRIDER 0x0065c48c
// g_unk0x0065c48c
DaviString g_unk0x0065c48c("CFixedProperty");

// GLOBAL: KNIGHTRIDER 0x0065c474
// g_unk0x0065c474
DaviString g_unk0x0065c474("CFixedPropInt");

// GLOBAL: KNIGHTRIDER 0x0065c47c
// g_unk0x0065c47c
DaviString g_unk0x0065c47c("CFixedPropIntList");

// GLOBAL: KNIGHTRIDER 0x0065c484
// g_unk0x0065c484
DaviString g_unk0x0065c484("CFixedPropFloat");

// GLOBAL: KNIGHTRIDER 0x0065c480
// g_unk0x0065c480
DaviString g_unk0x0065c480("CFixedPropFloatList");

// GLOBAL: KNIGHTRIDER 0x0065c490
// g_unk0x0065c490
DaviString g_unk0x0065c490("CFixedPropString");

// GLOBAL: KNIGHTRIDER 0x0065c494
// g_unk0x0065c494
DaviString g_unk0x0065c494("CFixedPropFK");

// GLOBAL: KNIGHTRIDER 0x0065c488
// g_unk0x0065c488
DaviString g_unk0x0065c488("CFixedPropFKList");

// GLOBAL: KNIGHTRIDER 0x0065c470
// g_unk0x0065c470
DaviString g_unk0x0065c470("<no value>");

// GLOBAL: KNIGHTRIDER 0x00659370
// g_unk0x00659370
DaviString g_unk0x00659370("FollowVehicleCameraDefault");

// GLOBAL: KNIGHTRIDER 0x0065935c
// g_unk0x0065935c
DaviString g_unk0x0065935c("RelativePosition");

// GLOBAL: KNIGHTRIDER 0x00659430
// g_unk0x00659430
DaviString g_unk0x00659430("RelativeTarget");

// GLOBAL: KNIGHTRIDER 0x00659290
// g_unk0x00659290
DaviString g_unk0x00659290("RotationSpeed");

// GLOBAL: KNIGHTRIDER 0x00659410
// g_unk0x00659410
DaviString g_unk0x00659410("VerticalDeviationSpeedFactor");

// GLOBAL: KNIGHTRIDER 0x006593dc
// g_unk0x006593dc
DaviString g_unk0x006593dc("DisplacementSpeed");

// GLOBAL: KNIGHTRIDER 0x0065915c
// g_unk0x0065915c
DaviString g_unk0x0065915c("TakeEvasiveAction");

// GLOBAL: KNIGHTRIDER 0x006590c0
// g_unk0x006590c0
DaviString g_unk0x006590c0("EvasiveActionRadius");

// GLOBAL: KNIGHTRIDER 0x00659130
// g_unk0x00659130
DaviString g_unk0x00659130("EvasiveActionSpeed");

// GLOBAL: KNIGHTRIDER 0x00659398
// g_unk0x00659398
DaviString g_unk0x00659398("Spawner");

// GLOBAL: KNIGHTRIDER 0x0065b5f0
// g_unk0x0065b5f0
DaviString g_unk0x0065b5f0("");

// GLOBAL: KNIGHTRIDER 0x0065bd14
// g_unk0x0065bd14
DaviString g_unk0x0065bd14("CurveData.INI");

// GLOBAL: KNIGHTRIDER 0x0065c37c
// g_unk0x0065c37c
DaviString g_unk0x0065c37c("Water");

// GLOBAL: KNIGHTRIDER 0x0065c384
// g_unk0x0065c384
DaviString g_unk0x0065c384("WaveAmp");

// GLOBAL: KNIGHTRIDER 0x0065c398
// g_unk0x0065c398
DaviString g_unk0x0065c398("WaveTime");

// GLOBAL: KNIGHTRIDER 0x0065c368
// g_unk0x0065c368
DaviString g_unk0x0065c368("waveperiodX");

// GLOBAL: KNIGHTRIDER 0x0065c378
// g_unk0x0065c378
DaviString g_unk0x0065c378("waveperiodY");
