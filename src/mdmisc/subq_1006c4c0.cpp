// MdmCalculateFrameInfo (mdmisc.obj): frame size, register usage and shrink-wrap of a function.

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYMBOL {
    unsigned char field_0[0x20];
    unsigned char field_20;                         // 0x20
    unsigned char field_21[3];
    unsigned char field_24[0xae - 0x24];
    unsigned field_ae;                              // 0xae
};

// An entry of the table of physical registers.
struct tagSYM {
    unsigned char field_0[8];
    unsigned char kind;                             // 0x08
    unsigned char field_9[0x20 - 9];
    unsigned long number;                           // 0x20
    unsigned char field_24[8];
    int encoding;                                   // 0x2c
    unsigned char field_30[0x64 - 0x30];
};

struct TLSSTATE {
    char field_0[0xdccc];
    void *field_dccc;                               // 0xdccc
    char field_dcd0[0xdcdc - 0xdcd0];
    int field_dcdc;                                 // 0xdcdc
    char field_dce0[0xdcf4 - 0xdce0];
    int field_dcf4;                                 // 0xdcf4
    char field_dcf8[0xdd08 - 0xdcf8];
    int field_dd08;                                 // 0xdd08
    char field_dd0c[0xe0c4 - 0xdd0c];
    int field_e0c4;                                 // 0xe0c4
    char field_e0c8[0xe0ec - 0xe0c8];
    int field_e0ec;                                 // 0xe0ec
    char field_e0f0[0x1073c - 0xe0f0];
    int field_1073c;                                // 0x1073c
    char field_10740[0x113f4 - 0x10740];
    tagSYM *regTable;                               // 0x113f4
    char field_113f8[0x116a4 - 0x113f8];
    int field_116a4;                                // 0x116a4
    char field_116a8[0x116b4 - 0x116a8];
    int field_116b4;                                // 0x116b4
    int field_116b8;                                // 0x116b8
};
extern __declspec(thread) TLSSTATE tls_0;
extern __declspec(thread) tagSYM *tls_113f4;     // 0x113f4: the register table

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned opcode;                                // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e[2];
    unsigned short type;                            // 0x10
    unsigned char field_12[2];
    unsigned field_14;                              // 0x14
    Tuple *previous;                                // 0x18
    void *block;                                    // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    union { int field_28; tagSYM *reg; };            // 0x28
    union { int field_2c; Tuple *parameters; };      // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x00
    unsigned char field_4[0x18];
    Tuple *first;                                   // 0x1c
};

struct tagGRAPH {
    tagBLOCK *first;                                // 0x00
    tagBLOCK *last;                                 // 0x04
};

struct FrameInfo {
    unsigned char field_0[0x1c];
    int *field_1c;                                  // 0x1c
};

struct tagFUNC {
    tagSYMBOL *symbol;                              // 0x00
    unsigned char field_4[4];
    tagGRAPH *graph;                                // 0x08
    unsigned char field_c[0x2c - 0xc];
    FrameInfo *field_2c;                            // 0x2c
    unsigned char field_30[0x70 - 0x30];
    char *field_70;                                 // 0x70
    tagSYM *field_74;                               // 0x74
    tagSYM *field_78;                               // 0x78
    tagSYM *field_7c;                               // 0x7c
    tagSYM *field_80;                               // 0x80
    tagSYM *field_84;                               // 0x84
    unsigned char field_88[4];
    unsigned long field_8c;                         // 0x8c
    unsigned char field_90[4];
    unsigned long field_94;                         // 0x94
    unsigned char field_98[5];
    unsigned char field_9d;                         // 0x9d
    unsigned char field_9e[4];                      // 0x9e
    unsigned char field_a2;                         // 0xa2
    unsigned char field_a3;
    int field_a4;                                   // 0xa4
    int field_a8;                                   // 0xa8
    unsigned long field_ac;                         // 0xac
    unsigned char field_b0[8];
    long field_b8;                                  // 0xb8
    unsigned char field_bc[4];
    long field_c0;                                  // 0xc0
    unsigned char field_c4[0xe4 - 0xc4];
    unsigned long field_e4;                         // 0xe4
    unsigned long field_e8;                         // 0xe8
};

extern const unsigned long RegAttrib[];
extern int RTC_GZFlag;
extern int FWvmSafe;

int __fastcall MdmRegArgInfoUpdate(tagFUNC *);
void __fastcall MdmRecalcArgSizeAndRegUsage();
void __fastcall MdmRegArgInfoClear();
int __fastcall MdmCanShrinkWrap(tagFUNC *);
void __fastcall MscShrinkWrap(tagFUNC *, int);
tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);
unsigned long __fastcall MdmEstimateFrameInfo(tagFUNC *, int, unsigned long, int *, int *, long *, long *);
void __fastcall MdmRegArgInfoSave(unsigned long *);
Tuple *__fastcall FindNext(Tuple *, unsigned char);
int __fastcall MdmUsesOneParamHomeLocation(tagFUNC *, tagSYM *, int);
void __fastcall MdmAdjustRegParams(tagFUNC *);
void __fastcall LoPatchAlloca(tagFUNC *);

