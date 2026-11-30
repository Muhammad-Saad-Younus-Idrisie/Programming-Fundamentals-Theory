/*
 * Q7: Convex hull engine (type-tagged Dot/Line structs).
 * Reads points.txt:  N, then N lines "x,y". Prints each hull edge, its
 * length (via calculateProperty) and the total hull perimeter.
 * Algorithm: Andrew's monotone chain, O(n log n). Edges are returned
 * counter-clockwise. Collinear points on the boundary are dropped.
 * If all points are collinear the hull is a segment; it is returned as two
 * opposite edges so that the perimeter is 2 x length.
 *
 * Note: coordinates use double here (as in the brief), so calculateProperty
 * returns double in this file to keep full precision.
 *
 * Compile: gcc q7_convex_hull.c -o q7 -lm
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct { int type; double x, y; } Dot;                 /* type = 0 */
typedef struct { int type; double x1, y1, x2, y2; } Line;      /* type = 1 */

enum { T_DOT = 0, T_LINE = 1 };
enum { PROP_AREA = 0, PROP_LENGTH, PROP_DISTANCE };

/* Generic property function (Dot and Line cases from Q3). */
double calculateProperty(void *shapePtr, int propertyType)
{
    switch (*(int *)shapePtr) {
    case T_DOT: {
        Dot *d = shapePtr;
        return propertyType == PROP_DISTANCE ? hypot(d->x, d->y) : 0.0;
    }
    case T_LINE: {
        Line *l = shapePtr;
        if (propertyType == PROP_LENGTH) return hypot(l->x2 - l->x1, l->y2 - l->y1);
        if (propertyType == PROP_DISTANCE) return hypot((l->x1 + l->x2) / 2, (l->y1 + l->y2) / 2);
        return 0.0;
    }
    }
    return -1.0;
}

/* Sort by x, then by y. */
static int cmpDot(const void *a, const void *b)
{
    const Dot *p = a, *q = b;
    if (p->x != q->x) return (p->x < q->x) ? -1 : 1;
    if (p->y != q->y) return (p->y < q->y) ? -1 : 1;
    return 0;
}

/* Cross product of (a->b) x (a->c): > 0 means a left (counter-clockwise) turn. */
static double cross(Dot a, Dot b, Dot c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

Line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount)
{
    *hullEdgeCount = 0;
    if (n < 1) return NULL;

    Dot *s = malloc(n * sizeof(Dot));                 /* sorted copy */
    Dot *hull = malloc((2 * n + 1) * sizeof(Dot));    /* hull vertices */
    if (!s || !hull) { free(s); free(hull); return NULL; }
    for (int i = 0; i < n; i++) s[i] = points[i];
    qsort(s, n, sizeof(Dot), cmpDot);

    int k = 0;
    for (int i = 0; i < n; i++) {                     /* lower hull */
        while (k >= 2 && cross(hull[k - 2], hull[k - 1], s[i]) <= 0) k--;
        hull[k++] = s[i];
    }
    for (int i = n - 2, t = k + 1; i >= 0; i--) {     /* upper hull */
        while (k >= t && cross(hull[k - 2], hull[k - 1], s[i]) <= 0) k--;
        hull[k++] = s[i];
    }
    if (k > 1) k--;                                   /* last point repeats the first */

    /* k hull vertices. 1 vertex -> no edges; 2 vertices -> two opposite edges. */
    int edges = (k >= 2) ? k : 0;
    Line *out = NULL;
    if (edges > 0) {
        out = malloc(edges * sizeof(Line));
        for (int i = 0; i < edges; i++) {
            Dot a = hull[i], b = hull[(i + 1) % k];
            out[i] = (Line){T_LINE, a.x, a.y, b.x, b.y};
        }
    }
    *hullEdgeCount = edges;
    free(s);
    free(hull);
    return out;
}

int main(int argc, char *argv[])
{
    const char *fname = (argc >= 2) ? argv[1] : "points.txt";
    FILE *fp = fopen(fname, "r");
    if (!fp) { fprintf(stderr, "Cannot open %s\n", fname); return 1; }

    int n;
    if (fscanf(fp, "%d", &n) != 1 || n < 3) {
        fprintf(stderr, "First line must be N >= 3.\n");
        fclose(fp);
        return 1;
    }

    Dot *pts = malloc(n * sizeof(Dot));
    if (!pts) { fclose(fp); return 1; }
    for (int i = 0; i < n; i++) {
        pts[i].type = T_DOT;
        if (fscanf(fp, " %lf , %lf", &pts[i].x, &pts[i].y) != 2) {
            fprintf(stderr, "Bad point on line %d.\n", i + 2);
            free(pts); fclose(fp);
            return 1;
        }
    }
    fclose(fp);

    int m;
    Line *hull = computeConvexHull(pts, n, &m);

    printf("Convex hull has %d edge(s):\n", m);
    double perimeter = 0.0;
    for (int i = 0; i < m; i++) {
        double len = calculateProperty(&hull[i], PROP_LENGTH);   /* polymorphic call */
        perimeter += len;
        printf("Edge %d: (%.4f, %.4f) -> (%.4f, %.4f)  length = %.4f\n",
               i + 1, hull[i].x1, hull[i].y1, hull[i].x2, hull[i].y2, len);
    }
    printf("Total perimeter = %.4f\n", perimeter);

    free(hull);
    free(pts);
    return 0;
}
