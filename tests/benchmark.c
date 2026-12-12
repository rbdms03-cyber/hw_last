
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "linear_search.h"
#include "hash_table.h"
#include "bplus_tree.h"

#define MIN_CARD_ID 10000000
#define MISS_CARD_ID 20000000

#define DATASET_COUNT 4
#define SEARCH_COUNT 100
#define BENCHMARK_ROUNDS 5

const int DATA_SIZES[DATASET_COUNT] = {
    1000,
    10000,
    100000,
    1000000
};

// 배열 무작위 섞기
void shuffle(int arr[], int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);

        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

// 실행 시간 계산
double get_elapsed_time(clock_t start, clock_t end) {
    return (double)(end - start) / CLOCKS_PER_SEC;
}

// 실험 데이터 생성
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

// 검색 성능 측정

void benchmark_search(
    int size,
    int data[],
    int success_queries[],
    int failure_queries[]
) {
    HashTable hash_table;
    BPlusTree bplus_tree;

    int *linear_data = malloc(sizeof(int) * size);

    if (linear_data == NULL) {
        printf("Linear data allocation failed\n");
        return;
    }

    // Linear Search용 배열 복사
    for (int i = 0; i < size; i++) {
        linear_data[i] = data[i];
    }

    // Hash Table 생성 및 데이터 삽입
    if (!hash_table_init(&hash_table, 17)) {
        printf("Hash Table initialization failed\n");
        free(linear_data);
        return;
    }

    int hash_insert_success = 0;

    for (int i = 0; i < size; i++) {
        if (hash_table_insert(&hash_table, data[i])) {
            hash_insert_success++;
        }
    }

    if (hash_insert_success != size) {
        printf("Hash Table insertion failed\n");
        hash_table_free(&hash_table);
        free(linear_data);
        return;
    }

    // B+ Tree 생성 및 데이터 삽입
    bplus_tree_init(&bplus_tree);

    int bplus_insert_success = 0;

    for (int i = 0; i < size; i++) {
        if (bplus_tree_insert(&bplus_tree, data[i])) {
            bplus_insert_success++;
        }
    }

    if (bplus_insert_success != size) {
        printf("B+ Tree insertion failed\n");
        bplus_tree_free(&bplus_tree);
        hash_table_free(&hash_table);
        free(linear_data);
        return;
    }

    printf("\n------------------------------------\n");
    printf("Dataset size: %d\n", size);
    printf("------------------------------------\n");

    double linear_success_total = 0;
    double hash_success_total = 0;
    double bplus_success_total = 0;

    double linear_failure_total = 0;
    double hash_failure_total = 0;
    double bplus_failure_total = 0;

    volatile long long checksum = 0;

    for (int round = 0; round < BENCHMARK_ROUNDS; round++) {
        printf("\nRound %d / %d\n",
            round + 1, BENCHMARK_ROUNDS);

        clock_t start, end;
        double elapsed;

        // 1. Linear Search 성공 검색
        start = clock();

        for (int i = 0; i < SEARCH_COUNT; i++) {
            checksum += (
                linear_search(
                    linear_data, size, success_queries[i]
                ) >= 0
            );
        }

        end = clock();
        elapsed = get_elapsed_time(start, end);
        linear_success_total += elapsed;

        // 2. Hash Table 성공 검색
        start = clock();

        for (int i = 0; i < SEARCH_COUNT; i++) {
            checksum += (
                hash_table_search(
                    &hash_table, success_queries[i]
                ) >= 0
            );
        }

        end = clock();
        elapsed = get_elapsed_time(start, end);
        hash_success_total += elapsed;

        // 3. B+ Tree 성공 검색
        start = clock();

        for (int i = 0; i < SEARCH_COUNT; i++) {
            checksum += (
                bplus_tree_search(
                    &bplus_tree, success_queries[i]
                ) >= 0
            );
        }

        end = clock();
        elapsed = get_elapsed_time(start, end);
        bplus_success_total += elapsed;

        // 4. Linear Search 실패 검색
        start = clock();

        for (int i = 0; i < SEARCH_COUNT; i++) {
            checksum += (
                linear_search(
                    linear_data, size, failure_queries[i]
                ) >= 0
            );
        }

        end = clock();
        elapsed = get_elapsed_time(start, end);
        linear_failure_total += elapsed;

        // 5. Hash Table 실패 검색
        start = clock();

        for (int i = 0; i < SEARCH_COUNT; i++) {
            checksum += (
                hash_table_search(
                    &hash_table, failure_queries[i]
                ) >= 0
            );
        }

        end = clock();
        elapsed = get_elapsed_time(start, end);
        hash_failure_total += elapsed;

        // 6. B+ Tree 실패 검색
        start = clock();

        for (int i = 0; i < SEARCH_COUNT; i++) {
            checksum += (
                bplus_tree_search(
                    &bplus_tree, failure_queries[i]
                ) >= 0
            );
        }

        end = clock();
        elapsed = get_elapsed_time(start, end);
        bplus_failure_total += elapsed;
    }

    // 5회 측정 평균 계산
    double linear_success_time =
        linear_success_total / BENCHMARK_ROUNDS;
    double hash_success_time =
        hash_success_total / BENCHMARK_ROUNDS;
    double bplus_success_time =
        bplus_success_total / BENCHMARK_ROUNDS;

    double linear_failure_time =
        linear_failure_total / BENCHMARK_ROUNDS;
    double hash_failure_time =
        hash_failure_total / BENCHMARK_ROUNDS;
    double bplus_failure_time =
        bplus_failure_total / BENCHMARK_ROUNDS;

    printf("\n[Average Successful Search] (%d queries, %d rounds)\n",
        SEARCH_COUNT, BENCHMARK_ROUNDS);
    printf("Linear Search: %.9f sec\n", linear_success_time);
    printf("Hash Table:    %.9f sec\n", hash_success_time);
    printf("B+ Tree:       %.9f sec\n", bplus_success_time);

    printf("\n[Average Unsuccessful Search] (%d queries, %d rounds)\n",
        SEARCH_COUNT, BENCHMARK_ROUNDS);
    printf("Linear Search: %.9f sec\n", linear_failure_time);
    printf("Hash Table:    %.9f sec\n", hash_failure_time);
    printf("B+ Tree:       %.9f sec\n", bplus_failure_time);

    // 평균 측정 결과를 CSV 파일에 저장
    FILE *csv = fopen("data/search.csv", "a");

    if (csv == NULL) {
        printf("CSV file write failed\n");
    } else {
        fprintf(csv,
            "%d,%.9f,%.9f,%.9f,%.9f,%.9f,%.9f\n",
            size,
            linear_success_time,
            hash_success_time,
            bplus_success_time,
            linear_failure_time,
            hash_failure_time,
            bplus_failure_time
        );

        fclose(csv);
    }

    printf("\nChecksum: %lld\n", checksum);

    // 메모리 해제
    bplus_tree_free(&bplus_tree);
    hash_table_free(&hash_table);
    free(linear_data);
}



