// @ 0x1007bed0 open 67% type: the 2005 body is in the 2005 tree (lglobmd.c 10ccb4f0) with the exact opcode lists and the operand loop (special register via RegAttrib bit 2, volatile lflags 0x40, return-address slot); this file transcribes the 2005 lists and 2012 offsets (kind 0xc, src/dst 0x30/0x34, reg base key 0x20, FLAGS_REGNO 0x161, PogoFlag tls_1073c, Function via tls_dccc), but the 2012 opcode lists were extended and its decision tree differs, so the opcode compares do not all match; 101 bytes of cold code
#include "tuple.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_1073c;          // PogoFlag
struct tagSYMBOL;
struct tagSYM {
    char field_0[0xc];
    tagSYM *base;                  // 0x0c
    char field_10[0x10];
    unsigned key;                  // 0x20
};
extern unsigned char RegAttrib[];
tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym);
extern __declspec(thread) tagSYMBOL *tls_115b4;
struct tagFUNC2012 { char field_0[0xe8]; unsigned flags_e8; };
extern __declspec(thread) tagFUNC2012 *tls_dccc;

enum { TK_REG_KIND = 1, TK_SYM_KIND = 2, TK_INDIR_KIND = 6, FLAGS_REGNO = 0x161 };

// Instructions the late optimizer must not delete or move: a fixed list of machine opcodes (string ops,
// in/out, push/pop of flags, cpuid...), or anything touching a special register (RegAttrib bit 1), a
// volatile operand, or the return-address slot of a function that takes it.
int __fastcall LmdIsSpecialInstr(Tuple *t)
{
    unsigned op = t->opcode;
    if (op <= 0x10b) {
        if (op == 0x10b)
            return 1;
        switch (op) {
        case 7: case 8: case 10: case 0xb: case 0xe: case 0x10: case 0x1b: case 0x1d: case 0x36: case 0x39:
        case 0x9c: case 0xa2: case 0xa9: case 0xb2: case 0xb3: case 0xdb: case 0xdc: case 0xdd: case 0xe5:
        case 0xfe: case 0xff: case 0x100: case 0x101: case 0x102: case 0x103:
            return 1;
        default:
            break;
        }
    } else if (op <= 0x272) {
        if (op >= 0x26a)
            return 1;
        switch (op) {
        case 0x11b: case 0x130: case 0x131: case 0x132: case 0x133: case 0x138: case 0x13b: case 0x146:
        case 0x147: case 0x148: case 0x17a: case 0x17d: case 0x1a7: case 0x1ab: case 0x1bd: case 0x1c4:
        case 0x1c5:
            return 1;
        default:
            break;
        }
    } else if (op == 0x298) {
        return 1;
    }
    Tuple *l = t->src;
    int pass = 0;
    for (;;) {
        if (l == 0) {
            if (pass++)
                return 0;
            l = t->dst;
            if (l == 0)
                return 0;
        }
        unsigned char k = l->kind;
        if (k == TK_REG_KIND) {
            int key = l->reg->base->key;
            if (key != FLAGS_REGNO && (RegAttrib[key * 4] & 2))
                return 1;
            if (tls_1073c == 1 && (key == 0xc || key == 0xb || key == 0xd))
                return 1;
        } else if (((1u << k) & 6) || k == TK_INDIR_KIND) {
            if (l->operandFlags & 0x100)
                return 1;
            if (tls_dccc->flags_e8 & 0x40 && k == TK_SYM_KIND && SSGetBESym(tls_115b4) == l->sym->base)
                return 1;
        }
        l = l->next;
    }
}
