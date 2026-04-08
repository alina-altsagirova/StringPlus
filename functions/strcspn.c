#include "../s21_string.h"

s21_size_t s21_strcspn(const char *str1, const char *str2) {
  s21_size_t size = 0;
  int str1_i = 0;

  while (str1[str1_i] && !s21_strchr(str2, str1[str1_i])) {
    str1_i++;
    size++;
  }
  return size;
}