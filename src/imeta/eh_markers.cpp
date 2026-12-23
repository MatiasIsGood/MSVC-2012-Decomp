// IMetaBuildEHMarkers (imeta.obj): turns the exception clauses of a method into a list of places in its code.
extern "C" __declspec(dllimport) void __cdecl qsort(void *, unsigned, unsigned, int (__cdecl *)(const void *, const void *));
char *getmem(unsigned pool, unsigned size);
int __cdecl MSILEHClauseSort(const void *, const void *);
int __cdecl MSILEHMarkerSort(const void *, const void *);

struct EHClause {
    unsigned flags;                             // 1: filter, 2: finally, 4: fault
    unsigned tryOffset, tryLength;
    unsigned handlerOffset, handlerLength;
    unsigned token;                             // the class, or the offset of the filter
};
struct EHMarker {
    unsigned offset;                            // 0x00
    unsigned tryLength;                         // 0x04
    unsigned kind;                              // 0x08
    unsigned token;                             // 0x0c
};
enum { EH_TRY, EH_FILTER, EH_CATCH = 3, EH_FAULT, EH_HANDLER, EH_FINALLY, EH_END, EH_TRY_END };

// The flag byte with its bits inverted; the assertion after the read keeps the value a byte.
static __forceinline char Inverted(EHClause *clause)
{
    char flags = ~(char)clause->flags;
    __assume(clause != 0);
    return flags;
}

// @ 0x101ee530 forced reg t989 edx; reg _i$1 ebx; prio _count$1 last; swap 136
void IMetaBuildEHMarkers(unsigned short clauseCount, void *clauseList, unsigned *markerCount, void **out, int)
{
    int count = clauseCount;
    EHClause *clauses = (EHClause *)clauseList;
    EHMarker *marker = (EHMarker *)getmem(8, count * (6 * sizeof(EHMarker)));
    *markerCount = 0;
    *out = marker;
    qsort(clauses, count, sizeof(EHClause), MSILEHClauseSort);
    for (int i = 0; i < count; i++) {
        EHClause *clause = &clauses[i];
        unsigned kind = clause->flags & 7;
        if (kind & 1) {
            marker[0].offset = clause->tryOffset;
            marker[0].tryLength = clause->tryLength;
            marker[0].kind = EH_TRY;
            marker[1].offset = clause->token;
            marker[1].kind = EH_FILTER;
            marker[2].offset = clause->token;
            marker[2].kind = EH_HANDLER;
            marker[3].offset = clause->handlerOffset;
            marker[3].kind = EH_HANDLER;
            marker[4].offset = clause->handlerOffset + clause->handlerLength;
            marker[4].kind = EH_END;
            marker += 5;
            *markerCount += 5;
        } else if (kind & 6) {
            marker[0].offset = clause->tryOffset;
            marker[0].tryLength = clause->tryLength;
            marker[0].kind = EH_TRY;
            marker[1].offset = clause->handlerOffset;
            marker[1].kind = Inverted(clause) & 2 | EH_FAULT;                  // without bit 2: EH_FINALLY
            marker[2].offset = clause->handlerOffset + clause->handlerLength;
            marker[2].kind = EH_END;
            marker += 3;
            *markerCount += 3;
        } else {
            // Clauses of the same __try stand next to each other: one start for all of them, one end.
            if (i == 0 || clause[-1].tryOffset != clause->tryOffset || clause[-1].tryLength != clause->tryLength) {
                marker->offset = clause->tryOffset;
                marker->tryLength = clause->tryLength;
                marker->kind = EH_TRY;
                marker++;
                unsigned end = clause->tryOffset + clause->tryLength;
                ++*markerCount;
                if (end != clause->handlerOffset) {
                    marker->offset = end;
                    marker->kind = EH_TRY_END;
                    marker++;
                    ++*markerCount;
                }
            }
            unsigned start = clause->handlerOffset;
            *markerCount += 2;
            unsigned n = *markerCount;
            marker[0].offset = start;
            marker[0].kind = EH_CATCH;
            marker[0].token = clause->token;
            marker[1].offset = clause->handlerOffset;
            marker[1].kind = EH_HANDLER;
            marker += 2;
            if (i == count - 1 || clause[1].tryOffset != clause->tryOffset || clause[1].tryLength != clause->tryLength) {
                marker->offset = clause->handlerOffset + clause->handlerLength;
                marker->kind = EH_END;
                marker++;
                *markerCount = n + 1;
            }
        }
    }
    qsort(*out, *markerCount, sizeof(EHMarker), MSILEHMarkerSort);
}
