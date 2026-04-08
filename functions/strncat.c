#include "../s21_string.h"

char* s21_strncat(char* dest, const char* str, s21_size_t n) {
  unsigned int str_i = 0;
  unsigned int dest_i = 0;
  while (dest[dest_i] != '\0') dest_i++;

  while (str_i < n) {
    dest[dest_i++] = str[str_i++];
  }
  return dest;
}