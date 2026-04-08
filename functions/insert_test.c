#include <check.h>
#include <stdlib.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(insert_ok) {
  char* s21 = s21_insert("012345", "***", 3);
  ck_assert_str_eq(s21, "012***345");
  free(s21);
}
END_TEST

START_TEST(insert_null) {
  char* str = s21_null;
  ck_assert_ptr_eq(s21_insert(str, str, 3), s21_null);
}
END_TEST

START_TEST(insert_empty) {
  char* s21 = s21_insert("", "", 3);
  ck_assert_str_eq(s21, "");
  free(s21);
}
END_TEST

START_TEST(insert_at_beginning) {
  char* s21 = s21_insert("world", "hello ", 0);
  ck_assert_str_eq(s21, "hello world");
  free(s21);
}
END_TEST

START_TEST(insert_at_end) {
  char* s21 = s21_insert("hello", " world", 5);
  ck_assert_str_eq(s21, "hello world");
  free(s21);
}
END_TEST

START_TEST(insert_index_out_of_bounds) {
  char* s21 = s21_insert("hello", "!!!", 10);
  ck_assert_str_eq(s21, "hello!!!");
  free(s21);
}
END_TEST

START_TEST(insert_src_null) {
  char* s21 = s21_insert(s21_null, "test", 0);
  ck_assert_ptr_eq(s21, s21_null);
}
END_TEST

START_TEST(insert_str_null) {
  char* s21 = s21_insert("test", s21_null, 0);
  ck_assert_ptr_eq(s21, s21_null);
}
END_TEST

START_TEST(insert_empty_str_into_non_empty) {
  char* s21 = s21_insert("hello", "", 2);
  ck_assert_str_eq(s21, "hello");
  free(s21);
}
END_TEST

START_TEST(insert_memory_allocation) {
  char* src = "this is a test string";
  char* str = "inserted ";
  char* result = s21_insert(src, str, 8);
  ck_assert_str_eq(result, "this is inserted a test string");
  free(result);
}
END_TEST

Suite* insert_s(void) {
  Suite* s = suite_create("insert_suite");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, insert_ok);
  tcase_add_test(tc, insert_null);
  tcase_add_test(tc, insert_empty);

  tcase_add_test(tc, insert_at_beginning);
  tcase_add_test(tc, insert_at_end);
  tcase_add_test(tc, insert_index_out_of_bounds);
  tcase_add_test(tc, insert_src_null);
  tcase_add_test(tc, insert_str_null);
  tcase_add_test(tc, insert_empty_str_into_non_empty);
  tcase_add_test(tc, insert_memory_allocation);

  suite_add_tcase(s, tc);
  return s;
}