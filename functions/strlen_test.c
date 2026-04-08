#include <check.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(strlen_ok) { ck_assert_uint_eq(s21_strlen("hewo"), strlen("hewo")); }
END_TEST

START_TEST(strlen_empty) { ck_assert_uint_eq(s21_strlen(""), strlen("")); }
END_TEST

Suite *strlen_s(void) {
  Suite *s = suite_create("strlen_suite");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, strlen_ok);
  tcase_add_test(tc, strlen_empty);
  suite_add_tcase(s, tc);
  return s;
}