// A terminating opcode in either of the two tuples ends the block at the first.
#include "tuple.h"

// @ 0x101889a0 forced 0,1,2,3,4,5,6,7,8,9,10,11,38,39,40,42,43,12,13,14,15,16,17,18,19,20,41,21,29,35,36,37,22,23,24,25,26,27,28,30,31,32,33,34
Tuple *__fastcall SchmdTupEndsSchBlock(Tuple *first)
{
    Tuple *t = first;
    for (int i = 0; i < 2; i++) {
        switch ((unsigned)t->opcode) {
        case 0x1f:
        case 0xe7: case 0xe8: case 0xe9: case 0xea:
        case 0xf2: case 0xfd: case 0x116: case 0x11a:
        case 0x11e: case 0x11f: case 0x120: case 0x121: case 0x122: case 0x123:
        case 0x125: case 0x126: case 0x127: case 0x135: case 0x158: case 0x1a8:
        case 0x1d7: case 0x1d8: case 0x1d9: case 0x1da: case 0x1db: case 0x1dc:
        case 0x204: case 0x205: case 0x207:
        case 0x21f: case 0x220: case 0x221: case 0x222: case 0x223: case 0x224:
        case 0x225: case 0x226: case 0x227: case 0x228: case 0x229: case 0x22a: case 0x22b:
        case 0x22c: case 0x22d: case 0x22e: case 0x22f: case 0x230:
        case 0x286: case 0x28e: case 0x29a:
        case 0x2a7: case 0x2af: case 0x2b0: case 0x2b1:
        case 0x2c4: case 0x2c5: case 0x2c6: case 0x2c7: case 0x2c8:
        case 0x2c9: case 0x2ca: case 0x2cb: case 0x2cc:
        case 0x4e8: case 0x4e9: case 0x4ea: case 0x4eb: case 0x4ec: case 0x4ed: case 0x4ee:
        case 0x4ef: case 0x4f0: case 0x4f2: case 0x4f3: case 0x577:
            return first;
        default:
            t = t->next;
            break;
        }
    }
    return 0;
}
