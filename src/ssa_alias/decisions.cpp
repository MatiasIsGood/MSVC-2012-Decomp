// SSA decision passes: renaming, web marking and tree comparison.
#include "decls.h"
#include "accessors.h"

CHECKED_READ(kind)

CHECKED_READ(field_24)

// @ 0x10169a70 open 74% other: the three rename-stack rollback walks are not yet reconstructed byte for byte
void __fastcall SsaOptEnd(tagBLOCK *block, int a2, int a3, SSACLASS cls)
{
    tagBV *bv;
    tagSBV *node;
    tagOPTRENAME *obj;
    Tuple *t;
    unsigned cl, mask;
    int idx;
    tagOPTRENAME *slot = 0;
    tagSBVNEXTPOS pos;

    if (!a2)
        return;

    if ((unsigned)cls == 1) {
        tagBV *list = (tagBV *)tls_11478;
        idx = (int)SbvNextEx(list, &pos);
        while (idx != -1) {
            obj = ((tagOPTRENAME **)tls_11460)[idx];
            if (obj) {
                if (obj->field_4 == (int)block) {
                    t = obj->field_8;
                    if (t) {
                        if (Read_kind(t) == 1) {
                            Tuple *r = (Tuple *)t->field_28;
                            if (!r || Read_kind(r) != 1 ||
                                (int)((tagSYM *)Read_field_24(t))->field_20 !=
                                    ((tagSYM *)block)->field_20 + 0x89e4) {
                                obj->state = 3;
                                SsaInsertVirtualDominanceFrontier(obj, block, 2);
                            }
                        } else {
                            mask = 1u << Read_kind(t);
                            if ((mask & 6) == 0 || !((Tuple *)Read_field_24(t))->prev ||
                                !((Tuple *)((Tuple *)Read_field_24(t))->prev)->field_18) {
                                cl = Read_kind(t);
                                if (cl == 6 || (cl == 1 && ((Tuple *)t->field_28) &&
                                                ((Tuple *)t->field_28)->kind == 1)) {
                                    obj->state = 3;
                                    SsaInsertVirtualDominanceFrontier(obj, block, 2);
                                }
                            }
                        }
                    }
                }
            }
            pos.node = 0; pos.bits0 = 0; pos.bits1 = 0;
            idx = (int)SbvNextEx(0, &pos);
        }
        return;
    }

    bv = tls_11474 ? *tls_11474 : (tagBV *)0;
    if (!bv || !(node = bv->nodes))
        return;

    unsigned bits0 = node->bits0, bits1 = node->bits1;
    slot = (tagOPTRENAME *)bits1;
    if (bits0) {
        unsigned b = bits0;
        int base = 0;
        do {
            unsigned bit = 0;
            while (!(b & (1u << bit))) ++bit;
            idx = base + bit;
            cl = (unsigned)idx & 0x3f;
            bits0 &= (unsigned)BIT_clear_masks[cl];
            bits1 &= (unsigned)g_100011b4[cl];
            slot = (tagOPTRENAME *)bits1;
            base += 32;
            b >>= 5;
        } while (b && base < 64);
        if (idx == -1)
            return;
    }

    for (;;) {
        obj = tls_11464[idx];
        if (obj && (t = obj->field_8) != 0 && (t->field_14 & 3) != 1 &&
            obj->field_4 == (int)block) {
            if (Read_kind(t) == 1) {
                Tuple *r = (Tuple *)t->field_28;
                if (!r || Read_kind(r) != 1 ||
                    (int)((tagSYM *)Read_field_24(t))->field_20 !=
                        ((tagSYM *)block)->field_20 + 0x89e4) {
                    SsaInsertVirtualDominanceFrontier(obj, block, 1);
                    obj->state = 3;
                }
            } else {
                mask = 1u << Read_kind(t);
                if ((mask & 6) != 0 && ((Tuple *)Read_field_24(t)) &&
                    ((Tuple *)((Tuple *)Read_field_24(t))->prev)->field_18 &&
                    Read_kind(t) == 1 && ((Tuple *)t->field_28) &&
                    ((Tuple *)t->field_28)->kind == 1) {
                    // already handled below
                }
                cl = Read_kind(t);
                mask = 1u << cl;
                if ((mask & 6) == 0 ||
                    !((Tuple *)Read_field_24(t))->prev ||
                    !((Tuple *)((Tuple *)Read_field_24(t))->prev)->field_18 ||
                    cl != 1 || !((Tuple *)t->field_28) ||
                    ((Tuple *)t->field_28)->kind == 1) {
                    obj->state = 3;
                    if (((Tuple *)obj->field_8)->kind != 0)
                        SsaInsertVirtualDominanceFrontier(obj,
                            (tagBLOCK *)((Tuple *)obj->field_8)->field_28, 3);
                } else {
                    obj->state = 3;
                    SsaInsertVirtualDominanceFrontier(obj, block, 3);
                }
            }
        }
        if (bits0) {
            unsigned b = bits0;
            int base = 0;
            int found = 0;
            while (b && !found) {
                unsigned bit = 0;
                while (!(b & (1u << bit))) ++bit;
                idx = base + bit;
                cl = (unsigned)idx & 0x3f;
                bits0 &= (unsigned)BIT_clear_masks[cl];
                bits1 &= (unsigned)g_100011b4[cl];
                slot = (tagOPTRENAME *)bits1;
                found = 1;
            }
            if (idx == -1)
                return;
        } else {
            node = node->next;
            if (!node)
                return;
            bits0 = node->bits0;
            bits1 = node->bits1;
            int base = ((tagSBV *)node->next) ? 0 : 32;
            (void)base;
            if (!bits0)
                return;
        }
    }
}

