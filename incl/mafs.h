#if !defined(__MAFS_H__)
#define __MAFS_H__

#include <raylib.h>

float ranf()
{
    return
    (float)GetRandomValue(0, __INT_MAX__) / (float)__INT_MAX__;
}

#endif // __MAFS_H__
