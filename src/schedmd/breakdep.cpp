// Break a scheduling dependence by folding the other instruction into
// the base, index, scale or displacement of a memory operand.
#include "accessors.h"
enum tagMEMPOOL : int;
struct tagSYM;
class Tuple {
public:
    int field_0;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags;
    char pad_e[0x1c - 0xe];
    union {
        unsigned operandFlags;
        struct { unsigned exponent : 4; };      // log2 of the index's scale
    };
    int field_20;
    tagSYM *sym;
    union { tagSYM *reg; int immediate; };
    int field_2c;
    Tuple *src, *dst;
    int displacement;

    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    static void Free(Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
};

// Read again at each use, as the original does.
CHECKED_READ(exponent)

struct tagDAGNODE {
    char pad_0[0x1c];
    Tuple *atom;
    char pad_20[6];
    unsigned short count;
};
struct tagDAGEDGE {
    char pad_0[8];
    tagDAGNODE *producer, *consumer;
    char pad_10[6];
    unsigned char action : 5;
    unsigned char removeNode : 1;
};

void DagRemoveDep(tagDAGEDGE *);
void SchRemoveDag(tagDAGNODE *);
void DagMakeForwardControlDep(tagDAGNODE *);
void SchmdUpdateProLogList(Tuple *, Tuple *);
unsigned long MapOpcode(unsigned long);

static __forceinline Tuple *findKind(Tuple *op, unsigned char kind)
{
    while (op && op->kind != kind)
        op = op->next;
    return op;
}

static __forceinline Tuple *findMemory(Tuple *instruction)
{
    Tuple *mem = findKind(instruction->src, 6);
    if (!mem)
        mem = findKind(instruction->dst, 6);
    return mem;
}

static __forceinline int scale(Tuple *op)
{
    int factor = 1 << Read_exponent(op);
    __assume(factor != 0);      // keeps the factor a value of its own: the original does not fold it into the sum
    return factor;
}

static __forceinline void setExponent(Tuple *op, unsigned exponent)
{
    __assume(op != 0);
    op->exponent = exponent;
}

static __forceinline unsigned exponentOf(unsigned factor)
{
    return factor == 1 ? 0 : factor == 2 ? 1 : factor == 4 ? 2 : 3;
}

template<bool subtract>
static __forceinline void adjust(Tuple *mem, Tuple *instruction, int amount)
{
    if (mem->src && instruction->dst->reg == mem->src->reg) {
        if (subtract)
            mem->displacement -= amount;
        else
            mem->displacement += amount;
    }
    if (mem->dst && instruction->dst->reg == mem->dst->reg) {
        if (subtract)
            mem->displacement -= amount * scale(mem);
        else
            mem->displacement += amount * scale(mem);
    }
}

static __forceinline void appendRegister(Tuple *mem, Tuple *instruction, Tuple *source)
{
    Tuple *copy = Tuple::Copy(source->src->next, (tagMEMPOOL)0);
    Tuple::AppendSrc(instruction, copy);
    if (mem->dst)
        mem->src = copy;
    else {
        setExponent(mem, 0);
        mem->dst = copy;
    }
    mem->opcode = MapOpcode(0x4ff);
}

static __forceinline void unlinkOperand(Tuple *instruction, Tuple *&op)
{
    if (op) {
        op->operandFlags &= ~0x80u;
        Tuple::UnlinkSrc(instruction, op);
        Tuple::Free(op);
        op = 0;
    }
}

static __forceinline void copyOperand(Tuple *instruction, Tuple *&op, Tuple *source)
{
    if (source) {
        op = Tuple::Copy(source, (tagMEMPOOL)0);
        op->operandFlags |= 0x80;
        Tuple::AppendSrc(instruction, op);
        op->operandFlags |= 0x40;
    }
}

// @ 0x100e5fa0 open 98% layout: every instruction is there but the profile's copies of small tails: it leaves most of the operand searches as loops tested at the top, and keeps the edge in ecx at the start
int __fastcall SchmdBreakDep(tagDAGEDGE *edge)
{
    tagDAGNODE *node = edge->producer;
    Tuple *producer = node->atom;
    Tuple *consumer = edge->consumer->atom;
    Tuple *mem = findMemory(edge->action < 16 ? consumer : producer);

    switch (edge->action) {
    case 1:
        adjust<false>(mem, producer, producer->src->next->immediate);
        break;
    case 3:
        adjust<true>(mem, producer, producer->src->next->immediate);
        break;
    case 11:
        adjust<false>(mem, producer, 1);
        break;
    case 12:
        adjust<true>(mem, producer, 1);
        break;
    case 16:
        adjust<true>(mem, consumer, consumer->src->next->immediate);
        break;
    case 17:
        adjust<false>(mem, consumer, consumer->src->next->immediate);
        break;
    case 21:
        adjust<true>(mem, consumer, 1);
        break;
    case 22:
        adjust<false>(mem, consumer, 1);
        break;
    case 2:
        appendRegister(mem, consumer, producer);
        break;
    case 18:
        appendRegister(mem, producer, consumer);
        break;
    case 4: {
        unsigned factor = producer->src->next->immediate;
        if (!mem->dst) {
            mem->dst = mem->src;
            setExponent(mem, exponentOf(factor));
            mem->src = 0;
        } else {
            setExponent(mem, exponentOf(scale(mem) * factor));
        }
        // fall through
    }
    case 5:
    case 6: {
        Tuple *addr = findKind(producer->src, 5);
        unlinkOperand(consumer, mem->src);
        unlinkOperand(consumer, mem->dst);
        copyOperand(consumer, mem->src, addr->src);
        copyOperand(consumer, mem->dst, addr->dst);
        mem->opcode = MapOpcode(addr->opcode);
        setExponent(mem, Read_exponent(addr));
        mem->field_2c = addr->field_2c;
        mem->displacement += addr->displacement;
        break;
    }
    case 7:
    case 8: {
        Tuple *addr = findKind(producer->src, 5);
        if (addr->src) {
            mem->src->sym = addr->src->sym;
            mem->src->reg = addr->src->reg;
        } else {
            mem->src->sym = addr->dst->sym;
            mem->src->reg = addr->dst->reg;
        }
        mem->field_2c = addr->field_2c;
        mem->displacement += addr->displacement;
        break;
    }
    case 9:
    case 10: {
        Tuple *addr = findKind(producer->src, 5);
        mem->field_2c = addr->field_2c;
        mem->displacement += addr->displacement * (1 << Read_exponent(mem));
        if (addr->src) {
            mem->dst->sym = addr->src->sym;
            mem->dst->reg = addr->src->reg;
        } else {
            tagSYM *sym = addr->dst->sym;
            mem->dst->sym = sym;
            tagSYM *reg = addr->dst->reg;
            mem->dst->reg = reg;
            setExponent(mem, Read_exponent(mem) + Read_exponent(addr));
        }
        break;
    }
    case 19:
        mem->displacement -= findKind(consumer->src, 5)->displacement;
        break;
    case 20: {
        Tuple *addr = findKind(consumer->src, 5);
        int displacement = mem->displacement;
        displacement -= (1 << Read_exponent(mem)) * addr->displacement;
        mem->displacement = displacement;
        break;
    }
    default:
        // Only the actions assigned by SchmdDepIsBreakable are dispatched here.
        __assume(0);
    }

    DagRemoveDep(edge);
    if (edge->removeNode)
        SchRemoveDag(node);
    else if (!node->count)
        DagMakeForwardControlDep(node);
    SchmdUpdateProLogList(producer, consumer);
    consumer->flags &= ~4;
    producer->flags &= ~4;
    return 1;
}
