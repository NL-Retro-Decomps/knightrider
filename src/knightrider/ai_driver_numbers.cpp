// The numbers with which CAppAIVehicleDriver steers its car (0x0051e6d0 in ai_driver_steering.cpp). They are in a file of their
// own because the compiler puts a constant in place when it sees its value, and the original reads them. The names are ours.
// CAIVehicleDriver has the same eight values for 0x0051a6d0, and a ninth (ai_driver_numbers_plain.cpp).

// GLOBAL: KNIGHTRIDER 0x00615a60
extern const float g_unk0x00615a60 = 0.0f; // no brake

// GLOBAL: KNIGHTRIDER 0x00615a64
extern const float g_unk0x00615a64 = 1.0f; // full brake

// GLOBAL: KNIGHTRIDER 0x00615a68
extern const float g_unk0x00615a68 = 0.0f; // no gas

// GLOBAL: KNIGHTRIDER 0x00615a6c
extern const float g_unk0x00615a6c = 1.0f; // full gas

// GLOBAL: KNIGHTRIDER 0x00615a70
extern const float g_unk0x00615a70 = 1.0f; // full steering

// GLOBAL: KNIGHTRIDER 0x00615a74
extern const float g_unk0x00615a74 = 3.0f; // how hard to push for an acceleration

// GLOBAL: KNIGHTRIDER 0x00615a78
extern const float g_unk0x00615a78 = 0.523598790f; // 30 degrees

// GLOBAL: KNIGHTRIDER 0x00615a7c
extern const float g_unk0x00615a7c = 1.25663710f; // 72 degrees
