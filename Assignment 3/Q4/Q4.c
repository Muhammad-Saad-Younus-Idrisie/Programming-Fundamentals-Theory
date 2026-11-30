/*
 * Q4: Pentagon pattern printer (odd N).
 *
 * PATTERN DESCRIPTION
 *   - The pentagon is drawn with '*' characters on a canvas that is
 *     (2N-1) rows tall and (4N-3) columns wide.
 *   - Centre line: column c = 2N-2 (the vertical axis of symmetry).
 *     The top vertex is on row 0 at column c.
 *   - Upper half (rows 0..N-1): two diagonal sides spread 2 columns per row
 *     (columns c-2r and c+2r). Row N-1 is the widest row: columns 0 and 4N-4.
 *   - Lower half (rows N..2N-2): two diagonal sides move 1 column inward per row
 *     (columns r-(N-1) and 4N-4-(r-(N-1))).
 *   - Bottom side (last row): N stars, 2 columns apart, from column N-1 to 3N-3.
 *   - So the bottom side has N stars; the upper slanted sides are steeper
 *     (2 columns/row) and the lower ones (1 column/row).
 *
 * Compile: gcc q4_pentagon.c -o q4
 */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;
    printf("Enter an odd value of N (>= 3): ");
    if (scanf("%d", &n) != 1 || n < 3 || n % 2 == 0) {
        printf("Invalid input: N must be an odd integer >= 3.\n");
        return 1;
    }

    int rows = 2 * n - 1;          /* canvas height */
    int cols = 4 * n - 3;          /* canvas width  */
    int centre = 2 * n - 2;        /* column of the top vertex */

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int star = 0;

            if (r < n) {
                /* Upper half: sides spread 2 columns per row */
                star = (c == centre - 2 * r) || (c == centre + 2 * r);
            } else if (r < rows - 1) {
                /* Lower half: sides come inward 1 column per row */
                int shift = r - (n - 1);
                star = (c == shift) || (c == cols - 1 - shift);
            } else {
                /* Last row: bottom side, N stars spaced 2 apart */
                star = (c >= n - 1 && c <= 3 * n - 3 && (c - (n - 1)) % 2 == 0);
            }
            putchar(star ? '*' : ' ');
        }
        putchar('\n');
    }
    return 0;
}
