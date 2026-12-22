// Label, scope-goto and transfer rewriting in the flow graph.
#include "flowblocks.h"
#include "accessors.h"

CHECKED_READ(field_48)

struct tagGRAPH;
struct tagGRAPHEDGE;
struct tagGRAPHNODE;
struct tagSYMBOL;

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_10748;
extern __declspec(thread) int tls_dc5c;

char *__fastcall getmem(unsigned int, unsigned int);
tagSYMBOL *__fastcall newlabel();
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
void __fastcall GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
tagARC *__fastcall FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
Tuple *__fastcall FgGetScopeGotoArc(Tuple *);
tagBLOCK *__fastcall FgInsertAirlockBlock(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *);
tagBLOCK *__fastcall FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *, tagBLOCK *);
Tuple *__fastcall FgMakeGoto(Tuple *, Tuple *);
Tuple *__fastcall FgIsTransferTarget(Tuple *, Tuple *);
void __fastcall FgTransferLabelRefsNoRemove(Tuple *, Tuple *);
void __fastcall FgCoalesceNBRefs(Tuple *, Tuple *);
int __fastcall FgCantCoalesceLabel(Tuple *);
void __fastcall FgSetBranchPassCount(Tuple *, Tuple *, unsigned long);

// The graph layer keeps these extra words after an arc's four links.
struct ArcExtra {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned char field_20;
};

// The words a label tuple uses to describe its symbol.
struct LabelExtra {
    char _0[0x10];
    int field_10;
    int field_14;
    Tuple *prev_18;
};

// @ 0x10108be0 open layout: the original puts the symbol-reference test and both pogo checks in cold blocks; the build keeps them inline and uses one stack word fewer
void __fastcall FgDeleteUnusedLabels(tagFUNC *func)
{
    tagFLOWGRAPH *g = func->graph;
    Tuple *end = g->last->last;
    Tuple *t = g->first->marker->next;
    while (t != end) {
        Tuple *next = t->next;
        if (t->kind == KIND_LABEL) {
            Tuple *sym = (Tuple *)t->field_2c;
            if (!sym->field_3c || !sym->field_40) {
                if (sym->field_24 == 0 && ((LabelExtra *)sym)->field_10 == (int)t->prev) {
                    if (tls_1073c == 2 && tls_10748) {
                        Tuple *prev = Tuple::FindPrevInstr(t);
                        if (prev && prev->kind == 0x14 && prev->opcode == 0x58f) {
                            Tuple *d = (Tuple *)prev->dst;
                            if (d->opcode == 0xf) continue;
                        }
                        Tuple *nxt = Tuple::FindNextInstr(t);
                        if (nxt && nxt->kind == 0x14 && nxt->opcode == 0x58f) {
                            Tuple *d = (Tuple *)nxt->dst;
                            if (d->opcode == 0x10) continue;
                        }
                    }
                    Tuple::Unlink(t);
                    Tuple::Free(t);
                }
            }
        }
        t = next;
    }
}

// @ 0x100470c0 open layout: the original moves the transfer-target, new-label and jump blocks into the cold area; the build keeps them inline
void __fastcall FgRedirectTransfer(tagFUNC *func, tagARC *arc, tagBLOCK *block)
{
    tagBLOCK *from = arc->source;
    Tuple *label = Tuple::FindNextBB(from->last, 0x1a);
    Tuple *t = from->marker;
    while (t && ((1u << t->kind) & 0xa0000) == 0)
        t = t->next;
    if (!t) {
        t = Tuple::FindNextBB(block->last, 0x1a);
        if (!t)
            t = FgMakeGoto(label, (Tuple *)block);
    }
    Tuple *target = FgIsTransferTarget(t, label);
    Tuple *newLabel = Tuple::FindNextBB(((tagBLOCK *)target)->last, 0x1a);
    if (newLabel) {
        Tuple::ReplaceBranchTarget(target, newLabel, 0);
        return;
    }
    newLabel = FgMakeLabelInBlock(newlabel(), ((tagBLOCK *)target)->next);
    GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)arc);
    FgMakeGoto(newLabel, label);
}

