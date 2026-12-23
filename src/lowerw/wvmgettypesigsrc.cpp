// The CLR type signature of a tuple's source value.
#include "fleet/lowerw_s007.h"

tagCORSIG *__fastcall WvmGetTypeSigOperand(Tuple *);
tagCORSIG *__fastcall WvmGetTypeSigCallSrc(Tuple *);
tagCORSIG *__fastcall WvmGetTypeSigIntrinsic(Tuple *, int);
int __fastcall WvmCorsigsAreSame(tagCORSIG *, tagCORSIG *);
unsigned char *__fastcall WvmCorsigSkipCMod(tagCORSIG *);
tagCORSIG *__fastcall WvmGetNativeIntSig(int);

// The size in bits of a value's type.
static __forceinline unsigned short Size(const TupleType &type) { return *(const unsigned short *)&type & 0xfff; }

// The signature of the value an instruction takes from its sources, or null.
// @ 0x100f1a50 forced 0,21,22,1,2,3,4,5,6,7,18,20,8,9,10/11,12,13,14,15,16,17,19; frame align on
tagCORSIG *__fastcall WvmGetTypeSigSrc(Tuple *t)
{
    tagCORSIG *sig = 0;
    unsigned op = t->opcode;
    Tuple *src = t->src;
    if (op == 0x510 || op != 0x52c && (op == 0x525 || op == 0x50d || op == 0x524))
        return WvmGetTypeSigOperand(src);
    if (op == 0x52c || op == 0x52d) {
        tagCORSIG *left = WvmGetTypeSigOperand(src);
        tagCORSIG *right = WvmGetTypeSigOperand(t->src->next);
        if (!left) {
            sig = right;
        } else if (!right) {
            sig = left;
        } else if (WvmCorsigsAreSame(left, right)) {
            unsigned char type = *WvmCorsigSkipCMod(left);
            if ((type == 0xf || type == 0x10 || type == 0x45) && t->opcode == 0x52d)
                sig = WvmGetNativeIntSig(Size(*(const TupleType *)&t->type));
            else
                sig = left;
        }
    } else if (op == 0x545) {
        sig = WvmGetTypeSigCallSrc(t);
    } else if (op == 0x553) {
        sig = WvmGetTypeSigIntrinsic(t, 1);
    }
    return sig;
}
