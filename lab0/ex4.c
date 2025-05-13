#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int w, h; // width, height
} Plane;

typedef struct {
  Plane base;
  int d; // depth
} Volume;

typedef union { // Unions are composed of data types that store each field in the same initial
                // memory position.
  int i;
  char c[10];
  Plane p;
} Mix;

// we have two field access operators:
// [ .  ] variables of a struct
// [ -> ] pointers of a struct

void print_plane(Plane *p) {
  printf("W %d, H %d\n", p->w, p->h);
}

void print_volume(Volume *v) {
  printf("W %d, H %d, D %d\n", v->base.w, v->base.h, v->d);
}

Plane *create_plane() {
  Plane plane = {1, 2};
  return &plane;
}

Plane *new_plane(int w, int h) {
  Plane *p = malloc(sizeof(Plane));
  p->w = w;
  p->h = h;
  return p;
}

Volume *new_volume(Plane *p, int d) {
  Volume *v = malloc(sizeof(Volume));
  v->base.w = p->w;
  v->base.h = p->h;
  v->d = d;
  return v;
}

int main() {
  Plane p = {5, 2};
  Volume v = {p, 3};
  print_plane(&p);
  print_plane((Plane *)&v); // we can print plane on a Volume because the memory is stored ordered
                            // by the declaration of fields and since the first member of Volume
                            // is a Plane, by casting the pointer of the Volume variable, it will
                            // be interpreted as a Plane
  print_volume(&v);

  // CHALLANGE 3
  // --------------------------------

  Plane *plane = create_plane();
  printf("Width is %d", plane->w);

  // the problem with this and create_plane() function:
  /*
    The Plane plane variable inside create_plane() is allocated on the stack.
    When the function returns, the stack frame is destroyed, and the memory allocated to plane is
    invalid. Returning a pointer to this local variable results in accessing deallocated memory,
    leading to undefined behavior.

    the solution:
    We need to allocate memory for the Plane structure dynamically so that it persists beyond the
    function's execution. We can do this using malloc().
  */

  // CHALLANGE 4
  // --------------------------------

  Plane *plane1 = new_plane(5, 2);
  Volume *volume1 = new_volume(plane1, 3);

  free(volume1); // we have to free volume first
  free(plane1);

  printf("sizeof(Mix)=%u\n", sizeof(Mix)); // 12

  Mix m;
  m.p.h = 3;
  m.p.w = 5;
  printf("m.i=%d\n", m.i); // 5
  print_plane(&m.p);
  strcpy(m.c, "Hello!\n");
  printf("%s", m.c);       // %s - format for a string
  printf("m.i=%d\n", m.i); // 1819043144

  return 0;
}