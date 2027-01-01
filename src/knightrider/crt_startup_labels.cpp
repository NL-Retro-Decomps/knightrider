// Addresses in the C runtime that reccmp needs to pair the functions that build global objects: the two
// ends of the table of C++ initializers, and atexit. The names are those of Microsoft's runtime.
// That these are the ends of the table is STRONGLY SUPPORTED: between them are 839 function pointers,
// with a zero on both sides.

// GLOBAL: KNIGHTRIDER 0x00631000
// ___xc_a

// GLOBAL: KNIGHTRIDER 0x00631d20
// ___xc_z

// The helper that destroys an array of objects (??_M).
// LIBRARY: KNIGHTRIDER 0x00401060
// `vector destructor iterator'

// LIBRARY: KNIGHTRIDER 0x00558060
// __CIpow

// fmod as the compiler calls it, with both values on the FPU stack: STRONGLY SUPPORTED, from that call.
// LIBRARY: KNIGHTRIDER 0x00559eca
// __CIfmod

// STRONGLY SUPPORTED: 0x0048e290 gives it the dot product of two directions of length one, and takes the result as
// the angle between them.
// LIBRARY: KNIGHTRIDER 0x00557f90
// __CIacos

// LIBRARY: KNIGHTRIDER 0x00559d61
// __chmod

// LIBRARY: KNIGHTRIDER 0x005574fd
// _atexit

// sprintf: LIKELY, from how it is called (a buffer, a format text and the values). The code there cannot be
// read in the file, so it is not compared.
// LIBRARY: KNIGHTRIDER 0x00557f36
// _sprintf

// LIBRARY: KNIGHTRIDER 0x00559067
// _fclose

// LIBRARY: KNIGHTRIDER 0x005597e3
// _fopen

// LIBRARY: KNIGHTRIDER 0x0055888c
// _fprintf

// LIBRARY: KNIGHTRIDER 0x005597f6
// _fwrite

// LIBRARY: KNIGHTRIDER 0x00559da0
// __vsnprintf

// LIBRARY: KNIGHTRIDER 0x00557dfb
// _srand

// LIKELY, from the wrapper around it and its arguments.
// LIBRARY: KNIGHTRIDER 0x005599e8
// _fseek

// LIKELY: the arguments are those of _access.
// LIBRARY: KNIGHTRIDER 0x00557ec6
// __access

// The two halves of typeid(*object).name(). LIKELY, from how they are called.
// LIBRARY: KNIGHTRIDER 0x005575f0
// ___RTtypeid

// LIBRARY: KNIGHTRIDER 0x00559cfc
// ?name@type_info@@QBEPBDXZ

// STRONGLY SUPPORTED, from its use in 0x004bfcf0: it gets a size, a file is read into the result, and _free gets that
// result. The default allocator (0x004de590) calls it with one value too, and it is directly behind _free. Its code
// cannot be read in the file, so it is not compared.
// LIBRARY: KNIGHTRIDER 0x00557e52
// _malloc

// STRONGLY SUPPORTED, from its use in 0x004bd0e0 (a text and a character, and the name goes on behind the result) and from
// its place between _strpbrk (0x00559180) and _strstr (0x005591f0). It is not compared.
// LIBRARY: KNIGHTRIDER 0x005591c0
// _strrchr
