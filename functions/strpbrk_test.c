#include <check.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(strpbrk_found1) {
  const char* str1 = "please, dont die.";
  const char* str2 = "d";
  ck_assert_str_eq(s21_strpbrk(str1, str2), strpbrk(str1, str2));
}
END_TEST

START_TEST(strpbrk_found2) {
  const char* str1 = "please, dont die.";
  const char* str2 = "do";
  ck_assert_str_eq(s21_strpbrk(str1, str2), strpbrk(str1, str2));
}
END_TEST

START_TEST(strpbrk_found3) {
  const char* str1 = "please, dont die.";
  const char* str2 = "od";
  ck_assert_str_eq(s21_strpbrk(str1, str2), strpbrk(str1, str2));
}
END_TEST

START_TEST(strpbrk_nfound) {
  const char* str1 = "please, dont die.";
  const char* str2 = "";
  ck_assert_ptr_eq(s21_strpbrk(str1, str2), strpbrk(str1, str2));
}
END_TEST

Suite* strpbrk_s(void) {
  Suite* s = suite_create("strpbrk_suite");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, strpbrk_found1);
  tcase_add_test(tc, strpbrk_found2);
  tcase_add_test(tc, strpbrk_found3);
  tcase_add_test(tc, strpbrk_nfound);
  suite_add_tcase(s, tc);
  return s;
}