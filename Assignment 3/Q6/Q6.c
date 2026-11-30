/*
 * Q6: First N taxicab numbers Ta(2) (sums of two positive cubes in >= 2 ways).
 * Usage: ./q6_taxicab N
 *
 * Method (no fixed upper bound): a min-heap generates every sum a^3+b^3
 * (1 <= a <= b) in non-decreasing order. Equal sums come out next to each
 * other, so a group of >= 2 equal sums is a taxicab number. We stop as soon
 * as N taxicab numbers have been printed.
 *
 * Heap rule: pop (a,b); push (a,b+1); if a == b also push (a+1,a+1).
 * This produces each pair (a,b) exactly once, and the heap only holds
 * about max(a) entries.
 */
#include <stdio.h>
#include <stdlib.h>

typedef unsigned long long ull;
typedef struct { ull sum, a, b; } Node;

typedef struct { Node *data; size_t size, cap; } Heap;

static int less(Node x, Node y)
{
    return x.sum < y.sum || (x.sum == y.sum && x.a < y.a);
}

static void heapPush(Heap *h, ull a, ull b)
{
    if (h->size == h->cap) {                         /* grow dynamically */
        h->cap = h->cap ? h->cap * 2 : 16;
        h->data = realloc(h->data, h->cap * sizeof(Node));
        if (!h->data) { fprintf(stderr, "Out of memory\n"); exit(1); }
    }
    Node n = {a * a * a + b * b * b, a, b};
    size_t i = h->size++;
    while (i > 0) {                                   /* sift up */
        size_t p = (i - 1) / 2;
        if (!less(n, h->data[p])) break;
        h->data[i] = h->data[p];
        i = p;
    }
    h->data[i] = n;
}

static Node heapPop(Heap *h)
{
    Node top = h->data[0];
    Node last = h->data[--h->size];
    size_t i = 0;
    while (2 * i + 1 < h->size) {                     /* sift down */
        size_t c = 2 * i + 1;
        if (c + 1 < h->size && less(h->data[c + 1], h->data[c])) c++;
        if (!less(h->data[c], last)) break;
        h->data[i] = h->data[c];
        i = c;
    }
    if (h->size > 0) h->data[i] = last;
    return top;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s N\n", argv[0]);
        return 1;
    }
    char *end;
    long n = strtol(argv[1], &end, 10);
    if (*end != '\0' || n < 1) {
        fprintf(stderr, "N must be an integer >= 1.\n");
        return 1;
    }

    Heap h = {NULL, 0, 0};
    heapPush(&h, 1, 1);

    ull curSum = 0;                 /* sum of the group being collected */
    ull (*pairs)[2] = NULL;         /* representations of curSum        */
    size_t pCount = 0, pCap = 0;
    long found = 0;

    while (found < n) {
        Node nd = heapPop(&h);
        heapPush(&h, nd.a, nd.b + 1);
        if (nd.a == nd.b) heapPush(&h, nd.a + 1, nd.a + 1);

        if (nd.sum == curSum) {                       /* same sum: another pair */
            if (pCount == pCap) {
                pCap = pCap ? pCap * 2 : 4;
                pairs = realloc(pairs, pCap * sizeof(*pairs));
            }
            pairs[pCount][0] = nd.a; pairs[pCount][1] = nd.b; pCount++;
        } else {
            /* the previous group is complete: print it if it is a taxicab number */
            if (pCount >= 2) {
                found++;
                printf("%ld. %llu", found, curSum);
                for (size_t i = 0; i < pCount; i++)
                    printf(" = %llu^3 + %llu^3", pairs[i][0], pairs[i][1]);
                printf("\n");
            }
            curSum = nd.sum;                          /* start a new group */
            pCount = 0;
            if (pCap == 0) { pCap = 4; pairs = malloc(pCap * sizeof(*pairs)); }
            pairs[pCount][0] = nd.a; pairs[pCount][1] = nd.b; pCount++;
        }
    }

    free(pairs);
    free(h.data);
    return 0;
}
