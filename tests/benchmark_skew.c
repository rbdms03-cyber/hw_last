#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "hash_table.h"
#include "bplus_tree.h"

#define Q 1000
#define ROUNDS 5

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

static void run(const char *label, int n, int stride) {
    HashTable h;
    BPlusTree b;
    hash_table_init(&h, 17);
    bplus_tree_init(&b);

    for (int i = 0; i < n; i++) {
        int id = 10000000 + i * stride;
        hash_table_insert(&h, id);
        bplus_tree_insert(&b, id);
    }

    int *q = malloc(sizeof(int) * Q);
    srand(2026);
    for (int i = 0; i < Q; i++) q[i] = 10000000 + (rand() % n) * stride;

    double th = 0, tb = 0;
    volatile int sink = 0;
    for (int r = 0; r < ROUNDS; r++) {
        double s = now();
        for (int i = 0; i < Q; i++) sink += hash_table_search(&h, q[i]);
        th += now() - s;
        s = now();
        for (int i = 0; i < Q; i++) sink += bplus_tree_search(&b, q[i]);
        tb += now() - s;
    }
    printf("%-10s N=%-7d hash=%9.3f us/query  bplus=%7.3f us/query\n",
           label, n, th / ROUNDS / Q * 1e6, tb / ROUNDS / Q * 1e6);

    hash_table_free(&h);
    bplus_tree_free(&b);
    free(q);
}

int main(void) {
    int sizes[] = {1000, 10000, 100000};
    for (int k = 0; k < 3; k++) {
        run("sequential", sizes[k], 1);
        run("stride1024", sizes[k], 1024);
    }
    return 0;
}
