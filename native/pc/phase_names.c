#include "phase_names.h"
/* The phase names live in the DR01 data. Only their references are
 * widened here. The two main phases share the same overlay label. */
extern char gOv002_PhaseLabelDp[], gOv002_PhaseLabelSp[], gOv002_PhaseLabelM1[];
extern char gOv002_PhaseLabelBp[], gOv002_PhaseLabelM2[], gOv002_PhaseLabelEp[];
extern char gOv002_StatusPhaseNameDraw[], gOv002_StatusPhaseNameStand[], gOv002_StatusPhaseNameMain[];
extern char gOv002_StatusPhaseNameBattle[], gOv002_StatusPhaseNameEnd[];
PhaseNames gOv002_PhaseLabelNames = {{
    gOv002_PhaseLabelDp, gOv002_PhaseLabelSp, gOv002_PhaseLabelM1,
    gOv002_PhaseLabelBp, gOv002_PhaseLabelM2, gOv002_PhaseLabelEp
}};
PhaseNames gOv002_StatusPhaseNames = {{
    gOv002_StatusPhaseNameDraw, gOv002_StatusPhaseNameStand, gOv002_StatusPhaseNameMain,
    gOv002_StatusPhaseNameBattle, gOv002_StatusPhaseNameMain, gOv002_StatusPhaseNameEnd
}};
