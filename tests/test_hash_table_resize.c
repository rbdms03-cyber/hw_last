
#include <stdio.h>
#include "hash_table.h"

#define TEST_SIZE 10000

int main(void) {
    HashTable table;

    printf("=== Hash Table Resize Test ===\n");

    // 초기 버킷 17개로 생성
    if (!hash_table_init(&table, 17)) {
        printf("Initialization failed\n");
        return 1;
    }

    printf("Initial capacity: %d\n", table.capacity);

    // 10,000개 카드 ID 삽입
    int insert_success = 0;

    for (int i = 0; i < TEST_SIZE; i++) {
        int id = 10000000 + i;

        if (hash_table_insert(&table, id)) {
            insert_success++;
        }
    }

    printf("Insert success: %d / %d\n",
           insert_success, TEST_SIZE);

    printf("Final size: %d\n", table.size);
    printf("Final capacity: %d\n", table.capacity);

    // 적재율 확인
    double load_factor =
        (double)table.size / table.capacity;

    printf("Load factor: %.3f\n", load_factor);

    // 성공 검색
    if (hash_table_search(&table, 10005000)) {
        printf("Successful search test passed\n");
    } else {
        printf("Successful search test failed\n");
    }

    // 실패 검색
    if (!hash_table_search(&table, 99999999)) {
        printf("Unsuccessful search test passed\n");
    } else {
        printf("Unsuccessful search test failed\n");
    }

    // 중복 삽입
    if (!hash_table_insert(&table, 10005000)) {
        printf("Duplicate insert test passed\n");
    } else {
        printf("Duplicate insert test failed\n");
    }

    // 삭제
    if (hash_table_delete(&table, 10005000)) {
        printf("Delete test passed\n");
    } else {
        printf("Delete test failed\n");
    }

    // 삭제 후 검색
    if (!hash_table_search(&table, 10005000)) {
        printf("Deleted ID search test passed\n");
    } else {
        printf("Deleted ID search test failed\n");
    }

    // 범위 검색
    int count = hash_table_range_search(
        &table, 10000100, 10000199
    );

    printf("Range search count: %d\n", count);

    printf("Final size after deletion: %d\n", table.size);

    // 메모리 해제
    hash_table_free(&table);

    printf("Memory cleanup success\n");

    return 0;
}
