
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "linear_search.h"
#include "hash_table.h"
#include "bplus_tree.h"

#define MIN_CARD_ID 10000000
#define DATASET_COUNT 4
#define RANGE_COUNT 200  // ID 구간 폭 200 = 저장 키 100개
#define RANGE_REPEATS 100
#define BENCHMARK_ROUNDS 5

const int DATA_SIZES[DATASET_COUNT] = {
    1000,
    10000,
    100000,
    1000000
};

// B+ Tree의 전체 노드 개수 계산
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

void run_benchmark(int size, int *data) {
    int *linear_data = malloc(sizeof(int) * size);

    if (linear_data == NULL) {
        printf("Linear allocation failed\n");
        return;
    }

    for (int i = 0; i < size; i++) {
        linear_data[i] = data[i];
    }

    HashTable hash_table;

    if (!hash_table_init(&hash_table, 17)) {
        printf("Hash Table initialization failed\n");
        free(linear_data);
        return;
    }

    for (int i = 0; i < size; i++) {
        if (!hash_table_insert(&hash_table, data[i])) {
            printf("Hash Table insertion failed\n");
            hash_table_free(&hash_table);
            free(linear_data);
            return;
        }
    }

    BPlusTree bplus_tree;
    bplus_tree_init(&bplus_tree);

    for (int i = 0; i < size; i++) {
        if (!bplus_tree_insert(&bplus_tree, data[i])) {
            printf("B+ Tree insertion failed\n");
            bplus_tree_free(&bplus_tree);
            hash_table_free(&hash_table);
            free(linear_data);
            return;
        }
    }

    int range_start = MIN_CARD_ID + size / 2;
    int range_end = range_start + RANGE_COUNT - 1;


    double linear_total = 0.0;
    double hash_total = 0.0;
    double bplus_total = 0.0;

    volatile long long checksum = 0;

    clock_t start, end;

    // 5회 반복 측정
    for (int round = 0; round < BENCHMARK_ROUNDS; round++) {

        // Linear Search 범위 검색
        start = clock();

        for (int i = 0; i < RANGE_REPEATS; i++) {
            checksum += linear_range_search(
                linear_data, size, range_start, range_end
            );
        }

        end = clock();
        linear_total += elapsed_time(start, end);

        // Hash Table 범위 검색
        start = clock();

        for (int i = 0; i < RANGE_REPEATS; i++) {
            checksum += hash_table_range_search(
                &hash_table, range_start, range_end
            );
        }

        end = clock();
        hash_total += elapsed_time(start, end);

        // B+ Tree 범위 검색
        start = clock();

        for (int i = 0; i < RANGE_REPEATS; i++) {
            checksum += bplus_tree_range_search(
                &bplus_tree, range_start, range_end
            );
        }

        end = clock();
        bplus_total += elapsed_time(start, end);
    }

    // 5회 측정 평균 계산
    double linear_time = linear_total / BENCHMARK_ROUNDS;
    double hash_time = hash_total / BENCHMARK_ROUNDS;
    double bplus_time = bplus_total / BENCHMARK_ROUNDS;



    // 메모리 사용량 추정
    // Linear Search: 배열에 저장된 ID
    size_t linear_memory = sizeof(int) * (size_t)size;

    // Hash Table: 버킷 배열 + 노드
    size_t hash_memory =
        sizeof(HashNode *) * (size_t)hash_table.capacity
        + sizeof(HashNode) * (size_t)hash_table.size;

    // B+ Tree: 노드 단위 할당 크기 * 노드 수
    // 실제 노드 개수는 트리 구조를 순회하여 계산
    // 아래 함수에서 계산
    size_t bplus_node_count =
    count_bplus_nodes(bplus_tree.root);

size_t bplus_memory =
    sizeof(BPlusNode) * bplus_node_count;

    printf("\n------------------------------------\n");
    printf("Dataset size: %d\n", size);
    printf("------------------------------------\n");

    printf("[Range Search] (%d rounds, %d repetitions each)\n",
       BENCHMARK_ROUNDS, RANGE_REPEATS);
    printf("Average execution time:\n");
    printf("Linear Search: %.6f sec\n", linear_time);
    printf("Hash Table:    %.6f sec\n", hash_time);
    printf("B+ Tree:       %.6f sec\n", bplus_time);

    printf("\n[Estimated Memory Usage]\n");
    printf("Linear Search: %zu bytes\n", linear_memory);
    printf("Hash Table:    %zu bytes\n", hash_memory);
    printf("B+ Tree:       %zu bytes\n", bplus_memory);
    printf("B+ Tree nodes: %zu\n", bplus_node_count);

    // 측정 결과를 CSV 파일에 추가
    FILE *csv = fopen("data/range_memory.csv", "a");

    if (csv == NULL) {
        printf("CSV file write failed\n");
    } else {
        fprintf(csv,
            "%d,%.9f,%.9f,%.9f,%zu,%zu,%zu,%zu\n",
            size,
            linear_time,
            hash_time,
            bplus_time,
            linear_memory,
            hash_memory,
            bplus_memory,
            bplus_node_count
        );

        fclose(csv);
    }

    printf("Range checksum: %lld\n", checksum);

    bplus_tree_free(&bplus_tree);
    hash_table_free(&hash_table);
    free(linear_data);
}

int main(void) {
    srand(2026);
        FILE *csv = fopen("data/range_memory.csv", "w");

    if (csv == NULL) {
        printf("CSV file creation failed\n");
        return 1;
    }

    fprintf(csv,
        "dataset_size,linear_range,hash_range,bplus_range,"
        "linear_memory,hash_memory,bplus_memory,bplus_nodes\n"
    );

    fclose(csv);

    printf("====================================\n");
    printf(" Range Search / Memory Benchmark\n");
    printf("====================================\n");

    printf("Range size: %d\n", RANGE_COUNT);
    printf("Range repetitions: %d\n", RANGE_REPEATS);

    for (int i = 0; i < DATASET_COUNT; i++) {
        int size = DATA_SIZES[i];

        int *data = generate_data(size);

        if (data == NULL) {
            printf("Dataset allocation failed\n");
            return 1;
        }

        run_benchmark(size, data);

        free(data);
    }

    printf("\n====================================\n");
    printf("Benchmark completed.\n");
    printf("====================================\n");

    return 0;
}
