#include "catch_records.h"
extern __declspec(thread) int tls_12428;
// Preserve the decrement before the list head is read.
extern __declspec(thread) volatile int tls_db30;
extern __declspec(thread) _eh_try_info *volatile tls_db38;
void EhFreeLabel(tagSYMBOL *);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x1019f080 forced 0,1,2,6,11,7,8,9,10/3,4,5; speed off
void EhFreeOPEHTRY(Tuple *t)
{
    _eh_try_info *owner = exceptData(t)->tryInfo;
    _eh_info *info = owner->info;
    if (tls_12428)
        return;
    owner->field_28 = 0;
    --tls_db30;
    _eh_try_info *p = tls_db38;
    if (owner == p) {
        tls_db38 = p->next;
    } else {
        do {
            if (p->next == owner)
                break;
            p = p->next;
        } while (p);
        p->next = p->next->next;
    }
    if (!info->keepLabel) {
        if (owner->first)
            EhFreeLabel(owner->first->label);
        else
            EhFreeLabel(owner->finallyInfo->label);
    }
}

// @ 0x10192fa0 forced 0,1,2,5,7,6/3,4
_eh_info *new_copy_ehinfo(_eh_info *src)
{
    _eh_info *copy = new_ehinfo(src->field_10, 0, src->field_11);
    copy->original = src->original ? src->original : src;
    unsigned kind = src->kind;
    // Keep both unsigned bounds rather than subtracting six for a range test.
    if (kind < 6 || (_ReadWriteBarrier(), kind > 7)) {
        copy->field_20 = src->field_20;
        copy->handler = src->handler;
        ++copy->handler->refs;
        copy->field_2c = src->field_2c;
        copy->field_30 = src->field_30;
        copy->hasFlag = src->hasFlag;
        if (src->hasFlag) {
            copy->flag = src->flag;
            copy->flagSymbol = src->flagSymbol;
        }
    } else
        copy->owner = src->owner;
    return copy;
}
