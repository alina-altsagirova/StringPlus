#include "../s21_string.h"

char *s21_strstr(const char *haystack, const char *needle) {
  s21_size_t needle_len = s21_strlen(needle);
  char *result = s21_null;
  while (*haystack != '\0' && result == s21_null) {
    if (s21_memcmp(haystack, needle, needle_len) == 0) {
      result = (char *)haystack;
    }
    haystack++;
  }
  return result;
}