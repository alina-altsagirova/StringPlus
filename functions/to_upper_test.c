#include <check.h>
#include <stdlib.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(to_upper_ok) {
  char *s21_str = s21_to_upper(
      "abcdefghijklmnopqorstuvwxyz ABCZ 23456789@#$^&*()_!@#()_+|}:;~`");
  char *true_str =
      "ABCDEFGHIJKLMNOPQORSTUVWXYZ ABCZ 23456789@#$^&*()_!@#()_+|}:;~`";
  ck_assert_str_eq(s21_str, true_str);
  free(s21_str);
}
END_TEST

START_TEST(to_upper_null) {
  char *s21_str = s21_to_upper("");
  char *true_str = "";
  ck_assert_str_eq(s21_str, true_str);
  free(s21_str);
}
END_TEST

START_TEST(to_upper_fail) {
  char *str = s21_null;
  char *s21_str = s21_to_upper(str);
  void *true_str = s21_null;
  ck_assert_ptr_eq(s21_str, true_str);
  free(s21_str);
}
END_TEST

Suite *to_upper_s(void) {
  Suite *s = suite_create("to_upper_suite");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, to_upper_ok);
  tcase_add_test(tc, to_upper_null);
  tcase_add_test(tc, to_upper_fail);
  suite_add_tcase(s, tc);
  return s;
}
