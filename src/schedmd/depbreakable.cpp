// Select a dependence rewrite for SchmdBreakDep. True dependences fold
// the producer into a memory use. Anti-dependences undo the later update.
#include "tuple.h"
#include "sym.h"
#include "symtab.h"

struct tagDAGNODE;
struct tagDAGEDGE {
    int field_0;
    tagDAGEDGE *next;
    tagDAGNODE *producer;
    tagDAGNODE *consumer;
    unsigned flags;
    unsigned short stall;
    unsigned char action : 5;
    unsigned char removeNode : 1;
};
struct tagDAGNODE {
    char pad_0[8];
    tagDAGEDGE *edges;
    char pad_c[0x10];
    Tuple *atom;
    char pad_20[8];
    unsigned short breakable;
    char pad_2a[0x16];
    unsigned char flags;
};

extern __declspec(thread) int tls_dd08;
extern __declspec(thread) unsigned char *tls_113f4;
Tuple *SchmdFindAGI(Tuple *, Tuple *, tagSYM **);
tagDAGEDGE *DagBackwardDep(tagDAGNODE *, tagDAGNODE *);
tagDAGEDGE *DagMakeDep(tagDAGNODE *, tagDAGNODE *, unsigned);
tagDAGEDGE *DagMakeOrUpdateDep(tagDAGNODE *, tagDAGNODE *, unsigned);

static __forceinline bool usesStackPointer(Tuple *operand)
{
    return operand->kind == KIND_REG && operand->reg->field_20 == 5;
}

static __forceinline Tuple *addressOperand(Tuple *instruction)
{
    Tuple *op = instruction->src;
    while (op && op->kind != 5)
        op = op->next;
    return op;
}

static __forceinline unsigned exponent(Tuple *op)
{
    return op->operandFlags & 15;
}

static __forceinline bool simpleAddress(Tuple *op)
{
    return op->opcode == 0x4fe || (op->opcode == 0x501 && !exponent(op));
}

static __forceinline bool validScale(int n)
{
    return n == 1 || n == 2 || n == 4 || n == 8;
}

// The target tests the sign after 32-bit arithmetic on displacements.
static __forceinline int magnitude(int n)
{
    return n < 0 ? (int)(0u - n) : n;
}

static __forceinline bool fitsDifference(int offset, int amount)
{
    __int64 diff = (__int64)offset - amount;
    return (unsigned __int64)(diff + 0x80000000i64) <= 0xffffffffui64;
}

static __forceinline int rejectRewrite(tagDAGEDGE *edge)
{
    edge->action = 0;
    return 0;
}