// @ 0x1005d5c0 open other: phi renaming walk with cold alias-test blocks not yet reconstructed
void __fastcall SsaGoptRenamePhis(tagARC *arc, SSACLASS cls)
{
    tagBLOCK *dest = arc->destination;
    int index = 0;
    for (tagARC *p = dest->incoming; p; p = p->nextIn) {
        if (p == arc)
            break;
        ++index;
    }

    if ((unsigned)cls == 3) {
        Tuple *t;
        for (t = dest->first; t != dest->last; t = t->next) {
            if (t->opcode != 0x529)
                continue;
            Tuple *leaf = (Tuple *)t->src;
            if (leaf->kind == 7) {
                unsigned hash = (unsigned)SsaOptHshLeaf(leaf);
                tagOPTRENAME *def = tls_11464[hash];
                if (!def || def->state == 3)
                    continue;
                unsigned n = index;
                Tuple *p = leaf;
                while (n--) p = p->next;
                ((Tuple *)def->field_8)->prev = p;
                ++def->field_10;
                continue;
            }
            if (NoCodeGenPass) {
                if (leaf->kind == 1 || leaf->kind == 2) {
                    Tuple *src = (Tuple *)leaf->field_28;
                    tagOPTRENAME *def = 0;
                    if (leaf->kind == 1)
                        def = SsaOptTos(SsaOptHshLeaf(leaf), leaf);
                    else
                        def = tls_11464[SsaOptHshLeaf(leaf)];
                    if (def && def->state != 3) {
                        unsigned n = index;
                        Tuple *p = leaf;
                        while (n--) p = p->next;
                        ((Tuple *)def->field_8)->prev = p;
                        ++def->field_10;
                    }
                }
            }
        }
        return;
    }

    if ((unsigned)cls == 1) {
        for (Tuple *t = dest->first; t != dest->last; t = t->next) {
            if (t->opcode != 0x529) {
                if (t->kind == 0x1a) {
                    tagOPTRENAME *def = SsaOptTos(SsaOptHshLeaf(t), t);
                    if (def && def->state != 3) {
                        Tuple *p = t;
                        for (unsigned n = index; n; --n) p = p->next;
                        ((Tuple *)def->field_8)->prev = p;
                        ++def->field_10;
                    }
                }
                continue;
            }
            Tuple *leaf = (Tuple *)t->src;
            if (leaf->kind == 7)
                SsaOptRenamePhiArg(t, index);
            else if (leaf->kind == 1 || leaf->kind == 2) {
                tagOPTRENAME *def = SsaOptTos(SsaOptHshLeaf(leaf), leaf);
                if (def && def->state != 3) {
                    Tuple *p = leaf;
                    for (unsigned n = index; n; --n) p = p->next;
                    ((Tuple *)def->field_8)->prev = p;
                    ++def->field_10;
                }
            }
        }
    }
}

