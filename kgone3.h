#pragma once

#include "resource.h"

/*
#define IF_NBPX(a) pMemory = (LPDWORD) &(a); \
	                lMemory = *pMemory; \
					if((lMemory & 0xFF) != 0xCC) 
*/

#define IF_NBPX(a) if (true)
