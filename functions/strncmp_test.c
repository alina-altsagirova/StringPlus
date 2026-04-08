#include <check.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(strncmp_equal) {
  const char* str1 = "hewo";
  const char* str2 = "hewo";
  ck_assert_int_eq(s21_strncmp(str1, str2, 4), strncmp(str1, str2, 4));
}
END_TEST

START_TEST(strncmp_greater) {
  const char* str1 = "hewo";
  const char* str2 = "helo";
  ck_assert_int_eq(s21_strncmp(str1, str2, 4) > 0, strncmp(str1, str2, 4) > 0);
}
END_TEST

START_TEST(strncmp_less) {
  const char* str2 = "hewo";
  const char* str1 = "helo";
  ck_assert_int_eq(s21_strncmp(str1, str2, 4) < 0, strncmp(str1, str2, 4) < 0);
}
END_TEST

Suite* strncmp_s(void) {
  Suite* s = suite_create("strncmp_suite");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, strncmp_equal);
  tcase_add_test(tc, strncmp_less);
  tcase_add_test(tc, strncmp_greater);
  suite_add_tcase(s, tc);
  return s;
}