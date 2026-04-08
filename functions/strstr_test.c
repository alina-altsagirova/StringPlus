#include <check.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(strstr_found) {
  ck_assert_str_eq(s21_strstr("hewo nerd", "nerd"),
                   strstr("hewo nerd", "nerd"));
}
END_TEST

START_TEST(strstr_nfound) {
  ck_assert_ptr_eq(s21_strstr("hewo nerd", "god"), strstr("hewo nerd", "god"));
}
END_TEST

START_TEST(strstr_empty) {
  ck_assert_str_eq(s21_strstr("hewo nerd", ""), strstr("hewo nerd", ""));
}
END_TEST

START_TEST(strstr_multi) {
  ck_assert_str_eq(s21_strstr("hewo nerd hewo stupid", "hewo"),
                   strstr("hewo nerd hewo stupid", "hewo"));
}
END_TEST

START_TEST(strstr_equal) {
  ck_assert_str_eq(s21_strstr("hewo", "hewo"), strstr("hewo", "hewo"));
}
END_TEST

Suite *strstr_s(void) {
  Suite *s = suite_create("strrchr_suite");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, strstr_found);
  tcase_add_test(tc, strstr_nfound);
  tcase_add_test(tc, strstr_empty);
  tcase_add_test(tc, strstr_multi);
  tcase_add_test(tc, strstr_equal);
  suite_add_tcase(s, tc);
  return s;
}