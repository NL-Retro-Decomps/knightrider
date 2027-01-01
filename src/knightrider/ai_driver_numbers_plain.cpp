// The numbers with which CAIVehicleDriver steers its car (0x0051a6d0 in ai_driver_steering_plain.cpp). They are in a file of
// their own because the compiler puts a constant in place when it sees its value, and the original reads them. The names are
// ours. ai_driver_numbers.cpp has those of CAppAIVehicleDriver, for 0x0051e6d0.

// GLOBAL: KNIGHTRIDER 0x00615404
extern const float g_unk0x00615404 = 0.0f; // no brake

// GLOBAL: KNIGHTRIDER 0x00615408
extern const float g_unk0x00615408 = 1.0f; // full brake

// GLOBAL: KNIGHTRIDER 0x0061540c
extern const float g_unk0x0061540c = 0.0f; // no gas

// GLOBAL: KNIGHTRIDER 0x00615410
extern const float g_unk0x00615410 = 1.0f; // full gas

// GLOBAL: KNIGHTRIDER 0x00615414
extern const float g_unk0x00615414 = 1.0f; // full steering

// The next two are not for the steering: 0x00519b70 (leaf_getters_100c.cpp) starts the settings of the handbrake with them
// (CUnkHandbrake in target_settings.cpp).
// GLOBAL: KNIGHTRIDER 0x00615418
extern const float g_unk0x00615418 = 0.25f; // how many seconds it takes

// GLOBAL: KNIGHTRIDER 0x0061541c
extern const float g_unk0x0061541c = 33.3333359f; // the lowest speed for it, in metres a second: 120 km/h

// GLOBAL: KNIGHTRIDER 0x00615420
extern const float g_unk0x00615420 = 10.0f; // the longest time to take for a change of speed

// GLOBAL: KNIGHTRIDER 0x00615424
extern const float g_unk0x00615424 = 3.0f; // how hard to push for an acceleration

// GLOBAL: KNIGHTRIDER 0x00615428
extern const float g_unk0x00615428 = 0.523598790f; // 30 degrees

// GLOBAL: KNIGHTRIDER 0x0061542c
extern const float g_unk0x0061542c = 1.25663710f; // 72 degrees
