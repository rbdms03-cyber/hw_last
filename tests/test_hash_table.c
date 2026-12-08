
#include <stdio.h>
#include "hash_table.h"

int main(void) {
    int cards[10] = {
        10482731, 20563842, 30917452,
        41258361, 52819473, 63172845,
        74519382, 85620419, 92736105,
        13847290
    };

    HashTable table;

    printf("=== Hash Table Test ===\n");

    // 해시 테이블 초기화
    if (!hash_table_init(&table, 17)) {
        printf("Hash table initialization failed\n");
        return 1;
    }

    // 초기 카드 ID 삽입
    for (int i = 0; i < 10; i++) {
        if (!hash_table_insert(&table, cards[i])) {
            printf("Initial insert failed: %d\n", cards[i]);
            hash_table_free(&table);
            return 1;
        }
    }

    printf("Initial insert success: %d IDs\n", table.size);

    // 검색 테스트
    int target = 52819473;

    if (hash_table_search(&table, target)) {
        printf("Search success: ID %d found\n", target);
    } else {
        printf("Search failed: ID %d\n", target);
    }

    // 존재하지 않는 ID 검색
    target = 11111111;

    if (!hash_table_search(&table, target)) {
        printf("Unsuccessful search test passed\n");
    }

    // 삽입 테스트
    if (hash_table_insert(&table, 77777777)) {
        printf("Insert success: 77777777\n");
    } else {
        printf("Insert failed\n");
    }

    // 삭제 테스트
    if (hash_table_delete(&table, 10482731)) {
        printf("Delete success: 10482731\n");
    } else {
        printf("Delete failed\n");
    }

    // 범위 검색 테스트
    int count = hash_table_range_search(
        &table, 20000000, 60000000
    );

    printf("Range search count: %d\n", count);

    printf("Final table size: %d\n", table.size);

    // 메모리 해제
    hash_table_free(&table);

    printf("Memory cleanup success\n");

    return 0;
}
