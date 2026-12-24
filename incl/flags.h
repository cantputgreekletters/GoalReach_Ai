#if !defined(__FLAGS_H__)
#define __FLAGS_H__

#include <raylib.h>

typedef enum {
    APP_FLAG_SIM_TERMINAL,
    APP_FLAG_LENGTH
} APP_FLAGS;

bool APP_FLAG_ARRAY[APP_FLAG_LENGTH];

#endif // __FLAGS_H__
