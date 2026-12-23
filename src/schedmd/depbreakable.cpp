// build: ltcg
// Select a dependence rewrite for SchmdBreakDep. True dependences fold
// the producer into a memory use. Anti-dependences undo the later update.
#include <limits.h>
#include "accessors.h"
#include "tuple.h"
#include "sym.h"

struct tagDAGNODE;
struct tagDAGEDGE {
    int field_0;
    tagDAGEDGE *next;
    tagDAGNODE *producer;
    tagDAGNODE *consumer;
    union {
        unsigned flags;
        struct { unsigned char flow : 1, anti : 1, output : 1; };   // the same word, bit by bit
    };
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

// Read again at each use, as the original does.
CHECKED_READ(kind)
CHECKED_READ(next)
CHECKED_READ(field_38)
struct SchedGlobal { char pad[0x398]; unsigned char flags_398; };
struct SchedState {
    char pad_0[0x848];
    SchedGlobal *global;                    // 0x850 in the thread block
    char pad_84c[0xdd00 - 0x84c];
    int favourSpeed;                        // 0xdd08
    char pad_dd04[0x113ec - 0xdd04];
    unsigned char *registers;               // 0x113f4
};
struct ThreadState { int field_0[2]; SchedState sched; };
__declspec(thread) ThreadState tls_0;
// The thread block through its address: the original computes it again for each of these reads.
static __forceinline SchedState *State()
{
    SchedState *state = &tls_0.sched;
    __assume(state != 0);
    return state;
}
Tuple *SchmdFindAGI(Tuple *, Tuple *, tagSYM **);
tagDAGEDGE *DagMakeDep(tagDAGNODE *, tagDAGNODE *, unsigned);
tagDAGEDGE *DagMakeOrUpdateDep(tagDAGNODE *, tagDAGNODE *, unsigned);

// The edge of `node` that comes from `on`, if there is one. The whole-program build needs its body: it then knows
// that both arguments stay in their registers.
__declspec(noinline) tagDAGEDGE *DagBackwardDep(tagDAGNODE *on, tagDAGNODE *node)
{
    tagDAGEDGE *e;
    for (e = node->edges; e; e = e->next) {
        if (e->producer == on)
            break;
    }
    return e;
}

// The tests are macros: the profile of the original knows each use of them apart, which a shared inline function does not.
#define USES_STACK_POINTER(op) (Read_kind(op) == KIND_REG && (op)->reg->field_20 == 5)

// The first operand of kind k in the list that starts at first.
#define FIND_OPERAND(op, first, k) \
    for (op = (first); op && op->kind != (k); op = op->next)

static __forceinline unsigned exponent(Tuple *op)
{
    return op->operandFlags & 15;
}

#define IS_SIMPLE_ADDRESS(op) ((op)->opcode == 0x4fe || ((op)->opcode == 0x501 && !exponent(op)))
#define IS_VALID_SCALE(n) ((n) == 1 || (n) == 2 || (n) == 4 || (n) == 8)

// The original computes a sum again for each use of it, as a macro does.
#define MAGNITUDE(n) ((n) < 0 ? -(n) : (n))

static __forceinline int rejectRewrite(tagDAGEDGE *edge)
{
    edge->action = 0;
    return 0;
}

// @ 0x100e67b0 open 95% layout: with a guessed profile and nine forced registers every block has the original instructions and registers; the order of the blocks is still c2's own
int __fastcall SchmdDepIsBreakable(tagDAGEDGE *edge)
{
    int delta = 0;
    tagDAGNODE *consumer = edge->consumer;
    Tuple *producerOp = edge->producer->atom;
    Tuple *consumerOp = consumer->atom;
    if ((edge->producer->flags & 0x20) || (consumer->flags & 0x20))
        return 0;
    tagSYM *reg;
    if (!(edge->flags & 1)) {
        if (!(edge->flags & 2))
            return 0;
        // Only the address calculation is eligible with the generic stall model.
        if ((tls_0.sched.global->flags_398 & 0x40) && consumerOp->opcode != 0x114)
            return 0;

        Tuple *mem;
        switch (consumerOp->opcode) {
        case 3:
            mem = SchmdFindAGI(consumerOp, producerOp, &reg);
            if (!mem || USES_STACK_POINTER(consumerOp->dst) || Read_kind(Read_next(consumerOp->src)) != 7)
                return 0;
            edge->action = 16;
            delta = (int)(0u - Read_next(consumerOp->src)->field_28);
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
            if (!mem || USES_STACK_POINTER(consumerOp->dst))
                return 0;
            edge->action = 21;
            delta = -1;
            break;
        case 0x114: {
            mem = SchmdFindAGI(consumerOp, producerOp, &reg);
            if (!mem)
                return 0;
            Tuple *op;
            FIND_OPERAND(op, consumerOp->src, 5);
            Tuple *addr = op;
            if (!addr || addr->field_2c)
                return 0;
            if (!(addr->opcode == 0x4fe && addr->src->reg == reg) &&
                !(addr->opcode == 0x501 && addr->dst->reg == reg && !exponent(addr)))
                return 0;
            __int64 offset = mem->field_38;
            if (mem->src && mem->src->reg == reg) {
                offset -= addr->field_38;
                if (offset > INT_MAX || offset < INT_MIN)
                    return 0;
                edge->action = 19;
            } else {
                if (!mem->dst || mem->dst->reg != reg)
                    return 0;
                // The scaled product wraps to 32 bits before the wide subtraction.
                int amount = (int)((1u << exponent(mem)) * addr->field_38);
                offset -= amount;
                if (offset > INT_MAX || offset < INT_MIN)
                    return 0;
                edge->action = 20;
            }
            delta = (int)(0u - addr->field_38);
            break;
        }
        case 0x29e:
            mem = SchmdFindAGI(consumerOp, producerOp, &reg);
            if (!mem || Read_kind(Read_next(consumerOp->src)) != 7)
                return 0;
            delta = Read_next(consumerOp->src)->field_28;
            edge->action = 17;
            break;
        default:
            return 0;
        }

        if ((unsigned char *)reg == tls_0.sched.registers + 0x1f4 &&
            (int)((unsigned)mem->field_38 + delta) < 0)
            return rejectRewrite(edge);
        if (!tls_0.sched.favourSpeed && (edge->action == 18 || (!mem->field_2c && !mem->field_38 && delta)))
            return rejectRewrite(edge);
        if (edge->output)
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
        if (Read_kind(Read_next(producerOp->src)) == 7) {
            edge->action = 1;
            delta = Read_next(producerOp->src)->field_28;
        } else {
            if (Read_kind(Read_next(producerOp->src)) != KIND_REG)
                return 0;
            delta = 0;
            if (!IS_SIMPLE_ADDRESS(mem))
                return 0;
            edge->action = 2;
        }
        break;
    case 0x75:
        mem = SchmdFindAGI(producerOp, consumerOp, &reg);
        if (!mem || USES_STACK_POINTER(producerOp->dst))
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
        Tuple *op;
        FIND_OPERAND(op, producerOp->src, 5);
        Tuple *addr = op;
        if (!addr || !State()->favourSpeed)
            return 0;
        if (addr->src && USES_STACK_POINTER(addr->src) && !addr->dst)
            return 0;
        if (IS_SIMPLE_ADDRESS(mem)) {
            if ((MAGNITUDE(mem->field_38) < 128 || MAGNITUDE(addr->field_38) < 128) &&
                MAGNITUDE(mem->field_38 + Read_field_38(addr)) > 128)
                return 0;
            edge->action = 5;
        } else if (mem->src && Read_kind(mem->src) == KIND_REG && mem->src->reg == reg) {
            if (!IS_SIMPLE_ADDRESS(addr))
                return 0;
            edge->action = 7;
        } else {
            unsigned shift = addr->opcode == 0x4fe ? 0 :
                             addr->opcode == 0x501 ? exponent(addr) : 99;
            shift += exponent(mem);
            if (shift > 3)
                return 0;
            edge->action = 9;
        }
        delta = addr->field_38;
        break;
    }
    case 0x163: {
        mem = SchmdFindAGI(producerOp, consumerOp, &reg);
        if (!mem || Read_kind(Read_next(producerOp->src)) != 7)
            return 0;
        int factor = Read_next(producerOp->src)->field_28;
        if (!mem->dst && IS_VALID_SCALE(factor))
            edge->action = 4;
        else {
            if (mem->src)
                return 0;
            // An unsupported product leaves the old action intact here.
            int product = (int)((1u << exponent(mem)) * factor);
            if (IS_VALID_SCALE(product))
                edge->action = 4;
        }
        break;
    }
    case 0x29e:
        mem = SchmdFindAGI(producerOp, consumerOp, &reg);
        if (!mem || USES_STACK_POINTER(producerOp->dst) || Read_kind(Read_next(producerOp->src)) != 7)
            return 0;
        edge->action = 3;
        delta = (int)(0u - Read_next(producerOp->src)->field_28);
        break;
    default:
        return 0;
    }

