#include <check.h>
#include <stdlib.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(trim_ok) {
  char* s21 = s21_trim("**lol**", "**");
  ck_assert_str_eq(s21, "lol");
  free(s21);
}
END_TEST

START_TEST(trim_null) {
  char* str = s21_null;
  ck_assert_ptr_eq(s21_trim(str, str), s21_null);
}
END_TEST

START_TEST(trim_empty) {
  char* s21 = s21_trim("", "");
  ck_assert_str_eq(s21, "");
  free(s21);
}
END_TEST

Suite* trim_s(void) {
  Suite* s = suite_create("trim_suite");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, trim_ok);
  tcase_add_test(tc, trim_null);
  tcase_add_test(tc, trim_empty);
  suite_add_tcase(s, tc);
  return s;
}