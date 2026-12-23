// Compares two integer constants the way the generated code would (globopt.obj).

enum {
    CC_EQ = 1,
    CC_NE = 2,
    CC_LT = 3,
    CC_GT = 4,
    CC_LE = 5,
    CC_GE = 6
};

// @ 0x101012c0 open 96%
int __fastcall GoptIntCmpEval(__int64 a, __int64 b, int isSigned, unsigned size, unsigned char cond)
{
    unsigned __int64 ua = a;
    unsigned __int64 ub = b;
    int result = 0;
    if (!isSigned) {
        switch (size) {
        case 1:
            ua = (unsigned char)a;
            ub = (unsigned char)b;
            break;
        case 2:
            ua = (unsigned short)a;
            ub = (unsigned short)b;
            break;
        case 4:
            ua = (unsigned)a;
            ub = (unsigned)b;
            break;
        }
    } else {
        switch (size) {
        case 1:
            a = (signed char)a;
            b = (signed char)b;
            break;
        case 2:
            a = (short)a;
            b = (short)b;
            break;
        case 4:
            a = (int)a;
            b = (int)b;
            break;
        }
    }
    switch (cond) {
    case CC_EQ:
        if (isSigned ? a == b : ua == ub)
            result = 1;
        break;
    case CC_NE:
        if (isSigned ? a != b : ua != ub)
            result = 1;
        break;
    case CC_LT:
        if (isSigned ? a < b : ua < ub)
            result = 1;
        break;
    case CC_GT:
        if (isSigned ? a > b : ua > ub)
            result = 1;
        break;
    case CC_LE:
        if (isSigned ? a <= b : ua <= ub)
            result = 1;
        break;
    default:
        if (isSigned ? a >= b : ua >= ub)
            result = 1;
        break;
    }
    return result;
}
