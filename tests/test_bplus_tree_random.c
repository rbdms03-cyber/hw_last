
#include <stdio.h>
#include <stdlib.h>
#include "bplus_tree.h"

#define TEST_SIZE 10000

static void shuffle(int arr[], int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);

        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main(void) {
    BPlusTree tree;

    int ids[TEST_SIZE];

    srand(2026);

    printf("=== B+ Tree Random Test ===\n");

    bplus_tree_init(&tree);

    // 테스트용 카드 ID 생성
    for (int i = 0; i < TEST_SIZE; i++) {
        ids[i] = 10000000 + i;
    }

    // 삽입 순서 무작위 변경
    shuffle(ids, TEST_SIZE);

    // 무작위 삽입
    int insert_success = 0;

    for (int i = 0; i < TEST_SIZE; i++) {
        if (bplus_tree_insert(&tree, ids[i])) {
            insert_success++;
        }
    }

    printf("Insert success: %d / %d\n",
           insert_success, TEST_SIZE);
    printf("Tree size after insert: %d\n", tree.size);

    // 전체 데이터 검색
    int search_success = 0;

    for (int i = 0; i < TEST_SIZE; i++) {
        if (bplus_tree_search(&tree, 10000000 + i)) {
            search_success++;
        }
    }

    printf("Search success: %d / %d\n",
           search_success, TEST_SIZE);

    // 존재하지 않는 ID 검색
    if (!bplus_tree_search(&tree, 99999999)) {
        printf("Unsuccessful search test passed\n");
    } else {
        printf("Unsuccessful search test failed\n");
    }

    // 중복 삽입 검사
    if (!bplus_tree_insert(&tree, 10000000)) {
        printf("Duplicate insert test passed\n");
    } else {
        printf("Duplicate insert test failed\n");
    }

    // 범위 검색
    int range_count = bplus_tree_range_search(
        &tree, 10002000, 10002099
    );

    printf("Range search count: %d\n", range_count);

    // 삭제 순서도 무작위로 변경
    shuffle(ids, TEST_SIZE);

    int delete_success = 0;

    for (int i = 0; i < TEST_SIZE; i++) {
        if (bplus_tree_delete(&tree, ids[i])) {
            delete_success++;
        }
    }

    printf("Delete success: %d / %d\n",
           delete_success, TEST_SIZE);
    printf("Final tree size: %d\n", tree.size);

    // 삭제 후 검색 검사
    int remaining_count = 0;

    for (int i = 0; i < TEST_SIZE; i++) {
        if (bplus_tree_search(&tree, 10000000 + i)) {
            remaining_count++;
        }
    }

    printf("Remaining searchable IDs: %d\n",
           remaining_count);

    // 메모리 해제
    bplus_tree_free(&tree);

    if (tree.root == NULL && tree.size == 0) {
        printf("Memory cleanup success\n");
    } else {
        printf("Memory cleanup failed\n");
    }

    return 0;
}
