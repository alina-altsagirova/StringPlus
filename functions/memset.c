#include "../s21_string.h"

void *s21_memset(void *str, int c, s21_size_t n) {
  unsigned char *p_str = str;
  unsigned int i = 0;

  while (i < n) {
    p_str[i] = (char)c;
    i++;
  }
  return p_str;
}