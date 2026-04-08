#include <check.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(strchr_end) {
  ck_assert_str_eq(s21_strchr("hewo", 'o'), strchr("hewo", 'o'));
}
END_TEST

START_TEST(strchr_start) {
  ck_assert_str_eq(s21_strchr("hewo", 'h'), strchr("hewo", 'h'));
}
END_TEST

START_TEST(strchr_mid) {
  ck_assert_str_eq(s21_strchr("hewo", 'w'), strchr("hewo", 'w'));
}
END_TEST
START_TEST(strchr_nfound) {
  ck_assert_ptr_eq(s21_strchr("hewo", 'x'), strchr("hewo", 'x'));
}
END_TEST

Suite *strchr_s(void) {
  Suite *s = suite_create("strchr_suite");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, strchr_end);
  tcase_add_test(tc, strchr_start);
  tcase_add_test(tc, strchr_mid);
  tcase_add_test(tc, strchr_nfound);
  suite_add_tcase(s, tc);
  return s;
}