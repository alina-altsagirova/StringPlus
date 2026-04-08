#include <stdlib.h>

#include "../s21_string.h"

void* s21_trim(const char* src, const char* trim_chars) {
  char* result = s21_null;
  if (src != s21_null && trim_chars != s21_null) {
    s21_size_t len_src = s21_strlen(src);
    s21_size_t start_pos = 0;

    while (start_pos < len_src &&
           s21_strcspn(&src[start_pos], trim_chars) == 0) {
      start_pos++;
    }

    s21_size_t end_pos = len_src;

    while (end_pos > start_pos &&
           s21_strcspn(&src[end_pos - 1], trim_chars) == 0) {
      end_pos--;
    }

    s21_size_t result_len = end_pos - start_pos;
    result = (char*)malloc(result_len + 1);
    if (result != s21_null) {
      s21_memcpy(result, src + start_pos, result_len);
      result[result_len] = '\0';
    }
  }
  return result;
}