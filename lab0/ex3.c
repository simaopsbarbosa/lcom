#include <stdio.h>
#include <stdlib.h>

// bitmask macro to improve clarity
#define BIT(n) (1 << (n))

// BITWISE MANIPULATION OPERATORS
/*
  bitwise AND (&) -> x&y -> Ex: 0101&1001=0001
  bitwise OR (|) -> x|y -> Ex: 0101|1001=1101
  bitwise XOR (^) -> x^y -> Ex: 0101^1001=1100
  bitwise NOT (~) -> ~x -> Ex: ~0101=1010
  bitwise LEFT SHIFT (<<) -> x<<y -> Ex: 0001<<2=0100
  bitwise RIGHT SHIFT (>>) -> x>>y -> Ex: 0100>>2=0001
*/

void print_binary(int n) {
  for (int i = 31; i >= 0; i--) { // print the 32 bits of n (integer)
    printf("%d", (n >> i) & 1);   // print the i-th bit of n
  }
  printf("\n");
}

int main() {
  int n = 0;
  printf("n=%d\n", n);
  n = n | 1;
  printf("n|1=%d\n", n);

  printf("0b101^0b10=%d\n", 0b101 ^ 0b10); // Ox111 -> 7
  printf("0xF+1=%d\n", 0xF + 1);           // Ox10 -> 16

  // MASKS
  // --------------------------------

  // to read the value of bit 3 we right shift 3 times and mask it with 1
  int k = 0xE;
  printf("k=%d\n", k);
  printf("bit 3 of k is %d\n", (k >> 3) & 1);

  // to set a single bit, for example bit 3
  k = k | (1 << 3);
  printf("k=%d\n", k);

  // to clear a single bit, for example bit 3
  k = k & ~(1 << 3);

  print_binary(221205);

  return 0;
}