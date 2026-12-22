// Whether a source operand can be replaced from the parameters of the callee.
struct tagSYM;
class Tuple;

int __fastcall InlParamBasedLeafHelper(Tuple *a, Tuple *b, tagSYM **symOut, int *out);

// @ 0x100845d0 forced 0,3,1,2
int __fastcall InlParamBasedSrc(Tuple *a, Tuple *b, tagSYM **symOut, int *out)
{
    int result = 0;
    *symOut = (tagSYM *)result;
    if (InlParamBasedLeafHelper(a, b, symOut, out)) {
        if (*symOut)
            result = 1;
    }
    return result;
}