// @ 0x100e67b0 open 88% regalloc: the original keeps edge in esi and the consumer tuple in edi. This build swaps them and reserves 0x18 bytes of locals instead of 0x14.
int __fastcall SchmdDepIsBreakable(tagDAGEDGE *edge)
{
    int delta = 0;
    tagDAGNODE *consumer = edge->consumer;
    Tuple *producerOp = edge->producer->atom;
    Tuple *consumerOp = consumer->atom;
    if ((edge->producer->flags & 0x20) || (consumer->flags & 0x20))
        return 0;
    tagSYM *reg;
    unsigned flags = edge->flags;
    if (!(flags & 1)) {
        if (!(flags & 2))
            return 0;
        // Only the address calculation is eligible with the generic stall model.
        if ((tls_850->flags_398 & 0x40) && consumerOp->opcode != 0x114)
            return 0;

        Tuple *mem;
        switch (consumerOp->opcode) {
        case 3:
            mem = SchmdFindAGI(consumerOp, producerOp, &reg);
            if (!mem || usesStackPointer(consumerOp->dst) || consumerOp->src->next->kind != 7)
                return 0;
            edge->action = 16;
            delta = (int)(0u - consumerOp->src->next->field_28);
            break;
        case 0x75:
            mem = SchmdFindAGI(consumerOp, producerOp, &reg);
            if (!mem)
                return 0;
            edge->action = 22;
            delta = 1;
            break;
        case 0xf7:
            mem = SchmdFindAGI(consumerOp, producerOp, &reg);
            if (!mem || usesStackPointer(consumerOp->dst))
                return 0;
            edge->action = 21;
            delta = -1;
            break;
        case 0x114: {
            mem = SchmdFindAGI(consumerOp, producerOp, &reg);
            if (!mem)
                return 0;
            Tuple *addr = addressOperand(consumerOp);
            if (!addr || addr->field_2c)
                return 0;
            if (!(addr->opcode == 0x4fe && addr->src->reg == reg) &&
                !(addr->opcode == 0x501 && addr->dst->reg == reg && !exponent(addr)))
                return 0;
            if (mem->src && mem->src->reg == reg) {
                if (!fitsDifference(mem->field_38, addr->field_38))
                    return 0;
                edge->action = 19;
            } else {
                if (!mem->dst || mem->dst->reg != reg)
                    return 0;
                // The scaled product wraps to 32 bits before the wide subtraction.
                int amount = (int)((1u << exponent(mem)) * addr->field_38);
                if (!fitsDifference(mem->field_38, amount))
                    return 0;
                edge->action = 20;
            }
            delta = (int)(0u - addr->field_38);
            break;
        }
        case 0x29e:
            mem = SchmdFindAGI(consumerOp, producerOp, &reg);
            if (!mem || consumerOp->src->next->kind != 7)
                return 0;
            delta = consumerOp->src->next->field_28;
            edge->action = 17;
            break;
        default:
            return 0;
        }

        if ((unsigned char *)reg == tls_113f4 + 0x1f4 &&
            (int)((unsigned)mem->field_38 + delta) < 0)
            return rejectRewrite(edge);
        if (!tls_dd08 && (edge->action == 18 || (!mem->field_2c && !mem->field_38 && delta)))
            return rejectRewrite(edge);
        if (edge->flags & 4)
            return rejectRewrite(edge);
        edge->removeNode = 0;
        ++consumer->breakable;
        return 1;
    }

    Tuple *mem;
    switch (producerOp->opcode) {
    case 3:
        mem = SchmdFindAGI(producerOp, consumerOp, &reg);
        if (!mem)
            return 0;
        if (producerOp->src->next->kind == 7) {
            edge->action = 1;
            delta = producerOp->src->next->field_28;
        } else {
            if (producerOp->src->next->kind != KIND_REG || !simpleAddress(mem))
                return 0;
            edge->action = 2;
        }
        break;
    case 0x75:
        mem = SchmdFindAGI(producerOp, consumerOp, &reg);
        if (!mem || usesStackPointer(producerOp->dst))
            return 0;
        edge->action = 12;
        delta = -1;
        break;
    case 0xf7:
        mem = SchmdFindAGI(producerOp, consumerOp, &reg);
        if (!mem)
            return 0;
        edge->action = 11;
        delta = 1;
        break;
    case 0x114: {
        mem = SchmdFindAGI(producerOp, consumerOp, &reg);
        if (!mem || mem->field_2c)
            return 0;
        Tuple *addr = addressOperand(producerOp);
        if (!addr || !tls_dd08)
            return 0;
        if (addr->src && usesStackPointer(addr->src) && !addr->dst)
            return 0;
        if (simpleAddress(mem)) {
            if ((magnitude(mem->field_38) < 128 || magnitude(addr->field_38) < 128) &&
                magnitude((int)((unsigned)mem->field_38 + addr->field_38)) > 128)
                return 0;
            edge->action = 5;
        } else if (mem->src && mem->src->kind == KIND_REG && mem->src->reg == reg) {
            if (!simpleAddress(addr))
                return 0;
            edge->action = 7;
        } else {
            unsigned shift = addr->opcode == 0x4fe ? 0 :
                             addr->opcode == 0x501 ? exponent(addr) : 99;
            if (shift + exponent(mem) > 3)
                return 0;
            edge->action = 9;
        }
        delta = addr->field_38;
        break;
    }
    case 0x163: {
        mem = SchmdFindAGI(producerOp, consumerOp, &reg);
        if (!mem || producerOp->src->next->kind != 7)
            return 0;
        int factor = producerOp->src->next->field_28;
        if (!mem->dst && validScale(factor))
            edge->action = 4;
        else {
            if (mem->src)
                return 0;
            // An unsupported product leaves the old action intact here.
            if (validScale((int)((1u << exponent(mem)) * factor)))
                edge->action = 4;
        }
        break;
    }
    case 0x29e:
        mem = SchmdFindAGI(producerOp, consumerOp, &reg);
        if (!mem || usesStackPointer(producerOp->dst) || producerOp->src->next->kind != 7)
            return 0;
        edge->action = 3;
        delta = (int)(0u - producerOp->src->next->field_28);
        break;
    default:
        return 0;
    }

    // The register-add action is recognized above, then explicitly rejected.
    if (edge->action == 2)
        return rejectRewrite(edge);
    if (!mem->field_2c && !tls_dd08 && !mem->field_38 && delta)
        return rejectRewrite(edge);
    if (magnitude(mem->field_38) < 128 &&
        magnitude((int)((unsigned)mem->field_38 + delta)) >= 128)
        return rejectRewrite(edge);

    edge->removeNode = 0;
    if (flags & 6) {
        if (producerOp->opcode != 0x114)
            return rejectRewrite(edge);
        Tuple *addr = producerOp->src;
        if (addr->src && (addr->src->kind != KIND_REG || addr->src->reg == reg))
            return rejectRewrite(edge);
        if (addr->dst && addr->dst->reg == reg)
            return rejectRewrite(edge);

        // Preserve the other dependence on a new edge and use the paired action.
        tagDAGEDGE *other = DagMakeDep(edge->producer, consumer, edge->flags & ~1u);
        if (other->flags & 4)
            other->stall = 1;
        ++edge->consumer->breakable;
        edge->flags = 1;
        ++edge->action;
        return 1;
    }

    // Carry the producer's prerequisites over to the consumer.
    for (tagDAGEDGE *p = edge->producer->edges; p; p = p->next) {
        if ((p->flags & 1) && !DagBackwardDep(p->producer, consumer)) {
            tagDAGEDGE *added = DagMakeDep(p->producer, consumer, 1);
            added->stall = edge->stall;
            if (tls_850->flags_398 & 0x40)
                p->stall = 1;
        } else if (p->flags & 0x80000) {
            DagMakeOrUpdateDep(p->producer, consumer, 0x80000);
        }
    }
    ++edge->consumer->breakable;
    return 1;
}