    // The register-add action is recognized above, then explicitly rejected. So is a displacement that appears, or
    // that outgrows its signed byte.
    if (edge->action == 2 ||
        (!mem->field_2c && !State()->favourSpeed && !mem->field_38 && delta) ||
        (MAGNITUDE(Read_field_38(mem)) < 128 &&
         MAGNITUDE(Read_field_38(mem) + delta) >= 128))
        return rejectRewrite(edge);

    edge->removeNode = 0;
    if (edge->anti || edge->output) {
        if (producerOp->opcode != 0x114)
            return rejectRewrite(edge);
        Tuple *addr = producerOp->src;
        if (addr->src && (addr->src->kind != KIND_REG || addr->src->reg == reg))
            return rejectRewrite(edge);
        if (addr->dst && addr->dst->reg == reg)
            return rejectRewrite(edge);

        // Preserve the other dependence on a new edge and use the paired action.
        tagDAGEDGE *other = DagMakeDep(edge->producer, consumer, edge->flags & ~1u);
        if (other->output)
            other->stall = 1;
        ++edge->consumer->breakable;
        edge->flags = 1;
        ++edge->action;
        return 1;
    }

    // Carry the producer's prerequisites over to the consumer.
    for (tagDAGEDGE *p = edge->producer->edges; p; p = p->next) {
        if (p->flow && !DagBackwardDep(p->producer, consumer)) {
            tagDAGEDGE *added = DagMakeDep(p->producer, consumer, 1);
            added->stall = edge->stall;
            if (tls_0.sched.global->flags_398 & 0x40)
                p->stall = 1;
        } else if (p->flags & 0x80000) {
            DagMakeOrUpdateDep(p->producer, consumer, 0x80000);
        }
    }
    ++edge->consumer->breakable;
    return 1;
}
