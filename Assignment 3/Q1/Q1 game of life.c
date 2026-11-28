#include <stdio.h>
#include <stdlib.h>

int **allocateGrid(int n) {
    int **grid = (int **)malloc((size_t)n * sizeof(int *));
    if (grid == NULL) {
        return NULL;
    }

    for (int r = 0; r < n; r++) {
        grid[r] = (int *)malloc((size_t)n * sizeof(int));
        if (grid[r] == NULL) {
            for (int k = 0; k < r; k++) {
                free(grid[k]);
            }
            free(grid);
            return NULL;
        }
    }

    return grid;
}

void freeGrid(int **grid, int n) {
    if (grid == NULL) {
        return;
    }

    for (int r = 0; r < n; r++) {
        free(grid[r]);
    }
    free(grid);
}

int countLiveNeighbors(int **grid, int n, int row, int col) {
    int liveNeighbors = 0;

    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) {
                continue;
            }

            int nr = row + dr;
            int nc = col + dc;

            if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                if (grid[nr][nc] == 1) {
                    liveNeighbors++;
                }
            }
        }
    }

    return liveNeighbors;
}

void simulateGeneration(int **curr_grid, int **next_grid, int n) {
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            int neighbors = countLiveNeighbors(curr_grid, n, r, c);

            if (curr_grid[r][c] == 1) {
                next_grid[r][c] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else {
                next_grid[r][c] = (neighbors == 3) ? 1 : 0;
            }
        }
    }
}

void printGrid(int **grid, int n) {
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            printf("%d", grid[r][c]);
            if (c < n - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening input file");
        return 1;
    }

    int n = 0;
    int g = 0;

    if (fscanf(fp, "%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Invalid grid size N in input file.\n");
        fclose(fp);
        return 1;
    }

    if (fscanf(fp, "%d", &g) != 1 || g < 0) {
        fprintf(stderr, "Invalid number of generations G in input file.\n");
        fclose(fp);
        return 1;
    }

    int **curr_grid = allocateGrid(n);
    int **next_grid = allocateGrid(n);
    if (curr_grid == NULL || next_grid == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        freeGrid(curr_grid, n);
        freeGrid(next_grid, n);
        fclose(fp);
        return 1;
    }

    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (fscanf(fp, "%d", &curr_grid[r][c]) != 1) {
                fprintf(stderr, "Error reading cell (%d, %d) from file.\n", r, c);
                freeGrid(curr_grid, n);
                freeGrid(next_grid, n);
                fclose(fp);
                return 1;
            }
        }
    }

    fclose(fp);

    for (int gen = 0; gen < g; gen++) {
        simulateGeneration(curr_grid, next_grid, n);

        int **temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;
    }

    printf("Grid after %d generations:\n", g);
    printGrid(curr_grid, n);

    freeGrid(curr_grid, n);
    freeGrid(next_grid, n);

    return 0;
}
