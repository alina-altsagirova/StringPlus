#include "../s21_string.h"

int s21_strncmp(const char *str1, const char *str2, s21_size_t n) {
  unsigned int i = 0;
  int result = 0;
  while (i < n && result == 0) {
    if (str1[i] != str2[i]) {
      result = (unsigned char)str1[i] - (unsigned char)str2[i];
    } else {
      i++;
    }
  }
  return result;
}