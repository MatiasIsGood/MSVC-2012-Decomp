// build: ltcg
// Keep the subset check visible so the linker can preserve count across it.
struct tagOBJMAPLIST {
    char pad[0xc];
    unsigned field_c[8], field_2c[8], field_4c[8], field_6c[8], field_8c[8], field_ac[8];
};

__declspec(noinline) int LtcgMappingIsSubset(tagOBJMAPLIST *map, int a, int b)
{
    unsigned startB = map->field_6c[b] - map->field_c[b] + map->field_2c[b];
    unsigned endA = map->field_4c[a] + map->field_6c[a];
    unsigned endB = map->field_8c[b] + startB;
    return map->field_6c[a] >= startB && endA <= endB;
}

// @ 0x101d16c0 exact
int LtcgFindMappingIndex(tagOBJMAPLIST *map, int count)
{
    for (int i = 0; i < 8; ++i) {
        if (i == count || map->field_ac[i] == -1)
            continue;
        if (LtcgMappingIsSubset(map, count, i))
            return i;
    }
    return count;
}
