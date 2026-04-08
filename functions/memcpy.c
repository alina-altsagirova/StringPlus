#include "../s21_string.h"

void *s21_memcpy(void *dest, const void *src, s21_size_t n) {
  unsigned char *p_dest = dest;
  const unsigned char *p_src = src;
  unsigned int i = 0;

  while (i < n) {
    p_dest[i] = p_src[i];
    i++;
  }
  return p_dest;
}