#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

typedef struct {
    float *data;
    float **rows;
    float ***sheets;
    int n;
} Volume3D;

Volume3D allocateVolume3D(int n) {
    Volume3D vol;
    vol.n = n;
    vol.data = (float *)calloc((size_t)n * n * n, sizeof(float));
    vol.rows = (float **)malloc((size_t)n * n * sizeof(float *));
    vol.sheets = (float ***)malloc((size_t)n * sizeof(float **));

    if (!vol.data || !vol.rows || !vol.sheets) {
        free(vol.data);
        free(vol.rows);
        free(vol.sheets);
        vol.data = NULL;
        vol.rows = NULL;
        vol.sheets = NULL;
        return vol;
    }

    for (int z = 0; z < n; z++) {
        vol.sheets[z] = &vol.rows[z * n];
        for (int y = 0; y < n; y++) {
            vol.rows[z * n + y] = &vol.data[(z * n + y) * n];
        }
    }

    return vol;
}

void freeVolume3D(Volume3D *vol) {
    if (!vol) {
        return;
    }
    free(vol->sheets);
    free(vol->rows);
    free(vol->data);
    vol->sheets = NULL;
    vol->rows = NULL;
    vol->data = NULL;
}

void fft1D(float *real, float *imag, int n) {
    int j = 0;
    for (int i = 1; i < n; i++) {
        int bit = n >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;

        if (i < j) {
            float tempR = real[i];
            real[i] = real[j];
            real[j] = tempR;

            float tempI = imag[i];
            imag[i] = imag[j];
            imag[j] = tempI;
        }
    }

    for (int len = 2; len <= n; len <<= 1) {
        double angle = -2.0 * M_PI / len;
        float wLenR = (float)cos(angle);
        float wLenI = (float)sin(angle);

        for (int i = 0; i < n; i += len) {
            float wR = 1.0f;
            float wI = 0.0f;
            int half = len >> 1;

            for (int k = 0; k < half; k++) {
                int uIdx = i + k;
                int vIdx = uIdx + half;

                float vR = real[vIdx] * wR - imag[vIdx] * wI;
                float vI = real[vIdx] * wI + imag[vIdx] * wR;

                real[vIdx] = real[uIdx] - vR;
                imag[vIdx] = imag[uIdx] - vI;
                real[uIdx] += vR;
                imag[uIdx] += vI;

                float nextWR = wR * wLenR - wI * wLenI;
                wI = wR * wLenI + wI * wLenR;
                wR = nextWR;
            }
        }
    }
}

void fft2D(float **real_sheet, float **imag_sheet, int n) {
    for (int i = 0; i < n; i++) {
        fft1D(real_sheet[i], imag_sheet[i], n);
    }

    float *colReal = (float *)malloc((size_t)n * sizeof(float));
    float *colImag = (float *)malloc((size_t)n * sizeof(float));
    if (!colReal || !colImag) {
        free(colReal);
        free(colImag);
        return;
    }

    for (int c = 0; c < n; c++) {
        for (int r = 0; r < n; r++) {
            colReal[r] = real_sheet[r][c];
            colImag[r] = imag_sheet[r][c];
        }

        fft1D(colReal, colImag, n);

        for (int r = 0; r < n; r++) {
            real_sheet[r][c] = colReal[r];
            imag_sheet[r][c] = colImag[r];
        }
    }

    free(colReal);
    free(colImag);
}

int main(int argc, char *argv[]) {
    const char *filename = (argc == 2) ? argv[1] : "grid3d.txt";

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Error opening input file");
        return 1;
    }

    int n = 0;
    if (fscanf(fp, "%d", &n) != 1 || n <= 0 || (n & (n - 1)) != 0) {
        fprintf(stderr, "Invalid N (must be a positive power of 2).\n");
        fclose(fp);
        return 1;
    }

    Volume3D origReal = allocateVolume3D(n);
    Volume3D origImag = allocateVolume3D(n);
    Volume3D transReal = allocateVolume3D(n);
    Volume3D transImag = allocateVolume3D(n);

    if (!origReal.data || !origImag.data || !transReal.data || !transImag.data) {
        fprintf(stderr, "Memory allocation failed.\n");
        freeVolume3D(&origReal);
        freeVolume3D(&origImag);
        freeVolume3D(&transReal);
        freeVolume3D(&transImag);
        fclose(fp);
        return 1;
    }

    for (int z = 0; z < n; z++) {
        for (int y = 0; y < n; y++) {
            for (int x = 0; x < n; x++) {
                if (fscanf(fp, "%f", &origReal.sheets[z][y][x]) != 1) {
                    fprintf(stderr, "Error reading grid data.\n");
                    freeVolume3D(&origReal);
                    freeVolume3D(&origImag);
                    freeVolume3D(&transReal);
                    freeVolume3D(&transImag);
                    fclose(fp);
                    return 1;
                }
            }
        }
    }
    fclose(fp);

    for (int z = 0; z < n; z++) {
        fft2D(origReal.sheets[z], origImag.sheets[z], n);
    }

    for (int z = 0; z < n; z++) {
        for (int y = 0; y < n; y++) {
            for (int x = 0; x < n; x++) {
                transReal.sheets[z][y][x] = origReal.sheets[x][y][z];
                transImag.sheets[z][y][x] = origImag.sheets[x][y][z];
            }
        }
    }

    for (int x = 0; x < n; x++) {
        for (int y = 0; y < n; y++) {
            fft1D(transReal.sheets[x][y], transImag.sheets[x][y], n);
        }
    }

    for (int z = 0; z < n; z++) {
        for (int y = 0; y < n; y++) {
            for (int x = 0; x < n; x++) {
                origReal.sheets[x][y][z] = transReal.sheets[z][y][x];
                origImag.sheets[x][y][z] = transImag.sheets[z][y][x];
            }
        }
    }

    printf("Magnitude of final 3D FFT slice at z = 0:\n");
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            float re = origReal.sheets[0][y][x];
            float im = origImag.sheets[0][y][x];
            float mag = sqrtf(re * re + im * im);
            printf("%.4f", mag);
            if (x < n - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }

    freeVolume3D(&origReal);
    freeVolume3D(&origImag);
    freeVolume3D(&transReal);
    freeVolume3D(&transImag);

    return 0;
}
