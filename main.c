#include <ctype.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  FILE *fptr;

  fptr = fopen(argv[1], "r");
  char data[100];
  if (fptr == NULL) {
    printf("Error opening file\n");
    return 1;
  }
  size_t length = strlen(data);
  unsigned char buffer[16];
  size_t n;
  int lines = 0;
  while ((n = fread(buffer, 1, 16, fptr)) > 0) {
    int i;
    printf("%08x ", lines * 16);
    for (i = 0; i + 1 < n; i = i + 2) {
      printf("%02x%02x ", buffer[i + 1], buffer[i]);
    }
    if (i < n) {
      printf("00%02x ", buffer[i]);
    }
    for (int rem = 8 - (i / 2); rem > 0; rem--)
      printf("     ");
    for (int i = 0; i < n; i++) {
      printf("%c", isprint(buffer[i]) ? buffer[i] : '.');
    }
    printf("\n");
    lines++;
  }
  printf("\n");
  return 0;
}
