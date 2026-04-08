#ifndef CONVERSIONS_H
#define CONVERSIONS_H

#include <stdarg.h>

#include "in_mem.h"
#include "scanf_parser.h"

int process_conversion(const token_t *token, in_mem_t *in, va_list *args,
                       int *assigned);

#endif
