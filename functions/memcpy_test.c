#include <check.h>

#include "../s21_string.h"
#include "../tests.h"
#include "string.h"

START_TEST(memcpy_ok) {
  const char* src = "Owner";
  char dest[30] = "      died.";
  char s21dest[30] = "      died.";
  char* new_dest_21 = s21_memcpy(s21dest, src, 5);
  char* new_dest = memcpy(dest, src, 5);
  ck_assert_str_eq(new_dest_21, new_dest);
}
END_TEST

Suite* memcpy_s(void) {
  Suite* s = suite_create("memcpy_suite");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, memcpy_ok);
  suite_add_tcase(s, tc);
  return s;
}