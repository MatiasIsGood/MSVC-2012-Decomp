// @ 0x10191200 open 50%
// vect_dd.obj: DataDependence::DD_ClimbStmtDDGraph - numbers the blocks of the statement
// dependence graph depth-first (Tarjan style: field_48 the number, field_4c the low value,
// field_2c "on stack") and pops each finished SCC into a 0x1c-byte record.

struct tagBLOCK;
struct tagSCC;
class Tuple;

class DataDependence {
private:
    static void __fastcall DD_ClimbStmtDDGraph(tagBLOCK *blk, int arg, int *count, int *sccCount,
        tagBLOCK **stack, int *top);
    static void __fastcall DD_PushStmtIntoContainingSCC(tagBLOCK *blk);
};

struct Tuple {
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    char pad_0d[0x17];
    void *field_24;                 // 0x24
    void *field_28;                 // 0x28
    void *field_2c;                 // 0x2c
    void *src;                      // 0x30
    void *dst;                      // 0x34
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    char field_8[0x14];
    Tuple *first;                   // 0x1c
    Tuple *end;                     // 0x20
    char field_24[8];
    int field_2c;                   // 0x2c
    tagSCC *field_30;               // 0x30
    char field_34[0x14];
    unsigned field_48;              // 0x48
    unsigned field_4c;              // 0x4c
};

struct tagSCC {
    char field_0[0x10];
    unsigned field_10;              // 0x10
    unsigned field_14;              // 0x14
    char field_18[4];
};

struct tagDDEdge {
    char field_0[4];
    void *field_4;                  // 0x04
    char field_8[8];
    tagDDEdge *field_10;            // 0x10
    void *field_14;                 // 0x14
    char field_18[8];
    int field_20;                   // 0x20
};

char *__fastcall getmem(unsigned pool, unsigned size);

__declspec(noinline) void __fastcall DataDependence::DD_PushStmtIntoContainingSCC(tagBLOCK *)
{
}

void __fastcall DataDependence::DD_ClimbStmtDDGraph(tagBLOCK *blk, int arg, int *count, int *sccCount,
    tagBLOCK **stack, int *top)
{
    ++*count;
    unsigned n = *count;
    blk->field_48 = n;
    blk->field_4c = n;
    stack[*top] = blk;
    ++*top;
    blk->field_2c = 1;
    for (Tuple *t = blk->first->next; t != blk->end; t = t->next) {
        int pushed = 0;
        if (t->opcode == 0x512) {
            if (((Tuple *)t->dst)->kind == 6)
                ;
            pushed = 1;
        } else if (t->opcode == 0x510) {
            pushed = 1;
        }
        if (pushed) {
            DD_ClimbStmtDDGraph((tagBLOCK *)t->field_24, arg, count, sccCount, stack, top);
        }
    }
    if (blk->field_48 == blk->field_4c && blk->field_48 != 0) {
        tagBLOCK *b;
        do {
            ++*sccCount;
            tagSCC *scc = (tagSCC *)getmem(0x21, 0x1c);
            scc->field_10 = *sccCount;
            scc->field_14 = arg;
            --*top;
            b = stack[*top];
            b->field_30 = scc;
            DD_PushStmtIntoContainingSCC(b);
            b->field_2c = 0;
            scc->field_10 = *sccCount;
        } while (b != blk);
    }
}
