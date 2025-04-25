#include <stdio.h>
#include <stdlib.h>

void print_array(int *p, int n) {
  for (int i = 0; i < n; i++)
    printf("%d ", p[i]);
  printf("\n");
}

int main() {

  // POINTERS
  // --------------------------------

  int n = 5;
  int *p = &n; // p is a pointer to n
  printf("n=%d\n", n);
  printf("*p=%d\n", *p); // *p is the value of n

  // ARRAYS
  // --------------------------------

  // static array
  int s[100] = {0}; //  -> all zeros (compiler)

  // dynamic array
  int *d = malloc(100 * sizeof(int));
  // memset(d, 0, 100); -> all zeros (runtime)

  // how much is sizeof(int)? 4 bytes

  s[1] = 1;
  printf("s[0]=%d\n", s[0]);       // 0
  printf("*s=%d\n", *s);           // 0
  printf("s[1]=%d\n", s[1]);       // 1
  printf("*(s+1)=%d\n", *(s + 1)); // 1

  // pointer arithmetic -> summing or subtracting a pointer will change the pointer to the next or
  // previous memory address (depending on the size of the base type)

  printf("*p=%d\n", *p);     // 5
  printf("p[0]=%d\n", p[0]); // same thing -> 5

  printf("sizeof(s)=%u\n", sizeof(s)); // 400 (100 * 4)
  printf("sizeof(d)=%u\n", sizeof(d)); // 8 (size of address of 64-bit system)

  *p = 0;
  char *cp = (char *)p;
  cp[0] = 'A';             // 65 in ASCII
  printf("*cp=%c\n", *cp); // A
  printf("*p=%d\n", *p);   // 65

  print_array(s, 100);
  print_array(d, 100); // both print the arrays

  free(d); // never forget to free dynamiccly allocated memory

  return 0;
}