void __fastcall SsaGoptPartial(tagFUNC *func);

void __fastcall SsaMarkWebsOfUselessPhis(tagBLOCK *block, tagBV *bv);

// @ 0x1017be00 open other: tree comparison with the cold leaf-comparison path not yet reconstructed byte for byte
int __fastcall SsaCmpTupleTrees(Tuple *a, Tuple *b)
{
    if (a == b)
        return 1;
    if (!a || !b)
        return 0;
    if (a->opcode != b->opcode)
        return 0;
    unsigned char ka = a->kind, kb = b->kind;
    if ((1u << ka & 0xffe) == 0 || (1u << kb & 0xffe) == 0)
        return 0;
    if (ka != kb)
        return 0;
    if ((1u << ka & 6) != 0) {
        if (!((Tuple *)a->field_24)->field_18 || !((Tuple *)b->field_24)->field_18)
            return 0;
    }
    if (!a->type.IsCompatibleWith(b->type))
        return 0;
    if (Tuple::CmpMemRefFields(a, b))
        return 0;

    Tuple *srcA = a->src, *srcB = b->src, *dstA = a->dst, *dstB = b->dst;
    if ((srcA != 0) != (srcB != 0))
        return 0;
    if ((dstA != 0) != (dstB != 0))
        return 0;
    if (srcA) {
        if (!SsaCmpTupleTrees(srcA, srcB))
            return 0;
        if (dstA && !SsaCmpTupleTrees(dstA, dstB))
            return 0;
    }
    if ((1u << ka & 0x60) == 0) {
        if (a->opcode == 0x514 || a->opcode == 0x510)
            return 1;
        if (a->opcode <= 0x52b || a->opcode > 0x52e)
            return 0;
        if (((Tuple *)a->src)->field_28 != (int)((Tuple *)b->src)->type.bits)
            return 0;
        if (a->opcode == 0x514) {
            unsigned short t1 = (unsigned short)a->src->type.bits & 0xfff;
            unsigned short t2 = (unsigned short)*(unsigned short *)((char *)b->src + 0x10) & 0xfff;
            if (t1 > t2)
                return 0;
            if (((Tuple *)a->src)->field_24 != ((Tuple *)b->src)->field_24)
                return 0;
            return 1;
        }
        return 1;
    }
    if (((Tuple *)a->field_28)->opcode == 0x555) {
        if (!Tuple::IsOpcodeSignSensitive(0x555))
            return 1;
    }
    return 1;
}

