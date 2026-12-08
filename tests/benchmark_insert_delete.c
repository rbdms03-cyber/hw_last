
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "linear_search.h"
#include "hash_table.h"
#include "bplus_tree.h"

#define MIN_CARD_ID 10000000
#define NEW_CARD_ID 50000000
#define TEST_COUNT 100

#define DATASET_COUNT 4

const int DATA_SIZES[DATASET_COUNT] = {
    1000,
    10000,
    100000,
    1000000
};

size_t count_bplus_nodes(const BPlusNode *node) {
    if (node == NULL) {
        return 0;
    }

    size_t count = 1;

    // 리프 노드가 아니면 자식 노드 탐색
    if (!node->is_leaf) {
        for (int i = 0; i <= node->num_keys; i++) {
            count += count_bplus_nodes(node->children[i]);
        }
    }

    return count;
}

double elapsed_time(clock_t start, clock_t end) {
    return (double)(end - start) / CLOCKS_PER_SEC;
}

void shuffle(int arr[], int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);

        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int *generate_data(int size) {
    int *data = malloc(sizeof(int) * size);

    if (data == NULL) {
        return NULL;
    }

    for (int i = 0; i < size; i++) {
        data[i] = MIN_CARD_ID + i;
    }

    shuffle(data, size);

    return data;
}

void run_linear_test(int size, int *data) {
    int *arr = malloc(sizeof(int) * (size + TEST_COUNT));

    if (arr == NULL) {
        printf("Linear allocation failed\n");
        return;
    }

    for (int i = 0; i < size; i++) {
        arr[i] = data[i];
    }

    int current_size = size;

    clock_t start = clock();

    for (int i = 0; i < TEST_COUNT; i++) {
        linear_insert(
            arr,
            &current_size,
            size + TEST_COUNT,
            NEW_CARD_ID + i
        );
    }

    clock_t end = clock();

    double insert_time = elapsed_time(start, end);

    start = clock();

    for (int i = 0; i < TEST_COUNT; i++) {
        linear_delete(
            arr,
            &current_size,
            NEW_CARD_ID + i
        );
    }

    end = clock();

    double delete_time = elapsed_time(start, end);

    printf("Linear Search:\n");
    printf("  Insert: %.6f sec\n", insert_time);
    printf("  Delete: %.6f sec\n", delete_time);

    free(arr);
}

void run_hash_test(int size, int *data) {
    HashTable table;

    if (!hash_table_init(&table, 17)) {
        printf("Hash Table initialization failed\n");
        return;
    }

    for (int i = 0; i < size; i++) {
        if (!hash_table_insert(&table, data[i])) {
            printf("Hash Table initial insertion failed\n");
            hash_table_free(&table);
            return;
        }
    }

    clock_t start = clock();

    for (int i = 0; i < TEST_COUNT; i++) {
        hash_table_insert(&table, NEW_CARD_ID + i);
    }

    clock_t end = clock();

    double insert_time = elapsed_time(start, end);

    start = clock();

    for (int i = 0; i < TEST_COUNT; i++) {
        hash_table_delete(&table, NEW_CARD_ID + i);
    }

    end = clock();

    double delete_time = elapsed_time(start, end);

    printf("Hash Table:\n");
    printf("  Insert: %.6f sec\n", insert_time);
    printf("  Delete: %.6f sec\n", delete_time);

    hash_table_free(&table);
}

void run_bplus_test(int size, int *data) {
    BPlusTree tree;
    bplus_tree_init(&tree);

    for (int i = 0; i < size; i++) {
        if (!bplus_tree_insert(&tree, data[i])) {
            printf("B+ Tree initial insertion failed\n");
            bplus_tree_free(&tree);
            return;
        }
    }

    clock_t start = clock();

    for (int i = 0; i < TEST_COUNT; i++) {
        bplus_tree_insert(&tree, NEW_CARD_ID + i);
    }

    clock_t end = clock();

    double insert_time = elapsed_time(start, end);

    start = clock();

    for (int i = 0; i < TEST_COUNT; i++) {
        bplus_tree_delete(&tree, NEW_CARD_ID + i);
    }

    end = clock();

    double delete_time = elapsed_time(start, end);

    printf("B+ Tree:\n");
    printf("  Insert: %.6f sec\n", insert_time);
    printf("  Delete: %.6f sec\n", delete_time);

    bplus_tree_free(&tree);
}

int main(void) {
    srand(2026);

    printf("====================================\n");
    printf(" Insert / Delete Benchmark\n");
    printf("====================================\n");

    printf("Operation count: %d\n", TEST_COUNT);

    for (int d = 0; d < DATASET_COUNT; d++) {
        int size = DATA_SIZES[d];

        int *data = generate_data(size);

        if (data == NULL) {
            printf("Dataset allocation failed\n");
            return 1;
        }

        printf("\n------------------------------------\n");
        printf("Dataset size: %d\n", size);
        printf("------------------------------------\n");

        run_linear_test(size, data);
        run_hash_test(size, data);
        run_bplus_test(size, data);

        free(data);
    }

    printf("\n====================================\n");
    printf("Benchmark completed.\n");
    printf("====================================\n");

    return 0;
}
