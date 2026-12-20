struct warning_struct {
    short code, level;
};
struct tagFUNC {
    char field_0[0x48];
    unsigned long firstLine;
};
class Tuple {
public:
    char field_0[12];
    unsigned char kind;
    char field_d[0x1b];
    __int64 value;
};
extern __declspec(thread) int tls_dd30, tls_dd24, tls_11560, tls_1154c;
extern __declspec(thread) unsigned long tls_dcb0, tls_dcbc;
void MscAssignWarning(Tuple *, __int64);
void SetUserWarningLevel(short, short);
unsigned long LinSetLinenum(unsigned long);

// @ 0x101540d0 open 92% frame: the original aligns esp to eight bytes before the multiply; even an aligned local is optimized away
void MscMemCpyWarning(Tuple *dst, Tuple *count, int size)
{
    if (dst->kind == 3 && count->kind == 7)
        MscAssignWarning(dst, count->value * size);
}

// @ 0x100fa2f0 forced 0,1,2,4,5,6,7,3; shrinkwrap off
void MscProcessWarnings(warning_struct *warnings)
{
    if (warnings) {
        if (!tls_dd30 && tls_dd24)
            tls_11560 = 0;
        for (; warnings->code != -1; ++warnings)
            SetUserWarningLevel(warnings->code, warnings->level);
    }
}

// @ 0x10198a10 forced frame align pad
void MscSetSkipLinenumber(tagFUNC *function)
{
    if (tls_1154c) {
        tls_dcb0 = LinSetLinenum(0xfeefee);
        unsigned long delta = tls_dcb0 - function->firstLine;
        tls_dcbc = (unsigned short)(delta > 0xffff ? 0xffff : delta);
    }
}
