#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {

  int num1 = atoi(argv[2]);
  int num2 = atoi(argv[3]);

  if (strcmp(argv[1], "and") == 0) {
    printf("%d\n", num1 & num2);
  }
  else if (strcmp(argv[1], "or") == 0) {
    printf("%d\n", num1 | num2);
  }
  else if (strcmp(argv[1], "set") == 0) {
    num1 |= (1 << num2);
    printf("%d\n", num1);
  }
  else if (strcmp(argv[1], "unset") == 0) {
    num1 &= ~(1 << num2);
    printf("%d\n", num1);
  }
  else if (strcmp(argv[1], "byte") == 0) {
    printf("bit %d of %d is %d\n", num2, num1, (num1 >> (num2 * 8)) & 0xFF);
  }
  return 0;
}
