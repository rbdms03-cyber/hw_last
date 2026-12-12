
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "linear_search.h"
#include "hash_table.h"
#include "bplus_tree.h"

#define MIN_CARD_ID 10000000
#define NEW_CARD_ID 50000000
#define TEST_COUNT 100

// 새로 넣을 ID: 저장 키 사이사이(홀수 오프셋)에 흩어진 값
static int new_id(int i, int size) {
    return MIN_CARD_ID + 2 * ((i * 7919) % size) + 1;
}
#define BENCHMARK_ROUNDS 5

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
        data[i] = MIN_CARD_ID + 2 * i;  // 저장 키: 짝수 오프셋
    }

    shuffle(data, size);

    return data;
}

void run_linear_test(
    int size,
    int *data,
    double *insert_result,
    double *delete_result
) {int *arr = malloc(sizeof(int) * (size + TEST_COUNT));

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
            new_id(i, size)
        );
    }

    clock_t end = clock();

    double insert_time = elapsed_time(start, end);
    *insert_result = insert_time;

    start = clock();

    for (int i = 0; i < TEST_COUNT; i++) {
        linear_delete(
            arr,
            &current_size,
            new_id(i, size)
        );
    }

    end = clock();

    double delete_time = elapsed_time(start, end);
    *delete_result = delete_time;

    printf("Linear Search:\n");
    printf("  Insert: %.6f sec\n", insert_time);
    printf("  Delete: %.6f sec\n", delete_time);

    free(arr);
}

void run_hash_test(
    int size,
    int *data,
    double *insert_result,
    double *delete_result
) {HashTable table;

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
        hash_table_insert(&table, new_id(i, size));
    }

    clock_t end = clock();

    double insert_time = elapsed_time(start, end);
    *insert_result = insert_time;

    start = clock();

    for (int i = 0; i < TEST_COUNT; i++) {
        hash_table_delete(&table, new_id(i, size));
    }

    end = clock();

    double delete_time = elapsed_time(start, end);
    *delete_result = delete_time;

    printf("Hash Table:\n");
    printf("  Insert: %.6f sec\n", insert_time);
    printf("  Delete: %.6f sec\n", delete_time);

    hash_table_free(&table);
}

void run_bplus_test(
    int size,
    int *data,
    double *insert_result,
    double *delete_result
) {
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
        bplus_tree_insert(&tree, new_id(i, size));
    }

    clock_t end = clock();

    double insert_time = elapsed_time(start, end);
    *insert_result = insert_time;

    start = clock();

    for (int i = 0; i < TEST_COUNT; i++) {
        bplus_tree_delete(&tree, new_id(i, size));
    }

    end = clock();

    double delete_time = elapsed_time(start, end);
    *delete_result = delete_time;

    printf("B+ Tree:\n");
    printf("  Insert: %.6f sec\n", insert_time);
    printf("  Delete: %.6f sec\n", delete_time);

    bplus_tree_free(&tree);
}


int main(void) {
    srand(2026);

    // CSV 파일 생성 및 제목 행 작성
    FILE *csv = fopen("data/insert_delete.csv", "w");

    if (csv == NULL) {
        printf("CSV file creation failed\n");
        return 1;
    }

    fprintf(csv,
        "dataset_size,"
        "linear_insert,hash_insert,bplus_insert,"
        "linear_delete,hash_delete,bplus_delete\n"
    );

    fclose(csv);

    printf("====================================\n");
    printf(" Insert / Delete Benchmark\n");
    printf("====================================\n");

    printf("Operation count: %d\n", TEST_COUNT);
    printf("Benchmark rounds: %d\n", BENCHMARK_ROUNDS);

    for (int d = 0; d < DATASET_COUNT; d++) {
        int size = DATA_SIZES[d];

        int *data = generate_data(size);

        if (data == NULL) {
            printf("Dataset allocation failed\n");
            return 1;
        }

        // 5회 측정 결과를 누적할 변수
        double linear_insert_total = 0.0;
        double hash_insert_total = 0.0;
        double bplus_insert_total = 0.0;

        double linear_delete_total = 0.0;
        double hash_delete_total = 0.0;
        double bplus_delete_total = 0.0;

        printf("\n------------------------------------\n");
        printf("Dataset size: %d\n", size);
        printf("------------------------------------\n");

        // 5회 반복 측정
        for (int r = 0; r < BENCHMARK_ROUNDS; r++) {
            double linear_insert_time = 0.0;
            double hash_insert_time = 0.0;
            double bplus_insert_time = 0.0;

            double linear_delete_time = 0.0;
            double hash_delete_time = 0.0;
            double bplus_delete_time = 0.0;

            printf("\nRound %d / %d\n",
                r + 1, BENCHMARK_ROUNDS);

            run_linear_test(
                size,
                data,
                &linear_insert_time,
                &linear_delete_time
            );

            run_hash_test(
                size,
                data,
                &hash_insert_time,
                &hash_delete_time
            );

            run_bplus_test(
                size,
                data,
                &bplus_insert_time,
                &bplus_delete_time
            );

            linear_insert_total += linear_insert_time;
            hash_insert_total += hash_insert_time;
            bplus_insert_total += bplus_insert_time;

            linear_delete_total += linear_delete_time;
            hash_delete_total += hash_delete_time;
            bplus_delete_total += bplus_delete_time;
        }

        // 5회 측정 평균 계산
        double linear_insert_avg =
            linear_insert_total / BENCHMARK_ROUNDS;

        double hash_insert_avg =
            hash_insert_total / BENCHMARK_ROUNDS;

        double bplus_insert_avg =
            bplus_insert_total / BENCHMARK_ROUNDS;

        double linear_delete_avg =
            linear_delete_total / BENCHMARK_ROUNDS;

        double hash_delete_avg =
            hash_delete_total / BENCHMARK_ROUNDS;

        double bplus_delete_avg =
            bplus_delete_total / BENCHMARK_ROUNDS;

        printf("\n[Average Result]\n");
        printf("Linear Search:\n");
        printf("  Insert: %.9f sec\n", linear_insert_avg);
        printf("  Delete: %.9f sec\n", linear_delete_avg);

        printf("Hash Table:\n");
        printf("  Insert: %.9f sec\n", hash_insert_avg);
        printf("  Delete: %.9f sec\n", hash_delete_avg);

        printf("B+ Tree:\n");
        printf("  Insert: %.9f sec\n", bplus_insert_avg);
        printf("  Delete: %.9f sec\n", bplus_delete_avg);

        // 평균 결과를 CSV 파일에 저장
        csv = fopen("data/insert_delete.csv", "a");

        if (csv == NULL) {
            printf("CSV file write failed\n");
            free(data);
            return 1;
        }

        fprintf(csv,
            "%d,%.9f,%.9f,%.9f,%.9f,%.9f,%.9f\n",
            size,
            linear_insert_avg,
            hash_insert_avg,
            bplus_insert_avg,
            linear_delete_avg,
            hash_delete_avg,
            bplus_delete_avg
        );

        fclose(csv);
        free(data);
    }

    printf("\n====================================\n");
    printf("Benchmark completed.\n");
    printf("====================================\n");

    return 0;
}

