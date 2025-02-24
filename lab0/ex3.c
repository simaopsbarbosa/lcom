#include <stdlib.h>
#include <stdio.h>

// AND - &
// OR  - |
// XOR - ^
// NOT - ~
// LEFT SHIFT  - <<
// RIGHT SHIFT - >>

void print_binary(int n) {
  for(int i = 31; i >= 0; i--) {
    printf("%d", (n >> i) & 1);
  }
  printf("\n");
}

int main() {

  int n = 0;
  printf("n=%d\n", n);                        // 0
  n = n | 1;
  printf("n|1=%d\n", n);                      // 1

  printf("0b101^0b10=%d\n", 0b101^0b10);      // 0x111 = 7
  printf("0xF+1=%d\n", 0xF+1);                // 0x10 = 16

  int k = 0xE;            
  printf("k=%d\n", k);                        // 14
  printf("Bit 3 of k is %d\n", (k >> 3) & 1); // 1

  printf("Bit 3 of k is %d\n", (k & 0b1000) >> 3); // 1

  k |= (1 << 3); // k = k | (1 << 3)
  printf("k=%d\n", k);                        // 14

  k &= ~(1 << 3); // k = k & ~(1 << 3)        
  printf("k=%d\n", k);                        // 6

  print_binary(2336612);              // 00000000001000111010011101100100

  return 0;
}