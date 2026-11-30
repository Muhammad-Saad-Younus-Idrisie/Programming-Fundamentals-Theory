/*
 * Q5: Star-shaped pattern printer (odd N).
 *
 * PATTERN DESCRIPTION
 *   - Canvas: (3N-2) rows by (4N-3) columns. Axis of symmetry: column c = 2N-2.
 *     The pattern is mirror symmetric about that column.
 *   - Top tip at row 0, column c.
 *   - Two top sides run diagonally (1 column per row) down to row N-1, where each
 *     meets a horizontal arm of N stars (columns 0..N-1 on the left, mirrored on
 *     the right). The arm length is therefore N and the gap between arms is 2N-3.
 *   - From each arm's outer end the lower edge goes diagonally inward for N-1 rows
 *     (reaching column N-1 on row 2N-2), then the leg's outer edge goes
 *     diagonally outward for N-1 rows back to column 0 on the last row (3N-3).
 *   - From the centre point (row 2N-2, column c) two inner leg edges run
 *     diagonally outward/down for N-1 rows, ending on the last row at columns N-1
 *     and 3N-3.
 *   - Every side has slope 1 column per row, except the horizontal arms.
 *
 * Compile: gcc q5_star_pattern.c -o q5
 */
#include <stdio.h>
#include <stdlib.h>

/* Draw a straight segment (horizontal, vertical or 45-degree) on the canvas. */
static void drawLine(char **g, int r0, int c0, int r1, int c1)
{
    int dr = (r1 > r0) - (r1 < r0);       /* step direction: -1, 0 or +1 */
    int dc = (c1 > c0) - (c1 < c0);
    int r = r0, c = c0;
    for (;;) {
        g[r][c] = '*';
        if (r == r1 && c == c1) break;
        r += dr;
        c += dc;
    }
}

/* Draw a segment and its mirror image about the vertical axis. */
static void drawSym(char **g, int cols, int r0, int c0, int r1, int c1)
{
    drawLine(g, r0, c0, r1, c1);
    drawLine(g, r0, cols - 1 - c0, r1, cols - 1 - c1);
}

int main(void)
{
    int n;
    printf("Enter an odd value of N (>= 3): ");
    if (scanf("%d", &n) != 1 || n < 3 || n % 2 == 0) {
        printf("Invalid input: N must be an odd integer >= 3.\n");
        return 1;
    }

    int rows = 3 * n - 2, cols = 4 * n - 3, centre = 2 * n - 2;

    /* Allocate a blank canvas */
    char **g = malloc(rows * sizeof(char *));
    for (int r = 0; r < rows; r++) {
        g[r] = malloc(cols);
        for (int c = 0; c < cols; c++) g[r][c] = ' ';
    }

    /* Key points (row, col) of the left half; the right half is mirrored */
    drawSym(g, cols, 0, centre, n - 1, n - 1);               /* tip -> arm top edge   */
    drawSym(g, cols, n - 1, n - 1, n - 1, 0);                /* horizontal arm        */
    drawSym(g, cols, n - 1, 0, 2 * n - 2, n - 1);            /* arm lower edge        */
    drawSym(g, cols, 2 * n - 2, n - 1, 3 * n - 3, 0);        /* leg outer edge        */
    drawSym(g, cols, 2 * n - 2, centre, 3 * n - 3, n - 1);   /* leg inner edge        */

    /* Print the canvas, trimming trailing spaces */
    for (int r = 0; r < rows; r++) {
        int last = cols - 1;
        while (last >= 0 && g[r][last] == ' ') last--;
        for (int c = 0; c <= last; c++) putchar(g[r][c]);
        putchar('\n');
    }

    for (int r = 0; r < rows; r++) free(g[r]);
    free(g);
    return 0;
}
