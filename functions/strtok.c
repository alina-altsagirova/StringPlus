#include "../s21_string.h"
char* s21_strtok(char* str, const char* delim) {
  static char* token = s21_null;
  char* result = s21_null;

  if (str != s21_null) token = str;
  if (token != s21_null) {
    while (*token != '\0' && s21_strchr(delim, *token) != s21_null) token++;
    if (*token != '\0') {
      char* start_token = token;
      while (*token != '\0' && s21_strchr(delim, *token) == s21_null) token++;
      if (*token != '\0') {
        *token = '\0';
        token++;
      } else {
        token = s21_null;
      }
      result = start_token;
    } else {
      token = s21_null;
    }
  }
  return result;
}
