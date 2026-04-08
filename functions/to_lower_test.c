#include <check.h>
#include <stdlib.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(to_lower_ok) {
  char *s21_str = s21_to_lower(
      "ABCDEFGHIJKLMNOPQORSTUVWXYZ abcz 23456789@#$%^&*()_!@#()_+|}:;~`");
  char *true_str =
      "abcdefghijklmnopqorstuvwxyz abcz 23456789@#$%^&*()_!@#()_+|}:;~`";
  ck_assert_str_eq(s21_str, true_str);
  free(s21_str);
}
END_TEST

START_TEST(to_lower_null) {
  char *s21_str = s21_to_lower("");
  char *true_str = "";
  ck_assert_str_eq(s21_str, true_str);
  free(s21_str);
}
END_TEST

START_TEST(to_lower_fail) {
  char *str = s21_null;
  char *s21_str = s21_to_lower(str);
  void *true_str = s21_null;
  ck_assert_ptr_eq(s21_str, true_str);
  free(s21_str);
}
END_TEST

Suite *to_lower_s(void) {
  Suite *s = suite_create("to_lower_suite");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, to_lower_ok);
  tcase_add_test(tc, to_lower_null);
  tcase_add_test(tc, to_lower_fail);
  suite_add_tcase(s, tc);
  return s;
}