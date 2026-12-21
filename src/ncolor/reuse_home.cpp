// build: /O2
// Reuse the home of a parameter when its name matches the defining symbol.
#include "tuple.h"
#include <string.h>
#include <ctype.h>

struct Name {
    void *field_0;
    const char *text;
};
struct tagSYM {
    unsigned type;
    Name *name;
    unsigned char kind;
    unsigned char flags;
    char pad_a[2];
    tagSYM *source;
    char pad_10[0x30];
    int home;
};
struct Definition {
    Definition *next;
    unsigned index;
};
struct tagNCOLLIFETIME {
    tagNCOLLIFETIME *next;
    tagSYM *sym;
    char pad_8[0xc];
    Definition *def;
    char pad_18[0x18];
    Tuple *home;
    char pad_34[0x18];
    unsigned flags;
};
struct Options {
    char pad_0[0x396];
    unsigned char flags;
};
struct tagFUNC {
    char pad_0[0x68];
    void *field_68;
    char pad_6c[0x78];
    unsigned char flags;
};
extern __declspec(thread) Options *tls_850;
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) Tuple **tls_f654;
extern __declspec(thread) unsigned tls_f6a4;
extern __declspec(thread) Tuple *tls_f6a8;

// @ 0x10065930 open 83% layout: suffix scan, null names and parameter search have a different block order
int __fastcall NColAttemptToReuseParamHome(tagNCOLLIFETIME *life)
{
    if ((tls_850->flags & 1) && (tls_dccc->field_68 || (tls_dccc->flags & 1)))
        return 0;
    if (!life->def || life->def->index > tls_f6a4)
        return 0;
    tagSYM *sym = life->sym;
    if (sym->kind != 4 || !sym->name)
        return 0;
    Tuple *def = tls_f654[life->def->index];
    if (def->dst->kind != KIND_REG || def->dst->sym != sym ||
        def->src->kind != KIND_REG || !def->src->reg || def->src->reg->kind != 1)
        return 0;

    const char *name = sym->name->text;
    unsigned prefix = 0;
    if (name) {
        const char *suffix = name + strlen(name);
        if (suffix == name)
            return 0;
        --suffix;
        while (suffix > name && *suffix != '$' && isdigit((unsigned char)*suffix))
            --suffix;
        if (suffix == name || *suffix != '$')
            return 0;
        prefix = suffix - name;
    }
    tagSYM *param = 0;
    Tuple *p;
    for (p = tls_f6a8->parameters; p; p = p->next) {
        if ((1u << (p->kind & 31)) & 6) {
            param = p->sym;
            const char *candidate = param->source->name->text;
            if (!candidate) {
                if (!name)
                    break;
            } else if (name && strlen(candidate) == prefix && !strncmp(candidate, name, prefix)) {
                break;
            }
        }
    }
    if (!p || (param->flags & 2) || param->home)
        return 0;
    param->home = 2;
    life->home = Tuple::MakeSym(0x4fc, p->type, param);
    life->flags |= 0x80;
    return 1;
}
