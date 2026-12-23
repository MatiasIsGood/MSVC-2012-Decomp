// @ 0x10113e90 open 83% regalloc: node/size/ops take different stack slots (node [ebp+0xc] vs [ebp-8], size a dword spill vs a byte in the arg slot), the TLS bit-test choreography differs, and the block order is profile-driven
#include "tuple.h"

struct tagSEGDSCR;
struct tagSYM {
    char field_0[8];
    unsigned char kind;            // 0x08
    char field_9[3];
    char field_c[0x14];
    unsigned field_20;             // 0x20
    char field_24[0x40];
};
struct tagFUNC {
    char field_0[0xac];
    long savedRegs;                // 0xac
};
struct tagWRAPRGN {
    char field_0[0x2c];
    union {
        unsigned short field_2c;
        struct {
            unsigned char field_2c_low;
            unsigned char field_2d; // 0x2d
        };
    };
    unsigned char slots;           // 0x2e
    char field_2f[0xd];
    Tuple *ops[4];                 // 0x3c
    unsigned char count;           // 0x4c
    char field_4d[0xb];
};
struct RegisterEntry {
    char field_0[0x2c];
    unsigned field_2c;             // 0x2c
    char field_30[0x34];
};
extern __declspec(thread) RegisterEntry *tls_113f4;
extern char g_10042110[];
int __fastcall UWInsertUnwindOpcode(tagFUNC *func, Tuple *t, tagWRAPRGN *wrap, int a, int b);
void __fastcall UWEmitEarlyUnwind(tagFUNC *func, tagWRAPRGN *wrap, int arg);
void __fastcall assert(const char *file, int line);

// Builds a region's unwind codes from the tuples between the branch and the
// end of the prologue.
int __fastcall UWBuildUnwindCodes(tagFUNC *func, tagWRAPRGN *wrap, tagSEGDSCR *seg, Tuple *t)
{
    int result = 0;
    int early = 0;
    int last = 0;
    Tuple *node = t->next;
    unsigned offset = 0;
    while (node) {
        unsigned opcode = node->opcode;
        if (opcode == 0x595)
            break;
        if (opcode == 0x59f) {
            if (wrap->slots)
                assert(g_10042110, 0x461);
            else
                result = 1;
            break;
        }
        if ((node->flags & TUPLE_IS_INSTR) && opcode != 0 && opcode < 0x4f5) {
            unsigned char size = (unsigned char)node->field_24;
            offset += size;
            if (opcode == 0x7e || opcode == 0x141) {
                Tuple *src = node->src;
                tagSYM *reg = src->reg;
                if (src->kind == 1 && reg && reg->kind == 1) {
                    unsigned number = reg->field_20;
                    unsigned index = number > 16 ? 16 : 0;
                    index += tls_113f4[number].field_2c;
                    if (func->savedRegs & (1 << index)) {
                        UWEmitEarlyUnwind(func, wrap, offset - size);
                        early = 1;
                    }
                }
            } else {
                UWInsertUnwindOpcode(func, node, wrap, offset, 0);
                if (early) {
                    UWEmitEarlyUnwind(func, wrap, offset - size);
                    early = 1;
                }
            }
            last = offset;
        }
        node = node->next;
    }
    early = 0;
    int i = 0;
    if (wrap->count > 0) {
        do {
            UWInsertUnwindOpcode(func, wrap->ops[i], wrap, offset, 1);
            i++;
        } while (i < wrap->count);
    }
    wrap->count = 0;
    if (node && wrap->slots)
        wrap->field_2d = (unsigned char)last;
    else {
        wrap->field_2d = 0;
        wrap->slots = 0;
    }
    return result;
}
