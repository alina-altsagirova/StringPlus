#ifndef IN_MEM_H
#define IN_MEM_H

#include <stdlib.h>

typedef struct {
  const char *buf;
  size_t pos;
  size_t len;
  size_t read_count;
} in_mem_t;

void in_mem_init(in_mem_t *in, const char *buf);
void in_mem_advance(in_mem_t *in, size_t count);
int in_mem_peek(const in_mem_t *in, size_t offset);
size_t in_mem_get_read_count(const in_mem_t *in);

#endif