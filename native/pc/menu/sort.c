#include "menu.h"
#include "card_list.h"
#include "resources.h"
#include "duel_card_tables.h"
#include <stdlib.h>
#include <string.h>
extern int Card_IsMonster(int), Card_IsFusion(int), Card_IsToken(int);
extern int Card_WasObtained(int), func_0202bb30(int);
extern const int gCardTableLength;
extern int func_ov002_021afbc4(void);
extern int Card_GetAttack(int), Card_GetDefence(int), Card_GetFrame(int);
extern unsigned Card_GetType(int), Card_GetAttribute(int), Card_GetLevel(int), Card_GetIcon(int);

static int collection(int mode) { return mode >= -77 && mode <= -75; }

void func_ov002_022ac0c0(PcMenu *m) {
    if (m->entries)
        Task_InvokeLocked(m->entries);
    if (m->ids)
        Task_InvokeLocked(m->ids);
    m->entries = m->ids = NULL;
    if (!collection(m->mode)) {
        int count = func_ov002_021afbc4();
        if ((unsigned)count > 256)
            abort();
        if (count)
            m->entries = Task_PostLocked(count * sizeof(int), 4, 0);
        for (int i = 0; i < count; i++)
            m->entries[i] = i;
        return;
    }
    m->ids = Task_PostLocked(gCardTableLength * sizeof(int), 4, 0);
    int n = 0;
    for (int i = 1; i < gCardTableLength; i++) {
        int id = Card_GetId(i);
        if (m->mode == -77 && !Card_IsMonster(id))
            continue;
        if (Card_IsToken(id) || (m->mode != -75 && Card_IsFusion(id)))
            continue;
        if (Card_WasObtained(id) || func_0202bb30(id))
            m->ids[n++] = id;
    }
    data_ov002_022cdc78.count = n;
}

/* The EUR merge chooses the left entry for equal keys. Preserve this
 * order across consecutive sorts and keep the work buffer pointer native. */
void func_ov002_022ac8f0(PcMenu *m, int lo, int hi) {
    if (lo >= hi)
        return;
    int mid = (lo + hi) / 2;
    func_ov002_022ac8f0(m, lo, mid);
    func_ov002_022ac8f0(m, mid + 1, hi);
    int left = 0, right = mid + 1, k = lo, n = right - lo;
    memcpy(m->scratch, m->entries + lo, n * sizeof(int));
    while (left < n && right <= hi) {
        unsigned a = (unsigned)m->scratch[left] >> 16, b = (unsigned)m->entries[right] >> 16;
        if (a <= b)
            m->entries[k++] = m->scratch[left++];
        else
            m->entries[k++] = m->entries[right++];
    }
    while (left < n)
        m->entries[k++] = m->scratch[left++];
}
static unsigned key(int mode, int id) {
    switch (mode) {
    case 1:
        return Card_GetSortOrder(id);
    case 2:
        return 65535 - Card_GetAttack(id) - Card_IsMonster(id);
    case 3:
        return 65535 - Card_GetDefence(id) - Card_IsMonster(id);
    case 4:
        return 65535 - Card_GetLevel(id);
    case 5:
        return Card_GetFrame(id);
    case 6:
        return Card_GetAttribute(id);
    case 7:
        return (Card_GetType(id) << 4) + Card_GetIcon(id);
    default:
        abort();
    }
}
void func_ov002_022ac9ec(PcMenu *m, int mode) {
    m->sort = mode;
    if (collection(m->mode)) {
        if (!mode)
            mode = 1;
        m->entries = m->ids;
    }
    if ((unsigned)m->count > (unsigned)gCardTableLength)
        abort();
    for (int i = 0; i < m->count; i++) {
        unsigned value = mode ? key(mode, func_ov002_022abf88(m, i)) : (unsigned)m->entries[i];
        m->entries[i] = (int)((value << 16) | ((unsigned)m->entries[i] & 65535));
    }
    m->scratch = Task_PostLocked((m->count / 2 + 1) * sizeof(int), 4, 0);
    func_ov002_022ac8f0(m, 0, m->count - 1);
    for (int i = 0; i < m->count; i++)
        m->entries[i] &= 65535;
    Task_InvokeLocked(m->scratch);
    m->scratch = NULL;
    if (collection(m->mode))
        m->entries = NULL;
    m->scroll = m->index = 0;
    func_ov002_022a10fc(m, 0);
    pc_menu_slider(m)->position = m->scroll;
    func_ov002_022ac67c(m);
}
