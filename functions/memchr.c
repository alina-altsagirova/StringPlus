#include "../s21_string.h"

void *s21_memchr(const void *str, int c, s21_size_t n) {
  const unsigned char *ptr = str;
  void *result = s21_null;

  for (unsigned int i = 0; i < n && result == s21_null; i++) {  // l
    if (ptr[i] == (unsigned char)c) {
      result = (void *)ptr + i;
    }
  }
  return result;
}