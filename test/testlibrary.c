#include <stddef.h>
#include <stdio.h>

extern void print(const unsigned char *arg, size_t size) {
  printf("%s\n", (const char *)arg);
}
