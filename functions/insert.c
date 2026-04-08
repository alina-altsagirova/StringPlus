#include <stdlib.h>

#include "../s21_string.h"

void* s21_insert(const char* src, const char* str, s21_size_t start_index) {
  char* result = s21_null;
  if (src != s21_null && str != s21_null) {
    s21_size_t len_src = s21_strlen(src);
    s21_size_t len_str = s21_strlen(str);
    result = (char*)malloc(len_src + len_str + 1);
    if (result != s21_null) {
      s21_size_t copy_len = (start_index < len_src) ? start_index : len_src;
      s21_memcpy(result, src, copy_len);
      s21_memcpy(result + copy_len, str, len_str);
      s21_memcpy(result + copy_len + len_str, src + copy_len,
                 len_src - copy_len);

      result[len_src + len_str] = '\0';
    }
  }
  return result;
}
