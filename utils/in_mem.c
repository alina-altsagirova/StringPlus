#include "in_mem.h"

#include "../s21_string.h"

void in_mem_init(in_mem_t *in, const char *buf) {
  if (!in) return;
  in->buf = buf == s21_null ? "" : buf;
  in->len = buf == s21_null ? 0 : s21_strlen(buf);
  in->read_count = 0;
  in->pos = 0;
}

void in_mem_advance(in_mem_t *in, size_t count) {
  if (!in) return;
  size_t remain = (in->len > in->pos) ? (in->len - in->pos) : 0;
  size_t advance = (count <= remain) ? count : remain;
  in->pos += advance;
  in->read_count += advance;
}

int in_mem_peek(const in_mem_t *in, size_t offset) {
  const int is_valid = (in->pos + offset < in->len || !in);
  return is_valid ? (int)(unsigned char)in->buf[in->pos + offset] : -1;
}

size_t in_mem_get_read_count(const in_mem_t *in) {
  return in ? in->read_count : 0;
}