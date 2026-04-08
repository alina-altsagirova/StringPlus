#include <stdio.h>

#include "../s21_string.h"

int s21_memcmp(const void *str1, const void *str2, s21_size_t n) {
  const unsigned char *p_str1 = str1;
  const unsigned char *p_str2 = str2;
  unsigned int i = 0;
  int result = 0;

  while (i < n && result == 0) {
    if (p_str1[i] != p_str2[i]) {
      result = (p_str1[i] > p_str2[i]) ? 1 : -1;
    } else {
      i++;
    }
  }
  return result;
}