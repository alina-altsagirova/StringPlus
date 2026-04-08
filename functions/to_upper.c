
#include <stdlib.h>

#include "../s21_string.h"

void* s21_to_upper(const char* str) {
  char* result = s21_null;
  if (str != s21_null && (result = malloc(s21_strlen(str) + 1))) {
    int c = 0;
    int i = 0;
    unsigned int str_i = 0;
    while (str_i < s21_strlen(str)) {
      c = (int)str[str_i];
      if (c >= 97 && c <= 122) {
        result[i] = c - 32;
      } else {
        result[i] = c;
      }
      str_i++;
      i++;
    }
    result[i] = '\0';
  } else {
    result = s21_null;
  }
  return result;
}