#include "phase_names.h"
/* The phase names live in the DR01 data. Only their references are
 * widened here. The two main phases share the same overlay label. */
extern char data_ov002_022cc8f4[], data_ov002_022cc900[], data_ov002_022cc904[];
extern char data_ov002_022cc8fc[], data_ov002_022cc8f8[], data_ov002_022cc8f0[];
extern char data_ov002_022cc914[], data_ov002_022cc91c[], data_ov002_022cc90c[];
extern char data_ov002_022cc924[], data_ov002_022cc908[];
PhaseNames data_ov002_022ca760 = {{
    data_ov002_022cc8f4, data_ov002_022cc900, data_ov002_022cc904,
    data_ov002_022cc8fc, data_ov002_022cc8f8, data_ov002_022cc8f0
}};
PhaseNames data_ov002_022ca778 = {{
    data_ov002_022cc914, data_ov002_022cc91c, data_ov002_022cc90c,
    data_ov002_022cc924, data_ov002_022cc90c, data_ov002_022cc908
}};
