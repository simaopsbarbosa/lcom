#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void print_array(int *p, int n) {
  for (int i = 0; i < n; i++)
  printf("%d ", p[i]);
  printf("\n");
}

int main() {
  
  int n = 5;
  int *p = &n;
  printf("n=%d\n", n); // %d - format to a decimal      // 5
  printf("*p=%d\n", *p);                                // 5

  int s[100] = { 0 }; // all zeroes by the compiler
  int *d = malloc(100 * sizeof(int)); //new int[100] in C++,sizeof(int)=4
  memset(d, 0, 100); // all zeroes in run time

  s[1] = 1;
  printf("s[0]=%d\n", s[0]);                 // 0
  printf("*s=%d\n", *s);                     // 0
  printf("s[1]=%d\n", s[1]);                 // 1
  printf("*(s+1)=%d\n", *(s+1));             // 1

  printf("*p=%d\n", *p);                     // 5
  printf("p[0]=%d\n", p[0]);                 // 5
  
  printf("sizeof(s)=%u\n", sizeof(s));       // 400
  printf("sizeof(d)=%u\n", sizeof(d));       // 4

  *p = 0;
  char *cp = (char *)p;
  cp[0] = 'A';                               
  printf("*cp=%c\n", *cp); // %c - format for a character    // A
  printf("*p=%d\n", *p);                                     // 65

  print_array(s, 100);              // s[1] = 1 and the rest are 0´s
  print_array(d, 100);              // full 0´s

  free(d); // del[] d in C++

  return 0;
}