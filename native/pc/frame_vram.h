#pragma once
#include "gfd.h"
unsigned NNS_GfdAllocFrmTexVram(unsigned, unsigned);
unsigned NNS_GfdAllocFrmPlttVram(unsigned, int, int);
int NNS_GfdFreeFrmTexVram(void);
int NNS_GfdFreeFrmPlttVram(void);
