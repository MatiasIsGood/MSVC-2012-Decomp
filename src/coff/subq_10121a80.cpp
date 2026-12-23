// @ 0x10121a80 open 1% partial: symbol flag set and class dispatch prologue only
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char cls;                  // 0x34
    char field_35[1];
    unsigned char fl32;                 // 0x36
    char field_37[4];
    unsigned long attr;                 // 0x3b
};
unsigned short coff_type(tagSYMBOL *);

// Emits the COFF symbol (and token) for a front-end symbol, once.
void __fastcall coff_symbol(tagSYMBOL *s)
{
    if (s->fl32 & 1)
        return;
    s->fl32 |= 1;
    unsigned char cls = s->cls;
    if (cls == 1) {
        // data symbol
    } else if (cls == 3) {
        // ...
    } else if (cls == 4) {
        unsigned short type = coff_type(s);
        if ((s->attr >> 9) & 1) {
            return;
        }
        if ((s->attr >> 0x10) & 1) {
            return;
        }
        unsigned x = ((s->attr >> 5) & 0xf) - 3;
        if (x == 0) {
            return;
        }
        if (x == 1) {
            return;
        }
    }
}
