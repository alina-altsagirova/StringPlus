#include <check.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(strtok_ok) {
  char s21str[] = "hewo hewo nyam nyam";
  char str[] = "hewo hewo nyam nyam";
  char* delim = " ";
  char* s21token = s21_strtok(s21str, delim);
  char* token = strtok(str, delim);
  while (s21token && token) {
    ck_assert_str_eq(s21token, token);
    s21token = s21_strtok(s21_null, delim);
    token = strtok(s21_null, delim);
  }
  ck_assert_ptr_eq(s21token, token);
}
END_TEST

START_TEST(strtok_nfound) {
  char s21str[] = "hewo hewo nyam nyam";
  char str[] = "hewo hewo nyam nyam";
  char* delim = "-";
  char* s21token = s21_strtok(s21str, delim);
  char* token = strtok(str, delim);
  while (s21token && token) {
    ck_assert_str_eq(s21token, token);
    s21token = s21_strtok(s21_null, delim);
    token = strtok(s21_null, delim);
  }
  ck_assert_ptr_eq(s21token, token);
}
END_TEST

START_TEST(strtok_multi) {
  char s21str[] = "hewo|hewo nyam.nyam";
  char str[] = "hewo|hewo nyam.nyam";
  char* delim = "| .";
  char* s21token = s21_strtok(s21str, delim);
  char* token = strtok(str, delim);
  while (s21token && token) {
    ck_assert_str_eq(s21token, token);
    s21token = s21_strtok(s21_null, delim);
    token = strtok(s21_null, delim);
  }
  ck_assert_ptr_eq(s21token, token);
}
END_TEST

START_TEST(strtok_notoken) {
  char s21str[] = "hhhhhh";
  char str[] = "hhhhhh";
  char* delim = "h";
  char* s21token = s21_strtok(s21str, delim);
  char* token = strtok(str, delim);
  while (s21token && token) {
    ck_assert_str_eq(s21token, token);
    s21token = s21_strtok(s21_null, delim);
    token = strtok(s21_null, delim);
  }
  ck_assert_ptr_eq(s21token, token);
}
END_TEST

START_TEST(strtok_nodelim) {
  char s21str[] = "hhhhhh";
  char str[] = "hhhhhh";
  char* delim = "p";
  char* s21token = s21_strtok(s21str, delim);
  char* token = strtok(str, delim);
  while (s21token && token) {
    ck_assert_str_eq(s21token, token);
    s21token = s21_strtok(s21_null, delim);
    token = strtok(s21_null, delim);
  }
  ck_assert_ptr_eq(s21token, token);
}
END_TEST

START_TEST(strtok_null) {
  char s21str[] = "hhhhhh";
  char str[] = "hhhhhh";
  char* delim = "";
  char* s21token = s21_strtok(s21str, delim);
  char* token = strtok(str, delim);
  while (s21token && token) {
    ck_assert_str_eq(s21token, token);
    s21token = s21_strtok(s21_null, delim);
    token = strtok(s21_null, delim);
  }
  ck_assert_ptr_eq(s21token, token);
}
END_TEST

Suite* strtok_s(void) {
  Suite* s = suite_create("strtok_suite");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, strtok_ok);
  tcase_add_test(tc, strtok_nfound);
  tcase_add_test(tc, strtok_null);
  tcase_add_test(tc, strtok_nodelim);
  tcase_add_test(tc, strtok_notoken);
  tcase_add_test(tc, strtok_multi);
  suite_add_tcase(s, tc);
  return s;
}