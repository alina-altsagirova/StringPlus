#include <check.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(strncpy_ok) {
  char dest[30] = "      nerd";
  char s21dest[30] = "      nerd";
  const char *src = "hewo, ";
  ck_assert_str_eq(s21_strncpy(s21dest, src, 6), strncpy(dest, src, 6));
}
END_TEST

START_TEST(strncpy_empty) {
  char dest[30] = "      nerd";
  char s21dest[30] = "      nerd";
  const char *src = "";
  ck_assert_str_eq(s21_strncpy(s21dest, src, 1), strncpy(dest, src, 1));
}
END_TEST

Suite *strncpy_s(void) {
  Suite *s = suite_create("strncpy_suite");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, strncpy_ok);
  tcase_add_test(tc, strncpy_empty);
  suite_add_tcase(s, tc);
  return s;
}