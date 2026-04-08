#include "../s21_string.h"

char *s21_strpbrk(const char *str1, const char *str2) {
  char *result = s21_null;
  while (*str1 != '\0' && result == s21_null) {
    const char *str2_reset = str2;
    while (*str2_reset != '\0') {
      if (*str1 == *str2_reset) {
        result = (char *)str1;
      }
      str2_reset++;
    }
    str1++;
  }
  return result;
}
