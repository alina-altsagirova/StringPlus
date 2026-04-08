#include <check.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(strncat_ok) {
  char dest[20] = "hewo,";
  char s21dest[20] = "hewo,";
  const char *src = " nerd";
  ck_assert_str_eq(s21_strncat(s21dest, src, 5), strncat(dest, src, 5));
}
END_TEST

START_TEST(strncat_empty) {
  char dest[20] = "hewo,";
  char s21dest[20] = "hewo,";
  const char *src = "";
  ck_assert_str_eq(s21_strncat(s21dest, src, 0), strncat(dest, src, 0));
}
END_TEST

Suite *strncat_s(void) {
  Suite *s = suite_create("strncat_suite");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, strncat_ok);
  tcase_add_test(tc, strncat_empty);
  suite_add_tcase(s, tc);
  return s;
}