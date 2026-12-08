
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "linear_search.h"
#include "hash_table.h"
#include "bplus_tree.h"

#define MIN_CARD_ID 10000000
#define DATASET_COUNT 4
#define RANGE_COUNT 100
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
        data[i] = MIN_CARD_ID + i;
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

    volatile long long checksum = 0;

    clock_t start, end;

    // Linear Search 범위 검색
    start = clock();

    for (int i = 0; i < RANGE_REPEATS; i++) {
        checksum += linear_range_search(
            linear_data, size, range_start, range_end
        );
    }

    end = clock();

    double linear_time = elapsed_time(start, end);

    // Hash Table 범위 검색
    start = clock();

    for (int i = 0; i < RANGE_REPEATS; i++) {
        checksum += hash_table_range_search(
            &hash_table, range_start, range_end
        );
    }

    end = clock();

    double hash_time = elapsed_time(start, end);

    // B+ Tree 범위 검색
    start = clock();

    for (int i = 0; i < RANGE_REPEATS; i++) {
        checksum += bplus_tree_range_search(
            &bplus_tree, range_start, range_end
        );
    }

    end = clock();

    double bplus_time = elapsed_time(start, end);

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

    printf("[Range Search] (%d repetitions)\n", RANGE_REPEATS);
    printf("Linear Search: %.6f sec\n", linear_time);
    printf("Hash Table:    %.6f sec\n", hash_time);
    printf("B+ Tree:       %.6f sec\n", bplus_time);

    printf("\n[Estimated Memory Usage]\n");
    printf("Linear Search: %zu bytes\n", linear_memory);
    printf("Hash Table:    %zu bytes\n", hash_memory);
    printf("B+ Tree:       %zu bytes\n", bplus_memory);
    printf("B+ Tree nodes: %zu\n", bplus_node_count);

    printf("Range checksum: %lld\n", checksum);

    bplus_tree_free(&bplus_tree);
    hash_table_free(&hash_table);
    free(linear_data);
}

int main(void) {
    srand(2026);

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
