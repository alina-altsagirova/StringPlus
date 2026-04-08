#include <stdio.h>

#include "../s21_string.h"

char *s21_strchr(const char *str, int c) {
  char *result = s21_null;
  while (*str != '\0' && result == s21_null) {
    if (*str == c) {
      result = (char *)str;
    }
    str++;
  }
  return result;
}