// @ 0x1005e290 open 61% other: associative-definition check with its alias and range tests not yet reconstructed byte for byte
tagOPTRENAME *__fastcall SsaOptCheckAssociateDef(tagOPTRENAME *def, Tuple *t,
                                                  Tuple *t2, tagBLOCK *block, int kind)
{
    if (t->kind == 2) {
        Tuple *s = (Tuple *)t->field_28;
        if (s && s->kind == 2 && GrgIsDummyGlobreg((tagSYM *)Read_field_24(s)))
            return def;
        return 0;
    }
    if (t->kind != 1)
        return 0;
    Tuple *r = (Tuple *)t->field_28;
    if (!r || r->kind == 2) {
        if (r && GrgIsDummyGlobreg((tagSYM *)Read_field_24(r)))
            return def;
        return 0;
    }
    Tuple *s = (Tuple *)t->src;
    if (!s)
        return def;
    Tuple *s2 = (Tuple *)s->field_28;
    if (!s2)
        return 0;
    if (s2->kind == 2 && GrgIsDummyGlobreg((tagSYM *)Read_field_24(s2)))
        return def;

    Tuple *q = (Tuple *)s2->field_28;
    int hi = q->field_28;
    int lo = Read_field_24(q) + hi;
    tagSYM *sym = (tagSYM *)Read_field_24(q);
    if (sym->field_20 != (unsigned)hi)
        return 0;
    int rhi = r->field_28;
    int rlo = Read_field_24(r) + rhi;
    tagSYM *rsym = (tagSYM *)Read_field_24(r);
    if (rsym->field_20 != (unsigned)rhi)
        return 0;
    if (hi > rhi || lo < rlo)
        return 0;
    if (hi == rhi && lo == rlo)
        return def;
    if (sym != rsym && (sym->field_20 & 0xfff) >= 4)
        return 0;

    unsigned base = (unsigned)sym->field_20 >> 12 & 0x1f;
    unsigned mask = 1u << base;
    if ((mask & 0x1e) == 0) {
        if (base == 5)
            return 0;
        if (base == 12 || base == 13 || base == 14)
            return def;
    }
    if (s2 == r)
        return def;

    if (q->field_20 <= 0x20) {
        if (s2->kind != 1 || ((tagSYM *)Read_field_24(s2))->field_20 != (unsigned)(Read_field_24(q) + hi))
            return 0;
        if ((s2->type.bits & 0xfff) < 4 && base != 5 && base < 12)
            return 0;
    }
    if (block->first->opcode != 0x52a)
        return 0;

    Tuple *u = (Tuple *)s->field_20;
    if (!u)
        return 0;
    tagSYM *usym = SsaOptUnaliasedScalarSym((Tuple *)u->field_28);
    int uhi = usym ? ((Tuple *)usym->field_28)->field_28 : 0;
    int ulo = usym ? ((Tuple *)usym->field_28)->field_24 + uhi : 0;
    if (uhi > hi || ulo < lo)
        return 0;
    if (rlo < ulo)
        return 0;
    if (rhi < uhi)
        return 0;
    SsaOptInsertRho(t, t2, def, block);
    return SsaOptTos(kind, (Tuple *)def);
}

