// @ 0x10183390 open 66%
// SehGetScopeGotoLabel from except.obj: walk out through the scopes from `from` to the try at
// level `level`, copying the unwinding tuples in front of `where` and calling `each` for each
// scope left; returns the label of the outermost scope reached. The 2005 compiler has the same
// function by name (MSVC-2005-Decomp/c2/except.c line 1514).
#include "flowblocks.h"
#include "try_info.h"

Tuple *Copy(Tuple *);
void InsertBefore(Tuple *, Tuple *);
extern __declspec(thread) int tls_dd48;      // SehDefaultTryLevel

Tuple *__fastcall SehGetScopeGotoLabel(Tuple *from, Tuple *where, int level, void (__fastcall *each)(Tuple *))
{
    for (;;) {
        Tuple *t;
        Tuple *u;
        tagSEHINFO *ti;

        for (t = from->next; t != 0; t = t->next) {
            if (((1 << t->kind) & 0xa0000) != 0 && t->opcode != 0x551) {
                if (t->opcode == 0x54d)
                    break;
                t = (Tuple *)&t->src->field_24;
            }
        }
        if (each != 0)
            each(t);
        for (u = from->next; u != t; u = u->next) {
            unsigned char k = u->kind;
            if (k != 0x19 && k != 0x1a && (k != 0x16 || (u->opcode != 0x599 && u->opcode != 0x598))) {
                if (((1 << k) & 0xa0000) != 0) {
                    if (u->opcode != 0x551)
                        u = (Tuple *)&u->src->field_24;
                } else {
                    switch (u->opcode) {
                    case 0x56e: case 0x56f: case 0x570: case 0x571:
                    case 0x572: case 0x57f: case 0x585: case 0x587:
                    case 0x589: case 0x598: case 0x599:
                        break;
                    default:
                        if (where != 0) {
                            Tuple *c = Copy(u);
                            InsertBefore(where, c);
                        }
                    }
                }
            }
        }
        ti = (tagSEHINFO *)t->field_40;
        while (ti->field_10 != (int)from)
            ti = ti->next;
        level = ti->field_14;
        if (level == tls_dd48)
            return (Tuple *)ti->field_18;
        from = (Tuple *)ti->field_10;
    }
}
