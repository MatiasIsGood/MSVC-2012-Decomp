// Callee-save register accounting for the x86-64 prolog/epilog (mdmisc.obj).
#include "tuple.h"
#include "regasg.h"
#include "accessors.h"

CHECKED_READ(field_ac)
CHECKED_READ(field_98)

extern __declspec(thread) int tls_index;
extern __declspec(thread) char *tls_113f4;
extern int RegAttrib[];

extern Tuple *__fastcall MdmSaveIntReg(tagFUNC *, unsigned long, Tuple *, Tuple **, int);
extern void  __fastcall MdmSaveFloatReg(tagFUNC *, int, Tuple *, int);
extern int   __fastcall MdmIsOneOfFrameRegs(tagFUNC *, int);
extern Tuple *__fastcall MdmMakePushReg(int, Tuple *);
extern tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);
extern int   __fastcall MapOpcode(unsigned long);
extern Tuple *__fastcall LoMakePushReg(int, Tuple *);
extern Tuple *__fastcall MakePhysReg(unsigned long, int, tagSYM *);
extern Tuple *__fastcall MakeUnary(unsigned long, int, Tuple *, Tuple *, void *, Tuple *);
extern unsigned long g_103fa808;
extern unsigned long g_103fa804;
extern unsigned long g_103fa810;
extern unsigned long g_103fa814;
extern int g_1003f1f8;
extern const unsigned short g_1001b3e0[];
extern void __declspec(noreturn) __fastcall assert(const unsigned short *, int);
extern void __declspec(noreturn) __fastcall fatal(const unsigned short *, int);

struct tagFUNC {
    char pad[0x2c];
    Tuple *field_2c;
    char pad2b[0x58 - 0x30];
    int field_58;
    unsigned char field_5c;
    char pad2[0x70 - 0x5d];
    Tuple *field_70;
    Tuple *field_74;
    Tuple *field_78;
    Tuple *field_80;
    char pad3[0x98 - 0x84];
    int field_98;
    unsigned char field_9d;
    unsigned char field_9e;
    char pad4[0xa4 - 0x9f];
    int field_a4;
    int field_a8;
    int field_ac;
    int field_b8;
    int field_c0;
    char pad5[0xe4 - 0xc4];
    int field_e4;
    int field_e8;
};

static inline int reg_bit(tagSYM *base, unsigned long reg, unsigned long mask)
{
    REGTEMP *tmp = ((REGSTATE *)base)->temp;
    int slot = tmp[reg * 0x64 / 0x64].field_9;
    (void)slot;
    unsigned off = tmp[reg].field_9;
    return (int)(1u << (off + ((mask == 0x10) ? 0x10 : 0)));
}

// @ 0x1006c270 open 57% other: register-class walks and save scheduling not reproduced byte-exactly
Tuple *__fastcall SaveCallees(tagFUNC *func, Tuple *where, unsigned long *regs, int count)
{
    Tuple *result = where;
    int saved = 0;
    if (Read_field_ac(func) == 0) {
        int reg = 0x140;
        int idx = 0x7d00;
        unsigned long *p = regs;
        if (!p) { reg = 0x140; idx = 0x7d00; p = (unsigned long *)reg; }
        for (;;) {
            if ((RegAttrib[reg] & 3) == 1) {
                tagSYM *base = (tagSYM *)((char *)tls_113f4 + idx);
                REGTEMP *t = (REGTEMP *)base;
                if ((t->field_9 & 0x10) != 0) {
                    // already saved
                } else {
                    if (!MdmIsOneOfFrameRegs(func, idx / 0x64) && count > 0) {
                        int e = func->field_9d - count;
                        int add = ((unsigned char *)&func->field_9e)[e];
                        int slot = Read_field_98(func) + 1 + add;
                        Tuple **out = &result;
                        MdmSaveIntReg(func, idx / 0x64, (Tuple *)((char *)func->field_70 + slot * 8), out, 0);
                        count--;
                        p = (unsigned long *)out;
                    }
                }
            }
            reg++;
            idx += 0x64;
            if (reg > 0x14f) break;
        }
    } else {
        int reg = 0;
        int idx = 0x64;
        for (;;) {
            if ((RegAttrib[reg] & 3) == 1) {
                REGTEMP *t = (REGTEMP *)((char *)tls_113f4 + idx);
                if ((t->field_9 & 0x10) != 0) {
                    unsigned bit = 1u << (t->field_3c ? 0 : 0);
                    if ((Read_field_ac(func) & bit) == 0) {
                        if (!MdmIsOneOfFrameRegs(func, reg)) {
                            if (count != 0) {
                                int e = func->field_9d - count;
                                int slot = Read_field_98(func) + 1 + ((unsigned char *)&func->field_9e)[e];
                                MdmSaveIntReg(func, reg, (Tuple *)((char *)func->field_70 + slot * 8), &result, 0);
                                count--;
                            }
                        }
                    }
                }
            }
            reg++;
            idx += 0x64;
            if (reg > 0x10) break;
        }
        if (Read_field_ac(func) != 0 && (func->field_e4 & 0x80000) == 0) {
            int slot = (int)func->field_70 % 0x10;
            if (slot == 0) {
                int off = (int)result - (int)where;
                MdmSaveFloatReg(func, off, where, 0);
            } else {
                int off = (int)func->field_70 - 8;
                MdmSaveIntReg(func, 0, (Tuple *)off, &result, 0);
            }
        }
    }
    *regs = (unsigned long)saved;
    return result;
}

Tuple *__fastcall MdmSaveIntReg(tagFUNC *func, unsigned long reg, Tuple *where, Tuple **out, int flags);

Tuple *__fastcall SavePushCallees(tagFUNC *func, Tuple *where, int count);

unsigned long __fastcall MdmEstimateFrameInfo(tagFUNC *func, int flags, unsigned long base, int *out1, int *out2, long *out3, long *out4);