// @ 0x1005dbf0 open other: push-def rename with its pool and stack bookkeeping not yet reconstructed byte for byte
tagOPTRENAME *__fastcall SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *t2,
                                              int hash, tagBLOCK *block)
{
    tagOPTRENAME *result;
    if ((unsigned)ctx == 1)
        return tls_11464[hash];

    if (!(t->field_14 & 3)) {
        int n = ++tls_114dc;
        t->field_14 = (n << 2) ^ ((unsigned)ctx & 3);
        if ((unsigned)ctx == 2) {
            t->field_18 = t2;
            if (n >= tls_114a8) {
                SsaRealloc(tls_114a8, 1);
                return SsaOptPushDefRename(t, ctx, t2, hash, block);
            }
            ((Tuple **)tls_11488)[t->field_14 >> 2] = t2;
        }
    }

    tagSBVNEXTPOS pos;
    tagBV *bv = 0;
    tagOPTRENAME *stack = SsaObtainStackAndBv(t, t2, &bv);
    tagOPTRENAME *p = stack + (t->field_14 >> 2);
    int idx = p->state;
    int global = idx & ~0x3f;
    if (idx >= (int)tls_state[0x1f8] + 8) {
        if (((int)tls_state[0x1f0]) >= 0x28) {
            tagOPTRENAME *q = (tagOPTRENAME *)((char *)tls_state + 0x1f4);
            char *np = (char *)q + 0x28;
            *(char **)((char *)tls_state + 0x1f4) = np;
            *(int *)((char *)tls_state + 0x1f0) -= 0x28;
            q->state = (int)t;
            q->field_8 = (Tuple *)t2;
            q->field_4 = hash;
            q->field_10 = 0;
            idx = (int)q;
        } else {
            void *pool = GetPool();
            char *np = (char *)pool + 8;
            *(char **)pool = *(char **)((char *)tls_state + 0x1f4);
            *(int *)((char *)tls_state + 0x1f8) = *(int *)((char *)tls_state + 0x1f0);
            *(char **)((char *)tls_state + 0x1e8) = (char *)pool;
            *(char **)((char *)tls_state + 0x1f4) = np;
            *(int *)((char *)tls_state + 0x1f0) = (int)np - (int)pool - 0x28;
            memset(np, 0, (unsigned)(*(int *)(np - 8 + 4)) & ~3u);
            *(int *)((char *)tls_state + 0x1ec) += 0x28;
        }
    }
    p->state = idx;

    unsigned mask = (unsigned)hash & ~0x3f;
    if (*(int *)((char *)tls_state + 0x114b8)) {
        tagWeb *w = WEB_TABLE[*((signed char *)((char *)t2 + 4))];
        if (w) {
            tagWeb *nw = (tagWeb *)getmem(0xa0, 0xa0);
            tagWeb *end = w + 1;
            while (end->next) end = end->next;
            end->next = nw;
            nw->field_10 = (int)w;
            nw->next = 0;
            nw->bits1 |= (unsigned)BIT_masks[(unsigned)hash & 0x3f];
            nw->bits2 |= (unsigned)g_100013b4[(unsigned)hash & 0x3f];
        }
    } else {
        tagWeb *w = (tagWeb *)getmem(0x17, 0xc);
        w->next = 0;
        w->field_14 = (int)t;
        w->field_10 = 0;
        w->bits1 = 0;
        w->bits2 = 0;
    }

    if (t->src && ((Tuple *)t->src)->opcode == 0x529)
        tls_11484[t->field_14 >> 2] = stack;
    result = stack + (t->field_14 >> 2);
    return result;
}