// @ 0x1016bfb0 open layout: most of the opcode tests live in the original's cold blocks; the build keeps them in the main line
tagBLOCK *__fastcall FgInsertSafeAirlockBlock2(tagFUNC *func, tagARC *arc, tagBLOCK *a, tagBLOCK *b, tagBLOCK **end)
{
    tagBLOCK *airlock = FgInsertAirlockBlock(func, arc, a, b);
    Tuple *prev = Tuple::FindPrevInstrBB(airlock->marker);
    if (!prev || prev->kind != 0x11 || prev->field_3c || prev->opcode == 0x54d)
        return airlock;
    unsigned op = prev->opcode;
    if (op == 0x5bb || op == 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
        return airlock;
    ArcExtra *use = (ArcExtra *)prev->block->loop;
    if (use && !use->field_20) {
        FgSplitBlock(func, airlock, prev);
        tagARC *edge = (tagARC *)GrFindEdge((tagGRAPHNODE *)airlock, (tagGRAPHNODE *)*end);
        GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)edge);
        FgAddArc(func, arc->source, airlock);
        FgAddArc(func, airlock, *end);
    }
    return airlock;
}

// @ 0x100b2b10 open 70% layout: the original places the flag-setting and NB-ref blocks after the loop; the build emits them in path order
void __fastcall FgCoalesceLabelGroup(Tuple *a, Tuple *b, Tuple *end)
{
    Tuple *t = a->next;
    Tuple *last = b->next;
    while (t != last) {
        Tuple *next = t->next;
        if (t->kind != KIND_LABEL) {
            t = next;
            continue;
        }
        Tuple *sym = (Tuple *)t->field_2c;
        if ((Read_field_48(sym) >> 2 & 1) != 0) {
            FgCoalesceNBRefs(t, b);
            t = next;
            continue;
        }
        FgTransferLabelRefsNoRemove(t, b);
        if (FgCantCoalesceLabel(t)) {
            t = next;
            continue;
        }
        if ((Read_field_48(sym) & 1) != 0) {
            ((Tuple *)b->field_2c)->field_48 |= 4;
            if ((Read_field_48(sym) >> 4 & 1) != 0)
                ((Tuple *)b->field_2c)->field_48 |= 0x10;
        }
        Tuple::MoveBefore(t, (Tuple *)((char *)b + 0x18));
        t = next;
    }
}

// @ 0x10178ac0 open layout: the original keeps the count block and the getmem path out of line; the build emits them inline with two stack words
void __fastcall FgRelocateLabelsForMerge(Tuple *a, Tuple *b, Tuple *end, Tuple *stop, unsigned long count, int flag)
{
    Tuple *p = a->next;
    Tuple *q = b->next;
    while (p != q) {
        if (p->kind == KIND_LABEL || p->opcode == 0x59e)
            break;
        if (q->kind == KIND_LABEL || q->opcode == 0x59e)
            break;
        if (q == stop)
            break;
        p = p->next;
        q = q->next;
        if (p != end)
            break;
    }
    if (p == q)
        return;
    Tuple *old = p;
    p = p->next;
    if (q->kind == KIND_LABEL) {
        if (old->kind == KIND_LABEL) {
            Tuple::MoveBefore(q, old);
        } else {
            Tuple::MoveAfter(q, old);
            FgTransferLabelRefsNoRemove(old, q);
            int *slot = (int *)getmem(8, 0);
            slot[0] = tls_dc5c;
            slot[1] = (int)old;
            tls_dc5c = (int)slot;
            FgSetBranchPassCount(old, q, count);
            p = (Tuple *)((char *)p + 4);
        }
    }
    if (flag)
        p = p->next;
}

// @ 0x101ab930 open layout: the original's arc-rewiring cases live in cold blocks; the build keeps them in the main line
int __fastcall FgFixScopeGotoFlow(tagFUNC *func)
{
    int result = 0;
    Tuple *t = func->graph->first->marker;
    Tuple *last = nullptr;
    while (t) {
        Tuple *u = (Tuple *)t->block->loop;
        if (u && (u->opcode == 0x54b || u->opcode == 0x54c)) {
            last = u;
            break;
        }
        t = t->next;
    }
    Tuple *s = func->graph->first->marker;
    while (s) {
        Tuple *u = (Tuple *)s->block->loop;
        if (u && u->opcode == 0x551) {
            tagARC *edge = (tagARC *)FgGetScopeGotoArc(u);
            ArcExtra *rec = (ArcExtra *)u;
            FgAddArc(func, (tagBLOCK *)rec->field_18, (tagBLOCK *)rec->field_10);
            GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)edge);
            result = 1;
            break;
        }
        s = s->next;
    }
    if (last) {
        ArcExtra *rec = (ArcExtra *)last;
        tagARC *edge = (tagARC *)rec->field_14;
        if (edge) {
            GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)edge);
            FgAddArc(func, (tagBLOCK *)last, (tagBLOCK *)rec->field_18);
        }
    }
    return result;
}
