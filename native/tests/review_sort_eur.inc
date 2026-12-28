static inline u32 reference_before(RouteNode *nodes, int a, int b) {
    return nodes[a].state.total > nodes[b].state.total;
}
static inline void reference_few(RouteNode *nodes, int *list, int count) {
    int gap, i, j;

    for (gap = 4; gap > 0; gap /= 3) {
        for (i = gap; i < count; i++) {
            for (j = i - gap; j >= 0; j -= gap) {
                int node;
                if (reference_before(nodes, list[j], list[j + gap])) {
                    break;
                }
                node = list[j];
                list[j] = list[j + gap];
                list[j + gap] = node;
            }
        }
    }
}
/* Quicksort down to parts of 10, then Shell's sort */
static inline void reference_sort(RouteNode *nodes, int *first, int *end, SortOrder order) {
    (void)order;
    SortRange ranges[16];
    int top = 0;

    ranges[top].first = first;
    ranges[top].last = end - 1;
    top++;
    do {
        int *left, *right;
        int *low, *high;
        int count;
        top--;
        low = ranges[top].first;
        high = ranges[top].last;
        if (low >= high) {
            continue;
        }
        count = ((uintptr_t)high - (uintptr_t)low) / sizeof(int);
        if (count < 10) {
            reference_few(nodes, low, count + 1);
        } else {
            int *pivot = low + (count >> 1);
            left = low - 1;
            right = high + 1;
            for (;;) {
                int node;
                while (reference_before(nodes, *++left, *pivot)) {
                }
                while (reference_before(nodes, *pivot, *--right)) {
                }
                if (left >= right) {
                    break;
                }
                node = *left;
                *left = *right;
                *right = node;
            }
            ranges[top].first = low;
            ranges[top].last = left - 1;
            ranges[top + 1].first = right + 1;
            ranges[top + 1].last = high;
            top += 2;
        }
    } while (top != 0);
}