// @ 0x1005d820 open other: leaf hash function with the two hash chains not yet reconstructed byte for byte
int __fastcall SsaOptHshLeaf(Tuple *t)
{
    unsigned char kind = t->kind;
    Tuple *sym = (Tuple *)t->field_24;

    if (!NoCodeGenPass) {
        if (kind == 1) {
            if (t->field_28 && ((Tuple *)t->field_28)->kind == 2)
                return ((Tuple *)t->field_28)->field_20;
            return t->field_20;
        }
        if (kind != 2)
            return SsaOptHshEa(t);
        if (((Tuple *)sym->field_28)->type.bits)
            return ((Tuple *)((Tuple *)sym->field_28)->field_28)->field_20;
        if (sym->kind != 4 && sym->kind != 5 && sym->kind != 6)
            return SsaOptHshEa(t);
        return sym->field_20;
    }

    if (sym && sym->kind == 4 && !(sym->flags & 2) &&
        !((Tuple *)sym->field_28)->type.bits) {
        unsigned bucket = (unsigned)(((Tuple *)sym->field_28)->field_20) % 0xd3;
        void **table = (void **)tls_11490;
        HEntry *e = (HEntry *)table[bucket];
        while (e) {
            Tuple *cand = (Tuple *)e->tuple;
            if (tls_114b8) {
                if (cand->field_20 == sym->field_20 && cand->kind == sym->kind)
                    return e->hash;
            } else if (((Tuple *)sym->field_20)->field_20 == cand->field_20 &&
                       ((Tuple *)sym->field_20)->kind == cand->kind) {
                return e->hash;
            }
            e = (HEntry *)e->next;
        }
        if (((int)tls_state[0x1f8]) >= 0x10) {
            if (((int)tls_state[0x1f0]) >= 0x10) {
                char *p = (char *)tls_state + 0x1e0;
                *(char **)p = (char *)((int)p + 0x10);
                *(int *)((char *)tls_state + 0x1e4) -= 0x10;
            } else {
                void *pool = GetPool();
                char *p = (char *)pool + 8;
                *(char **)pool = *(char **)((char *)tls_state + 0x1e8);
                *(char **)((char *)tls_state + 0x1e0) = *(char **)((char *)tls_state + 0x1d8);
                *(char **)((char *)tls_state + 0x1e4) = *(char **)((char *)tls_state + 0x1dc);
                *(char **)((char *)tls_state + 0x1e8) = (char *)pool;
                *(char **)((char *)tls_state + 0x1d8) = p;
                *(int *)((char *)tls_state + 0x1dc) = (int)p - (int)pool - 0x10;
                memset(p, 0, (unsigned)(*(int *)(p - 8 + 4)) & ~3u);
                *(int *)((char *)tls_state + 0x1e0) += 0x10;
            }
        } else {
            SsaIncreaseCurrentVarLimit();
        }
        HEntry *e2 = (HEntry *)getmem(0xc, 0xc);
        e2->hash = ++tls_114a0;
        e2->tuple = sym;
        e2->next = table[bucket];
        table[bucket] = e2;
        return tls_114a0;
    }

    if (kind == 1) {
        if (t->field_28 && ((Tuple *)t->field_28)->kind == 2) {
            if (GrgIsDummyGlobreg((tagSYM *)((Tuple *)t->field_28)->field_24))
                return t->field_20;
            return SsaOptHshSymAddr(t);
        }
        return SsaOptHshSymAddr(t);
    }
    if (kind == 2) {
        unsigned b2 = (unsigned)(((Tuple *)sym->field_28)->field_20) % 0xd3;
        void **tab2 = (void **)tls_1148c;
        HEntry *h = (HEntry *)tab2[b2];
        while (h) {
            Tuple *cand = (Tuple *)h->tuple;
            if (cand->kind == 2 &&
                ((Tuple *)((Tuple *)cand->field_24)->field_28)->field_20 ==
                    ((Tuple *)((Tuple *)sym->field_28)->field_28)->field_20)
                return h->hash;
            h = (HEntry *)h->next;
        }
        HEntry *n = (HEntry *)getmem(0xc, 0xc);
        n->hash = ++tls_1149c;
        n->tuple = sym;
        n->next = (void *)tab2[b2];
        tab2[b2] = n;
        return tls_1149c;
    }
    unsigned k = 1u << kind;
    if ((k & 0x18) != 0)
        return SsaOptHshConst(t);
    if (kind == 6)
        return SsaOptHshIndir(t);
    if (kind == 5)
        return SsaOptHshConst(t);
    return SsaOptHshEa(t);
}

