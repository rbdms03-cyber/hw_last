
#include <stdio.h>
#include "bplus_tree.h"

int main(void) {
    BPlusTree tree;

    printf("=== B+ Tree Test ===\n");

    // 트리 초기화
    bplus_tree_init(&tree);

    // 1,000개의 카드 ID 삽입
    int insert_success = 0;

    for (int i = 0; i < 1000; i++) {
        int id = 10000000 + i;

        if (bplus_tree_insert(&tree, id)) {
            insert_success++;
        }
    }

    printf("Insert success: %d / 1000\n", insert_success);
    printf("Tree size: %d\n", tree.size);

    // 검색 테스트
    int target = 10000500;

    if (bplus_tree_search(&tree, target)) {
        printf("Search success: ID %d found\n", target);
    } else {
        printf("Search failed: ID %d\n", target);
    }

    // 존재하지 않는 ID 검색
    target = 99999999;

    if (!bplus_tree_search(&tree, target)) {
        printf("Unsuccessful search test passed\n");
    } else {
        printf("Unsuccessful search test failed\n");
    }

    // 중복 삽입 테스트
    if (!bplus_tree_insert(&tree, 10000500)) {
        printf("Duplicate insert test passed\n");
    } else {
        printf("Duplicate insert test failed\n");
    }

    // 삭제 테스트
    if (bplus_tree_delete(&tree, 10000500)) {
        printf("Delete success: 10000500\n");
    } else {
        printf("Delete failed: 10000500\n");
    }

    // 삭제된 ID 재검색
    if (!bplus_tree_search(&tree, 10000500)) {
        printf("Deleted ID search test passed\n");
    } else {
        printf("Deleted ID search test failed\n");
    }

    // 범위 검색 테스트
    int count = bplus_tree_range_search(
        &tree, 10000100, 10000199
    );

    printf("Range search count: %d\n", count);

    // 최종 크기 확인
    printf("Final tree size: %d\n", tree.size);

    // 메모리 해제
    bplus_tree_free(&tree);

    printf("Memory cleanup success\n");

    return 0;
}
