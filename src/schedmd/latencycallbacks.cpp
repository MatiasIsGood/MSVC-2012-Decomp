// Both scheduling tables mark the opcodes that use a latency callback with
// bit 0x10000 of the first dword. SchmdDagLatency adds one to this result.
#include "tuple.h"
#include "sym.h"

struct LatencyGlobal {
    char pad[0x398];
    unsigned char flags_398;
};
struct LatencyTls8 {
    char pad[0x848];
    LatencyGlobal *global;
};
extern __declspec(thread) LatencyTls8 tls_8;

enum { KIND_INDIR = 4, KIND_INT_CONST = 7 };

extern const unsigned long RegAttrib[];
int SchmdHasMemoryAccesses(Tuple *atom, int scanDst, int scanSrc);

static __forceinline unsigned baseType(Tuple *op)
{
    return op->type.bits >> 12 & 0x1f;
}

static __forceinline bool specialCount(Tuple *op)
{
    return op->kind == KIND_INT_CONST || op->kind == KIND_INDIR
        || (op->kind == 3 && op->opcode != 0x4fc)
        || (op->kind == 5 && (op->opcode == 0x502 || op->opcode == 0x503));
}

// @ 0x100e4a70 open 97% layout: byte-exact with the block order and one register forced; the order (167 blocks) is longer than the 255 characters c2scope reads
int SchmdLatencyCallbacks(Tuple *atom)
{
    LatencyTls8 *state = &tls_8;
    // Keep the thread-block base separate from its global pointer, as in fuid.cpp.
    __assume(state != 0);
    if (state->global->flags_398 & 0x40) {
        // OpSchedInfoAtom
        switch ((unsigned)atom->opcode) {
        case 0x12:
            if (!SchmdHasMemoryAccesses(atom, 0, 1))
                return 0;
            if (atom->src->next->kind == KIND_REG) {
                if (((unsigned short)atom->src->type.bits & 0xfff) == 2)
                    return 9;
                return 8;
            }
            if (((unsigned short)atom->src->type.bits & 0xfff) == 2)
                return 1;
            return 0;

        case 0x13:
        case 0x14:
        case 0x15:
            if (!SchmdHasMemoryAccesses(atom, 0, 1))
                return 0;
            if (atom->src->next->kind == KIND_REG) {
                if (((unsigned short)atom->type.bits & 0xfff) == 2)
                    return 11;
                return 10;
            }
            if (((unsigned short)atom->type.bits & 0xfff) == 2)
                return 2;
            return 1;

        case 0x18:
        case 0x103:
            return atom->src->kind != KIND_INDIR && atom->src->kind != KIND_REG;

        case 0x66:
            if (SchmdHasMemoryAccesses(atom, 0, 1))
                return 4;
            if (((unsigned short)atom->src->type.bits & 0xfff) == 4)
                return 6;
            return 5;

        case 0x67:
            if (SchmdHasMemoryAccesses(atom, 0, 1))
                return 6;
            if (((unsigned short)atom->src->type.bits & 0xfff) != 4)
                return 6;
            return 5;

        case 0x69:
        case 0x6f: {
            int extra;
            if (((unsigned short)atom->dst->type.bits & 0xfff) == 4)
                extra = 7;
            else
                extra = 8;
            return SchmdHasMemoryAccesses(atom, 0, 1) + extra;
        }

        case 0x76:
        case 0xf3:
            switch (((unsigned short)atom->src->type.bits & 0xfff)) {
            case 1: return 32;
            case 2: return 41;
            case 4: return 56;
            default: return 196;
            }

        case 0xf5:
        case 0xf6: {
            unsigned size = ((unsigned short)atom->type.bits & 0xfff);
            if (size == 2)
                return SchmdHasMemoryAccesses(atom, 0, 1) + 5;
            int latency = 4;
            if (size != 4) {
                if (specialCount(atom->src->next))
                    latency = 13;
                else
                    latency = 10;
            }
            return latency;
        }

        case 0x13e:
            if (((1u << baseType(atom->dst)) & 0x1e) && atom->dst->kind == KIND_REG)
                return 2;
            return 0;

        case 0x143:
        case 0x15e:
            if (SchmdHasMemoryAccesses(atom, 0, 1))
                return 2;
            return SchmdHasMemoryAccesses(atom, 1, 0) ? 1 : 0;

        case 0x15b:
        case 0x160:
            if (((unsigned short)atom->type.bits & 0xfff) != 2)
                return 0;
            return SchmdHasMemoryAccesses(atom, 0, 1) + 1;

        case 0x15f:
            if (SchmdHasMemoryAccesses(atom, 1, 0))
                return 1;
            return SchmdHasMemoryAccesses(atom, 0, 1) ? 2 : 0;

        case 0x163:
            if (((unsigned short)atom->src->type.bits & 0xfff) == 8)
                return 11;
            return SchmdHasMemoryAccesses(atom, 0, 1) + 5;

        case 0x1e2:
        case 0x1e4:
        case 0x1e5:
        case 0x1e6:
        case 0x1e7:
        case 0x1e8:
        case 0x1ea:
        case 0x1eb:
            if (specialCount(atom->src->next))
                return 0;
            return SchmdHasMemoryAccesses(atom, 0, 1) + 1;

        case 0x200: {
            // Like SchmdPortCallbacks, reload the second source to read the full constant.
            unsigned char kind = atom->src->next->kind;
            return (kind == KIND_INT_CONST
                && (kind == KIND_INT_CONST ? *(__int64 *)&(*(Tuple *volatile *)&atom->src->next)->field_28 : 0) == 1)
                ? 0 : 13;
        }

        case 0x203: {
            unsigned char kind = atom->src->next->kind;
            if (kind == KIND_INT_CONST
                && (kind == KIND_INT_CONST ? *(__int64 *)&(*(Tuple *volatile *)&atom->src->next)->field_28 : 0) == 1)
                return SchmdHasMemoryAccesses(atom, 1, 0) ? 6 : 4;
            return 11;
        }

        case 0x289:
            if (((unsigned short)atom->type.bits & 0xfff) != 4)
                return 10;
            return SchmdHasMemoryAccesses(atom, 1, 0) ? 3 : 1;

        case 0x28b:
            if (((unsigned short)atom->type.bits & 0xfff) != 4)
                return 8;
            return SchmdHasMemoryAccesses(atom, 1, 0) ? 3 : 1;

        default:
            __assume(0);
        }
    }

    // OpSchedInfoK8. Two of the cases 0x32d..0x334 are inferred: that table marks only 0x32d, 0x32e and 0x332, but the
    // original's search tree has two more values there with the same result (it splits at the middle value).
    unsigned opcode = atom->opcode;
    switch (opcode) {
    case 0x10:
        if (!SchmdHasMemoryAccesses(atom, 0, 1))
            return 11;
        if (((unsigned short)atom->type.bits & 0xfff) == 2)
            return 14;
        return 13;

    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15: {
        if (!SchmdHasMemoryAccesses(atom, 1, 0))
            return opcode == 0x12 ? 1 : 2;
        int extra;
        if (opcode == 0x12)
            extra = 0;
        else
            extra = 1;
        int fromRegister;
        if (atom->src->kind == KIND_INT_CONST)
            fromRegister = 0;
        else
            fromRegister = 1;
        return extra + 4 * (fromRegister + 1);
    }

    case 0x76:
        return 8 * ((unsigned short)atom->type.bits & 0xfff) + 8;

    case 0x7e:
    case 0x7f:
    case 0x129:
    case 0x12a:
    case 0x12b:
    case 0x13b:
        if (SchmdHasMemoryAccesses(atom, 0, 1))
            return 4;
        return SchmdHasMemoryAccesses(atom, 1, 0) ? 3 : 1;

    case 0xf3: {
        int mem = SchmdHasMemoryAccesses(atom, 0, 1);
        return mem + 8 * ((unsigned short)atom->type.bits & 0xfff) + 10;
    }

    case 0xf4:
    case 0xf5:
    case 0xf6:
    case 0x163:
    case 0x4f6:
    case 0x4f7:
    case 0x4f8: {
        int mem = SchmdHasMemoryAccesses(atom, 0, 1);
        switch ((unsigned short)atom->type.bits & 0xfff) {
        case 1:
        case 4: return (mem + 1) * 3;
        case 2: return 3 * mem + 4;
        default: return 3 * mem + 5;
        }
    }

    case 0x114:
        if (((unsigned short)atom->dst->type.bits & 0xfff) == 2)
            return 4;
        return 3;

    case 0x13c:
    case 0x142:
    case 0x326:
    case 0x32a:
        return SchmdHasMemoryAccesses(atom, 1, 0) + 2;

    case 0x13d:
    case 0x141:
    case 0x327: {
        int read = SchmdHasMemoryAccesses(atom, 0, 1);
        int write = SchmdHasMemoryAccesses(atom, 1, 0);
        return 2 * read + write + 2;
    }

    case 0x13e:
        if (SchmdHasMemoryAccesses(atom, 1, 0))
            return 2;
        if (atom->src->kind == KIND_REG) {
            unsigned type = baseType(atom->src);
            if (type == 1 || type == 2)
                return 9;
        }
        return 4;

    case 0x143:
    case 0x15e:
    case 0x15f:
    case 0x32b:
    case 0x344:
    case 0x345: {
        int write = SchmdHasMemoryAccesses(atom, 1, 0);
        int read = SchmdHasMemoryAccesses(atom, 0, 1);
        return 2 * write + 5 * read + 2;
    }

    case 0x145:
    case 0x148:
    case 0x32d:
    case 0x32e:
    case 0x330:
    case 0x332:
    case 0x334:
        return 2 * SchmdHasMemoryAccesses(atom, 0, 1) + 2;

    case 0x154:
    case 0x155:
    case 0x159:
    case 0x15a:
    case 0x33e:
    case 0x33f:
    case 0x342:
    case 0x343:
        return SchmdHasMemoryAccesses(atom, 0, 1) + 2;

    case 0x158:
        if (atom->dst->kind == KIND_REG && (RegAttrib[atom->dst->reg->field_20] & 2))
            return atom->src->kind != KIND_REG ? 10 : 8;
        return 4;

    case 0x200:
    case 0x203: {
        int mem = SchmdHasMemoryAccesses(atom, 1, 0);
        if (atom->src->kind != KIND_INT_CONST)
            return mem + 6;
        if ((unsigned char)atom->src->field_28 == 1)
            return 3 * mem + 1;
        return mem + 7;
    }

    default:
        __assume(0);
    }
}