// @ 0x1005bb60 open other: the Lopt rename walk with its many opcode cases not yet reconstructed byte for byte
void __fastcall SsaLoptRename(tagFUNC *func, int a2, SSACLASS cls)
{
    tagBLOCK *b = *(tagBLOCK **)((char *)func + 8);
    if (!b)
        return;
    tagBV **tls = (tagBV **)((char *)tls_state + 8);

    for (; b; b = b->next) {
        for (Tuple *t = b->first; t != b->last; t = t->next) {
            if (t->kind == 0x17) {
                if (cls == 3) {
                    for (tagARC *arc = b->outgoing; arc; arc = arc->nextOut)
                        if (arc->destination) {
                            Tuple *p = arc->destination->first;
                            if (p) p->field_14 = (int)arc->destination;
                        }
                }
                continue;
            }
            unsigned op = (unsigned)t->opcode;
            unsigned kind = t->kind;
            if ((t->flags & 1) == 0) {
                if (kind == 0x15 && op == 0x555)
                    continue;
                if (op != 0x577 && op != 0x547 && op != 0x54e && op != 0x54d && op != 0x54c)
                    continue;
            }
            if (kind == 0x15 && op == 0x577) {
                if (cls == 3)
                    SsaLoptRenameInstrUnaliased(t, b, 1);
                else
                    SsaLoptRenameInstrOperation(t, b, a2);
                continue;
            }
            if (op == 0x547 || op == 0x54e || op == 0x54d || op == 0x54c || kind == 0x14) {
                if (op == 0x547) {
                    if (cls == 1)
                        SsaLoptRenameInstrUnaliased(t, b, 1);
                }
                continue;
            }
            if (*(int *)((char *)tls + 0x114c8) == 0 && t->field_25 != 0x12) {
                if (t->field_25 != 0x12) {
                    if (kind == 0x15 && op == 0x555) {
                        if (cls == 1)
                            SsaLoptRenameInstrUnaliased(t, b, 0);
                    } else if (op != 0x54e && op != 0x54c && op != 0x547 && op != 0x54d && kind != 0x14) {
                        if (cls != 3 || !*(int *)((char *)tls + 0x114c8)) {
                            if (t->field_24 == (int)b)
                                SsaLoptRenameInstrUnaliased(t, b, 1);
                        }
                    }
                }
            }

            if (cls == 3) {
                tagOPTRENAME *def = tls_11464[SsaOptHshLeaf(t)];
                if (def && def->state != 3) {
                    t->field_14 = (int)def->field_8;
                    ++def->field_10;
                } else {
                    SsaOptPushDefRename(t, (SSA_CONTEXT)1, t, SsaOptHshLeaf(t), b);
                }
            }
            SsaOptEnd(b, a2, 0, cls);

            if (cls == 3) {
                tagBV *list = (tagBV *)tls_11474;
                tagSBVNEXTPOS pos;
                int idx = (int)SbvNextEx(list, &pos);
                while (idx != -1) {
                    tagOPTRENAME *def = tls_11464[idx];
                    if (def) {
                        int wi = *(signed char *)((char *)def + 4);
                        tagWeb *w = WEB_TABLE[wi];
                        if (w) {
                            w->field_10 = (int)def;
                            def->next = (tagOPTRENAME *)w->next;
                        }
                    }
                    pos.node = 0; pos.bits0 = 0; pos.bits1 = 0;
                    idx = (int)SbvNextEx(0, &pos);
                }
            }
            if (cls != 3)
                SsaLoptTerminatePartials(b);

            Tuple *leaf = (Tuple *)t->src;
            while (leaf) {
                if (SsaOptIsAliasedRenameCandidate(leaf)) {
                    leaf->field_24 = 1;
                    break;
                }
                leaf = leaf->next;
            }
            if (t->kind == 0xc)
                SsaOptKillReaching(t, b, cls);
            leaf = (Tuple *)t->dst;
            while (leaf) {
                if (SsaOptIsAliasedRenameCandidate(leaf)) {
                    leaf->field_24 = 1;
                    break;
                }
                leaf = leaf->next;
            }
            if (t->opcode == 0x529) {
                if (t->src && t->src->kind == 7)
                    SsaLoptRenameLval(t, (Tuple *)t->src, b, 3);
            }
            if (t->opcode == 0x555)
                continue;
            SsaLoptRenameRval(t, (Tuple *)t->src, b, cls);
            SsaLoptPushEntryTup(t, b, cls);
        }
    }

    if (cls == 3) {
        SbvFreeList((tagBV *)tls_11474);
        SbvFreeList((tagBV *)tls_11478);
        SbvFreeList((tagBV *)tls_1147c);
    }
    if (*(int *)((char *)tls + 0x1146c)) {
        tagSBVNEXTPOS pos;
        int idx = (int)SbvNextEx((tagBV *)tls_1146c, &pos);
        while (idx != -1) {
            tagSYM *sym = SymKeyToSym((unsigned)idx);
            sym->field_9 |= 2;
            sym->field_a |= 0x80;
            pos.node = 0; pos.bits0 = 0; pos.bits1 = 0;
            idx = (int)SbvNextEx(0, &pos);
        }
    }
    freemem(0x19);
}

void __fastcall SsaGoptRenameLvals(tagBLOCK *block, Tuple *list, SSACLASS cls);
