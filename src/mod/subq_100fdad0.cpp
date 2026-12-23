// @ 0x100fdad0 open 75%
// Filling in a module's flags and fields from the global option values (mod.obj).

struct Three { unsigned a, b, c; };

struct tagMOD {
    unsigned char field_0[4];
    void *field_4;                          // 0x04
    void *field_8;                          // 0x08
    unsigned char pad_c[0x2d4 - 0xc];
    unsigned field_2d4;                     // 0x2d4
    unsigned char pad_2d8[0x330 - 0x2d8];
    unsigned field_330, field_334, field_338;   // 0x330
    unsigned char pad_33c[0x34c - 0x33c];
    unsigned field_34c, field_350, field_354;   // 0x34c
    unsigned char pad_358[0x35c - 0x358];
    unsigned short field_35c;               // 0x35c
    unsigned char pad_35e[2];
    Three field_360;                       // 0x360
    unsigned char pad_36c[0x388 - 0x36c];
    unsigned field_388;                    // 0x388
    unsigned field_38c;                    // 0x38c
    unsigned char pad_390[4];
    unsigned field_394;                    // 0x394
    unsigned field_398;                    // 0x398
};

extern void *g_103e73cc;
extern unsigned g_103e775c;
extern unsigned g_103e7760;
extern unsigned g_103e769c;
extern unsigned g_103e73d0;
extern unsigned g_103e7754;
extern unsigned g_103e7714;
extern unsigned g_103e7718;
extern unsigned g_103e771c;
extern unsigned g_103e76f8;
extern unsigned g_103e76fc;
extern unsigned g_103e7700;
extern unsigned g_103e7750;
extern unsigned short g_103e7724;
extern Three g_103e7728;

// Copy the bits of a global option word into a module flag word.
#define SETFLAGS(field, src, mask) ((field) = (((field) ^ (src)) & (mask)) ^ (field))

void __fastcall ModSetModuleFlags(tagMOD *mod)
{
    if (g_103e73cc)
        mod->field_4 = g_103e73cc;
    SETFLAGS(mod->field_394, g_103e775c, 1);
    mod->field_2d4 = g_103e769c;
    SETFLAGS(mod->field_394, g_103e775c, 2);
    SETFLAGS(mod->field_394, g_103e775c, 0x20);
    SETFLAGS(mod->field_394, g_103e775c, 4);
    SETFLAGS(mod->field_394, g_103e775c, 0x10);
    SETFLAGS(mod->field_394, g_103e775c, 8);
    SETFLAGS(mod->field_394, g_103e775c, 0x40);
    SETFLAGS(mod->field_394, g_103e775c, 0x400);
    SETFLAGS(mod->field_394, g_103e775c, 0x380);
    SETFLAGS(mod->field_394, g_103e775c, 0x800);
    SETFLAGS(mod->field_394, g_103e775c, 0x1000);
    SETFLAGS(mod->field_394, g_103e775c, 0x2000);
    SETFLAGS(mod->field_394, g_103e775c, 0x4000);
    SETFLAGS(mod->field_394, g_103e775c, 0x8000);
    SETFLAGS(mod->field_394, g_103e775c, 0x10000);
    SETFLAGS(mod->field_394, g_103e775c, 0x20000);
    SETFLAGS(mod->field_394, g_103e775c, 0x40000);
    mod->field_8 = (void *)g_103e73d0;
    SETFLAGS(mod->field_394, g_103e775c, 0x380000);
    SETFLAGS(mod->field_394, g_103e775c, 0x400000);
    mod->field_38c = g_103e7754;
    SETFLAGS(mod->field_394, g_103e775c, 0x800000);
    mod->field_34c = g_103e7714;
    mod->field_350 = g_103e7718;
    mod->field_354 = g_103e771c;
    SETFLAGS(mod->field_398, g_103e7760, 0x78000000);
    SETFLAGS(mod->field_398, g_103e7760, 0x80);
    mod->field_360 = g_103e7728;
    SETFLAGS(mod->field_398, g_103e7760, 0x100);
    SETFLAGS(mod->field_398, g_103e7760, 0x200);
    SETFLAGS(mod->field_398, g_103e7760, 0x400);
    SETFLAGS(mod->field_398, g_103e7760, 0x800);
    SETFLAGS(mod->field_398, g_103e7760, 0x1000);
    mod->field_394 = ((mod->field_394 ^ g_103e775c) & 0x7fffffff) ^ g_103e775c;
    SETFLAGS(mod->field_394, g_103e775c, 0x2000000);
    SETFLAGS(mod->field_394, g_103e775c, 0x4000000);
    SETFLAGS(mod->field_394, g_103e775c, 0x8000000);
    SETFLAGS(mod->field_394, g_103e775c, 0x10000000);
    mod->field_35c = g_103e7724;
    SETFLAGS(mod->field_394, g_103e775c, 0x20000000);
    mod->field_330 = g_103e76f8;
    mod->field_334 = g_103e76fc;
    mod->field_338 = g_103e7700;
    SETFLAGS(mod->field_388, g_103e7750, 8);
    SETFLAGS(mod->field_398, g_103e7760, 1);
    SETFLAGS(mod->field_398, g_103e7760, 2);
    SETFLAGS(mod->field_398, g_103e7760, 4);
    SETFLAGS(mod->field_398, g_103e7760, 0x10);
    SETFLAGS(mod->field_398, g_103e7760, 0x20);
    SETFLAGS(mod->field_398, g_103e7760, 0x40);
    SETFLAGS(mod->field_398, g_103e7760, 0x4000);
    SETFLAGS(mod->field_398, g_103e7760, 0x8000);
    SETFLAGS(mod->field_398, g_103e7760, 0xf0000);
    SETFLAGS(mod->field_398, g_103e7760, 0x100000);
    SETFLAGS(mod->field_398, g_103e7760, 0x200000);
    SETFLAGS(mod->field_398, g_103e7760, 0x400000);
    SETFLAGS(mod->field_398, g_103e7760, 0x7800000);
    SETFLAGS(mod->field_398, g_103e7760, 8);
    mod->field_398 = ((mod->field_398 ^ g_103e7760) & 0x7fffffff) ^ g_103e7760;
}
