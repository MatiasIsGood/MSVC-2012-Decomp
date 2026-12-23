// build: ltcg /EHs-c-
// @ 0x100ec7c0 open 9% other: the original was compiled with `this` specialized to &MainMod (whole-program); this build keeps `this` in a register and uses edi/ecx for zero instead of ebx
// tagMOD::tagMOD: initializes the module table global MainMod (globals.obj).
#include <new>

// The element type of the array at 0x103e73f4: 4 elements of 0x7f bytes.
template <class T>
class InterlockedMax {
public:
    InterlockedMax() : value(0), flag(0) { }
    unsigned long value;
    int flag;
    char pad[0x77];
};
struct tagMOD {
    tagMOD();
    int field_0;
};
extern InterlockedMax<unsigned long> g_103e73f4[4];
extern tagMOD MainMod;


extern InterlockedMax<unsigned long> g_103e73f4[4];

extern int g_103e73cc, g_103e73d0, g_103e73d8, g_103e73dc, g_103e73e0, g_103e73e4, g_103e73e8, g_103e73ec,
    g_103e73f0;
extern int g_103e75f0, g_103e75f4, g_103e75f8, g_103e75fc, g_103e7600, g_103e7604, g_103e7608, g_103e760c,
    g_103e7610, g_103e7614, g_103e7618, g_103e761c, g_103e7620;
extern int g_103e7678, g_103e7684, g_103e7688, g_103e768c, g_103e7698, g_103e769c, g_103e76a0, g_103e76a4,
    g_103e76a8, g_103e76ac, g_103e76b0, g_103e76b4, g_103e76b8;
extern int g_103e76f0, g_103e76f4, g_103e76f8, g_103e76fc, g_103e7700, g_103e7704, g_103e7708, g_103e770c,
    g_103e7710, g_103e7714, g_103e7718, g_103e771c, g_103e7720;
extern unsigned short g_103e7724;
extern int g_103e7728;
extern unsigned short g_103e772c;
extern int g_103e7734, g_103e7738, g_103e773c, g_103e7740, g_103e7744, g_103e7748, g_103e774c;
extern int g_103e7754;
extern unsigned short g_103e7758;
extern int g_103e7764, g_103e776c, g_103e7770;

tagMOD::tagMOD()
{
    MainMod.field_0 = 0;
    g_103e73cc = 0;
    g_103e73d0 = 0;
    g_103e73d8 = 0;
    g_103e73dc = 0;
    g_103e73e0 = 0;
    g_103e73e4 = 0;
    g_103e73e8 = 0;
    g_103e73ec = 0;
    g_103e73f0 = 0;
    ::new ((void *)g_103e73f4) InterlockedMax<unsigned long>[4];
    g_103e75f0 = 0;
    g_103e75f4 = 0;
    g_103e75f8 = 0;
    g_103e75fc = 0;
    g_103e7600 = 0;
    g_103e7604 = 0;
    g_103e7608 = 0;
    g_103e760c = 0;
    g_103e7610 = 0;
    g_103e7614 = 0;
    g_103e7618 = 0;
    g_103e761c = 0;
    g_103e7620 = 0;
    g_103e7678 = 0;
    g_103e7684 = 0;
    g_103e7688 = 0;
    g_103e768c = 0;
    g_103e7698 = 0;
    g_103e769c = 0;
    g_103e76a0 = 0;
    g_103e76a4 = 0;
    g_103e76a8 = 0;
    g_103e76ac = 0;
    g_103e76b0 = 0;
    g_103e76b4 = 0;
    g_103e76b8 = 0;
    g_103e76f0 = 0;
    g_103e76f4 = 0;
    g_103e76f8 = 0;
    g_103e76fc = 0;
    g_103e7700 = 0;
    g_103e7704 = 0;
    g_103e7708 = 0;
    g_103e770c = 0;
    g_103e7710 = 0;
    g_103e7714 = 0;
    g_103e7718 = 0;
    g_103e771c = 0;
    g_103e7720 = 0;
    g_103e7724 = 0;
    g_103e7728 = 0;
    g_103e772c = 0;
    g_103e7734 = 0;
    g_103e7738 = 0;
    g_103e773c = 0;
    g_103e7740 = 0;
    g_103e7744 = 0;
    g_103e7748 = 0;
    g_103e774c = 0;
    g_103e7754 = 0;
    g_103e7758 = 0;
    g_103e7764 = 0;
    g_103e776c = 0;
    g_103e7770 = 0;
}
