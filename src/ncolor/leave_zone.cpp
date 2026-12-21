struct tagHOTZONE;
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0xb0];
    tagHOTZONE *zone;
};
struct tagHOTZONE {
    tagHOTZONE *parent;
    char field_4[8];
    tagBLOCK *last;
    tagBLOCK *first;
    int field_14;
    __int64 weight;
};
tagHOTZONE *NColEnterHotZone(tagHOTZONE *, tagBLOCK *, long);

// @ 0x101a0500 open 89% schedule: frame align on and layout 0,11,1,2,3,4/5,6,7,8,9,10 leave a duplicate parent test in the cold tail; tail recursion also rotates the loop
tagHOTZONE *NColLeaveHotZone(tagHOTZONE *zone, tagBLOCK *last, unsigned weight)
{
    tagHOTZONE *parent;
    while ((parent = zone->parent) != 0) {
        if (weight <= parent->weight)
            break;
        zone = NColEnterHotZone(zone, zone->first, (long)zone->weight);
        for (tagBLOCK *b = last; b; b = b->next) {
            if (b->zone == zone->parent)
                b->zone = zone;
            if (b == zone->first)
                break;
        }
        zone->parent->weight = weight;
    }
    zone->last = last;
    return parent;
}