int main(void) {
    srand(2026);

        // CSV 파일 생성 및 제목 행 작성
    FILE *csv = fopen("data/search.csv", "w");

    if (csv == NULL) {
        printf("CSV file creation failed\n");
        return 1;
    }

    fprintf(csv,
        "dataset_size,"
        "linear_success,hash_success,bplus_success,"
        "linear_failure,hash_failure,bplus_failure\n"
    );

    fclose(csv);

    printf("====================================\n");
    printf("   Search Algorithm Benchmark\n");
    printf("====================================\n");

    printf("Random seed: 2026\n");
    printf("Search count: %d\n", SEARCH_COUNT);

    for (int d = 0; d < DATASET_COUNT; d++) {
        int size = DATA_SIZES[d];

        int *data = generate_data(size);
        int *success_queries =
            malloc(sizeof(int) * SEARCH_COUNT);
        int *failure_queries =
            malloc(sizeof(int) * SEARCH_COUNT);

        if (data == NULL ||
            success_queries == NULL ||
            failure_queries == NULL) {
            printf("Memory allocation failed\n");

            free(data);
            free(success_queries);
            free(failure_queries);

            return 1;
        }

        // 모든 알고리즘이 사용할 동일한 검색 대상 생성
        for (int i = 0; i < SEARCH_COUNT; i++) {
            success_queries[i] =
                data[rand() % size];

            // 실패 쿼리: 키 범위 안의 홀수 오프셋(저장되지 않은 값)
            failure_queries[i] =
                MIN_CARD_ID + 2 * (rand() % size) + 1;
        }

        benchmark_search(
            size,
            data,
            success_queries,
            failure_queries
        );

        free(data);
        free(success_queries);
        free(failure_queries);
    }

    printf("\n====================================\n");
    printf("Benchmark completed.\n");
    printf("====================================\n");

    return 0;
}
