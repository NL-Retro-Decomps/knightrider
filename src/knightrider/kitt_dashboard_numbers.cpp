// A number that KITT's dashboard (kitt_dashboard_elements.cpp) reads. It is in a file of its own, so that the compiler cannot
// work the results out in advance. The name is ours. LIKELY how long the arrow takes to turn, in seconds: 0x0041cf80 works a
// new angle out each time that so much time has passed, and divides the time since then by it.

// GLOBAL: KNIGHTRIDER 0x0060e360
extern const float g_unk0x0060e360 = 0.5f;
