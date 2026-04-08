
#include <stdlib.h>

#include "../s21_string.h"

void* s21_to_lower(const char* str) {
  char* result = s21_null;
  if (str != 0 && (result = malloc(s21_strlen(str) + 1))) {
    int c = 0;
    int i = 0;
    while (*str) {
      c = (int)*str;
      if (c >= 65 && c <= 90) {
        result[i] = (char)(c + 32);
      } else {
        result[i] = (char)c;
      }
      i++;
      str++;
    }
    result[i] = '\0';
  } else {
    result = s21_null;
  }
  return result;
}