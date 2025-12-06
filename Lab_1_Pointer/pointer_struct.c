// pointer_struct.c
// Pointers to structs and the -> operator

#include <stdio.h>

struct Point {
    int x;
    int y;
};

void move_point(struct Point *p, int dx, int dy)
{
    // p is a pointer to a Point
    p->x += dx;  // same as (*p).x += dx;
    p->y += dy;  // same as (*p).y += dy;
}

void print_point(const struct Point *p)
{
    printf("Point at (%d, %d)\n", p->x, p->y);
}

int main(void)
{
    struct Point p1 = { .x = 3, .y = 4 };
    struct Point *ptr = &p1;

    printf("Initial: ");
    print_point(ptr);

    move_point(ptr, 5, -2);
    printf("After move: ");
    print_point(ptr);

    return 0;
}
