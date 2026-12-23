// @ 0x101a11d0 open
#include "tuple.h"

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                 // 0x18
};

struct VectInfo {
    char field_0[0x20];
    Tuple *iv;                  // 0x20
};

class DataDependence {
    static bool __fastcall DD_SimpleIVExpression(Tuple *);
};

bool __fastcall DataDependence::DD_SimpleIVExpression(Tuple *t)
{
    Tuple *src = t->get_src();
    if (((1 << src->kind) & 6) == 0 || !src->sym->def) {
        Tuple *u = t->get_src()->get_ud_link();
        if (u) {
            u = u->get_ud_link();
            if (u)
                u = u->get_ud_link();
        }
    }
    Tuple *s = t->src;
    if (!((1 << s->kind) & 6))
        return false;
    if (!((1 << s->kind) & 6))
        return false;
    if (!s->sym->def)
        return false;
    Tuple *n = s->next;
    if (!((1 << n->kind) & 6))
        return false;
    if (!((1 << n->kind) & 6))
        return false;
    if (!n->sym->def)
        return false;
    Tuple *u = n->ud_link;
    if (!u || !u->ud_link)
        return false;
    if (u->ud_link->kind != 0x1f)
        return false;
    if (((VectInfo *)u->ud_link->field_3c)->iv != u)
        return false;
    if (t->opcode == 0x52c)
        return true;
    if (t->opcode == 0x52d)
        return true;
    return false;
}
