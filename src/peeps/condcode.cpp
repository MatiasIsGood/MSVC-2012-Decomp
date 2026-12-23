// The condition code a compare instruction produces.
#include "peeps.h"

// The condition is a 5-bit field of its byte.
struct TupleCondition { char field_0[0xf]; unsigned char condition : 5; };

// @ 0x10081320 forced 0,1,24,2,3,8,4,5,6,7,9,10,11,12,13,14,15,16,17,18,19,26,20,21,22,23,25,27,28
unsigned char CCPTupCondcode(Tuple *t)
{
    switch ((unsigned long)t->opcode) {
    case 0xff: case 0x100: case 0x546:
        return ((TupleCondition *)t)->condition;
    case 0x27: case 0x27b: return 2;
    case 0x26: case 0x27a: return 1;
    case 0x2a: case 0x27e: return 11;
    case 0x2e: case 0x282: return 3;
    case 0x31: case 0x285: return 4;
    case 0x28: case 0x27c: return 9;
    case 0x24: case 0x278: return 7;
    case 0x29: case 0x27d: return 8;
    case 0x25: case 0x279: return 10;
    case 0x2f: case 0x283: return 6;
    case 0x30: case 0x284: return 5;
    case 0x2b: case 0x27f: return 12;
    case 0x2c: case 0x280: return 13;
    case 0x2d: case 0x281: return 14;
    case 0x22: case 0x276: return 15;
    case 0x23: case 0x277: return 16;
    case 0x552:
        return (unsigned char)t->field_3c;
    }
    return 0;
}
