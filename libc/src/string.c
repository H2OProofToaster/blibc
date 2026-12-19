//
// Created by nick on 12/14/26.
//

#include "string.h"
#include "stddef.h"

size_t strlen(const char *s) {

    size_t count = 0;
    while (*s++ != '\0') { count++; }
    return count;
}