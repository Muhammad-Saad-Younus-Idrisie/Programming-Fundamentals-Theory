/*
 * Q3: Polymorphic geometry engine using void* and type-tagged structs.
 * Every struct starts with `int type`, so a void* to any shape can be read
 * as an int* to discover which struct it really is.
 *
 * Property meanings:
 *   PROP_AREA      : area (Dot and Line = 0)
 *   PROP_LENGTH    : perimeter (Line: its length, Dot: 0)
 *   PROP_DISTANCE  : distance from origin (0,0) to the shape's reference point:
 *                    Dot = the point, Line = midpoint, Triangle = centroid,
 *                    Square/Rectangle = centre.
 * Rectangle/Square (x,y) is the bottom-left corner.
 *
 * Compile: gcc q3_polymorphic_shapes.c -o q3 -lm
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

enum { T_DOT = 0, T_LINE, T_TRIANGLE, T_SQUARE, T_RECTANGLE };
enum { PROP_AREA = 0, PROP_LENGTH, PROP_DISTANCE };

typedef struct { int type; float x, y; } Dot;
typedef struct { int type; float x1, y1, x2, y2; } Line;
typedef struct { int type; float x1, y1, x2, y2, x3, y3; } Triangle;
typedef struct { int type; float x, y, side; } Square;
typedef struct { int type; float x, y, width, height; } Rectangle;

static float dist(float x1, float y1, float x2, float y2)
{
    return sqrtf((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

float calculateProperty(void *shapePtr, int propertyType)
{
    if (shapePtr == NULL) return -1.0f;
    int type = *(int *)shapePtr;              /* inspect the first member */

    switch (type) {
    case T_DOT: {
        Dot *d = (Dot *)shapePtr;
        if (propertyType == PROP_DISTANCE) return dist(0, 0, d->x, d->y);
        return 0.0f;                          /* no area or perimeter */
    }
    case T_LINE: {
        Line *l = (Line *)shapePtr;
        if (propertyType == PROP_LENGTH) return dist(l->x1, l->y1, l->x2, l->y2);
        if (propertyType == PROP_DISTANCE)
            return dist(0, 0, (l->x1 + l->x2) / 2, (l->y1 + l->y2) / 2);
        return 0.0f;
    }
    case T_TRIANGLE: {
        Triangle *t = (Triangle *)shapePtr;
        if (propertyType == PROP_AREA)        /* shoelace formula */
            return fabsf(t->x1 * (t->y2 - t->y3) + t->x2 * (t->y3 - t->y1) +
                         t->x3 * (t->y1 - t->y2)) / 2.0f;
        if (propertyType == PROP_LENGTH)
            return dist(t->x1, t->y1, t->x2, t->y2) + dist(t->x2, t->y2, t->x3, t->y3) +
                   dist(t->x3, t->y3, t->x1, t->y1);
        return dist(0, 0, (t->x1 + t->x2 + t->x3) / 3, (t->y1 + t->y2 + t->y3) / 3);
    }
    case T_SQUARE: {
        Square *s = (Square *)shapePtr;
        if (propertyType == PROP_AREA) return s->side * s->side;
        if (propertyType == PROP_LENGTH) return 4 * s->side;
        return dist(0, 0, s->x + s->side / 2, s->y + s->side / 2);
    }
    case T_RECTANGLE: {
        Rectangle *r = (Rectangle *)shapePtr;
        if (propertyType == PROP_AREA) return r->width * r->height;
        if (propertyType == PROP_LENGTH) return 2 * (r->width + r->height);
        return dist(0, 0, r->x + r->width / 2, r->y + r->height / 2);
    }
    default:
        fprintf(stderr, "Unknown shape type %d\n", type);
        return -1.0f;
    }
}

int main(void)
{
    const char *names[] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};
    enum { COUNT = 5 };

    /* Dynamically allocate one instance of each shape */
    Dot *d = malloc(sizeof(Dot));
    Line *l = malloc(sizeof(Line));
    Triangle *t = malloc(sizeof(Triangle));
    Square *s = malloc(sizeof(Square));
    Rectangle *r = malloc(sizeof(Rectangle));
    if (!d || !l || !t || !s || !r) { fprintf(stderr, "Out of memory\n"); return 1; }

    *d = (Dot){T_DOT, 3, 4};
    *l = (Line){T_LINE, 0, 0, 6, 8};
    *t = (Triangle){T_TRIANGLE, 0, 0, 4, 0, 0, 3};
    *s = (Square){T_SQUARE, 1, 1, 2};
    *r = (Rectangle){T_RECTANGLE, 2, 3, 5, 4};

    /* Store them all in one array of void* */
    void *shapes[COUNT] = {d, l, t, s, r};

    printf("%-10s %10s %12s %20s\n", "Shape", "Area", "Perimeter", "DistFromOrigin");
    for (int i = 0; i < COUNT; i++) {
        int type = *(int *)shapes[i];
        printf("%-10s %10.3f %12.3f %20.3f\n", names[type],
               calculateProperty(shapes[i], PROP_AREA),
               calculateProperty(shapes[i], PROP_LENGTH),
               calculateProperty(shapes[i], PROP_DISTANCE));
    }

    for (int i = 0; i < COUNT; i++) free(shapes[i]);
    return 0;
}
