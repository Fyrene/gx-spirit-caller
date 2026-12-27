#ifndef PC_SORTED_ARRAY_H
#define PC_SORTED_ARRAY_H
int Array_FindSorted(const void *key, const void *list, int count, int size,
                     int (*compare)(const void *, const void *));
#endif