// @ 0x1006c4c0 open 63% regalloc: whole body reconstructed from the listing (reg-arg info update/clear, register-table marks, shrink-wrap scan, XMM register marks, entry-filter parameter-home fill, MdmEstimateFrameInfo tail, MdmRegArgInfoSave); the frame is 4 bytes wider and the profile-moved cold blocks, the dcf4/e0c4/116b4 adjust path and the shrink-wrap count search still differ
void __fastcall MdmCalculateFrameInfo(tagFUNC *func)
{
    int base = 0;                                   // [ebp-8]
    int out1 = 0, out2 = 0, out3 = 0, out4 = 0;     // [ebp-4], [ebp-0xc], [ebp-0x10], [ebp-0x14]
    TLSSTATE *tls = &tls_0;
    unsigned mark = 0x10;

    if (MdmRegArgInfoUpdate(func))
        MdmRecalcArgSizeAndRegUsage();
    int *regs = 0;
    if (func->field_2c)
        regs = func->field_2c->field_1c;
    if (regs) {
        MdmRegArgInfoClear();
        for (unsigned i = 0; regs[i]; i++)
            tls->regTable[regs[i]].field_9[0] |= mark;
    }

    if (tls_0.field_1073c == 1) {
        if (!(func->symbol->field_ae & 0x800)) {
            tls->regTable[12].field_9[0] |= mark;
            tls->regTable[11].field_9[0] |= mark;
            tls->regTable[13].field_9[0] |= mark;
        }
        if (func->field_a4 < 0x20)
            func->field_a4 = 0x20;
    } else if (tls_0.field_dcdc == 0 && RTC_GZFlag == 0) {
        tls->regTable[func->field_7c->number].field_9[0] |= mark;
        tls->regTable[func->field_74->number].field_9[0] |= mark;
        tls->regTable[func->field_78->number].field_9[0] |= mark;
    }

    if (func->field_e8 & 0x4000000) {
        tls->regTable[0x12].field_9[0] |= mark;
        tls->regTable[0x13].field_9[0] |= mark;
    }
    if (func->field_e4 & 0x80000) {
        if (FWvmSafe == 0 && tls_0.field_116b8 == 0 && (func->field_e4 & 0x80000) == 0)
            MdmAdjustRegParams(func);
    } else {
        if (tls_0.field_dcf4 != 0) {
            if (tls_0.field_e0c4 != 0) {
                tagFUNC *v = (tagFUNC *)tls_0.field_dccc;
                int min = 0x20;
                if (v->field_a4 >= 0x20)
                    min = v->field_a4;
                v->field_a4 = min;
            }
            if (tls_0.field_116b4 == 0x70) {
                tls_0.field_116a4 = func->field_a4;
                func->field_a4 += 0x10;
            } else {
                tagSYM *r = MscGetCorrespondingXMMRegister((tagSYM *)((char *)tls->regTable + tls_0.field_116b4 * 0x64), 1);
                if (r->number == 0x90) {
                    tls_0.field_116a4 = func->field_a4;
                    func->field_a4 += 0x10;
                }
            }
        } else {
            Tuple *t = func->graph->first->first;
            while (t && t->kind != 0x16)
                t = t->next;
            if (t && (t->opcode == 0x595 || t->opcode == 0x596)) {
                if (MdmCanShrinkWrap(func))
                    MscShrinkWrap(func, 0);
                else
                    func->field_ac = 0;
            }
            for (unsigned i = 320; i <= 335; i++) {
                if ((RegAttrib[i] & 3) == 1) {
                    tagSYM *xmm = MscGetCorrespondingXMMRegister((tagSYM *)((char *)tls->regTable + i * 0x64), 1);
                    if (tls->regTable[xmm->number].field_9[0] & mark)
                        tls->regTable[xmm->number].field_9[0] |= mark;
                }
            }
        }
    }

    func->field_9d = 0;
    unsigned long size = MdmEstimateFrameInfo(func, 0, base, &out1, &out2, (long *)&out3, (long *)&out4);
    func->field_a2 = (unsigned char)out2;
    func->field_a4 = out3;
    func->field_b8 = out4;
    if ((func->field_e4 & 0x1000) == 0 && (func->field_e8 & 0x100) == 0) {
        if (FWvmSafe == 0 && (func->field_e4 & 0x80000) == 0 && (func->symbol->field_20 & 0x40) == 0) {
            int count = 0;
            Tuple *param = FindNext(func->graph->first->first, 0x17)->parameters;
            for (; param; param = param->next) {
                if (count >= 4 - (int)func->field_94)
                    break;
                if (MdmUsesOneParamHomeLocation(func, param->sym, count))
                    break;
                func->field_9e[count] = (unsigned char)count;
                count++;
            }
            for (; count < 4; count++)
                func->field_9e[count] = (unsigned char)count;
        }
        func->field_70 = (char *)size;
        func->field_a8 = out1;
        if (func->field_2c && func->field_2c->field_1c)
            MdmRegArgInfoSave((unsigned long *)func->field_2c->field_1c);
    }
}



