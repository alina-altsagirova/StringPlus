#include "../s21_string.h"

char *s21_strrchr(const char *str, int c) {
  char *buffer = s21_null;
  while (*str) {
    if (*str == c) {
      buffer = (char *)str;
    }
    str++;
  }
  if (c == '\0') buffer = (char *)str;
  return buffer;
}