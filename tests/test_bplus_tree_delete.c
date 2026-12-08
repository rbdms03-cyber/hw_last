
#include <stdio.h>
#include "bplus_tree.h"

#define TEST_SIZE 1000

// 삭제 순서에 따른 테스트
static int run_delete_test(int mode) {
    BPlusTree tree;
    int removed[TEST_SIZE] = {0};

    bplus_tree_init(&tree);

    // 1,000개 삽입
    for (int i = 0; i < TEST_SIZE; i++) {
        if (!bplus_tree_insert(&tree, 10000000 + i)) {
            printf("Insert failed: %d\n", i);
            bplus_tree_free(&tree);
            return 0;
        }
    }

    // 다양한 순서로 삭제
    for (int step = 0; step < TEST_SIZE; step++) {
        int index;

        if (mode == 0) {
            index = step;                  // 오름차순
        } else if (mode == 1) {
            index = TEST_SIZE - 1 - step;  // 내림차순
        } else {
            // 양쪽 끝에서 번갈아 삭제
            index = (step % 2 == 0)
                ? step / 2
                : TEST_SIZE - 1 - step / 2;
        }

        int id = 10000000 + index;

        if (!bplus_tree_delete(&tree, id)) {
            printf("Delete failed: %d\n", id);
            bplus_tree_free(&tree);
            return 0;
        }

        removed[index] = 1;

        if (tree.size != TEST_SIZE - step - 1) {
            printf("Size error at step %d\n", step);
            bplus_tree_free(&tree);
            return 0;
        }

        // 25번 삭제할 때마다 검색과 범위 검색 검증
        if ((step + 1) % 25 == 0 ||
            step == TEST_SIZE - 1) {

            for (int j = 0; j < TEST_SIZE; j++) {
                int expected = !removed[j];
                int actual = bplus_tree_search(
                    &tree, 10000000 + j
                );

                if (actual != expected) {
                    printf("Search error: %d\n",
                           10000000 + j);
                    bplus_tree_free(&tree);
                    return 0;
                }
            }

            int expected_count = 0;

            for (int j = 200; j < 300; j++) {
                if (!removed[j]) {
                    expected_count++;
                }
            }

            int actual_count = bplus_tree_range_search(
                &tree, 10000200, 10000299
            );

            if (actual_count != expected_count) {
                printf("Range search error at step %d\n",
                       step);
                bplus_tree_free(&tree);
                return 0;
            }
        }
    }

    if (tree.size != 0 || tree.root != NULL) {
        printf("Empty tree test failed\n");
        bplus_tree_free(&tree);
        return 0;
    }

    bplus_tree_free(&tree);

    return 1;
}

int main(void) {
    printf("=== B+ Tree Delete Stress Test ===\n");

    const char *names[] = {
        "Ascending deletion",
        "Descending deletion",
        "Alternating deletion"
    };

    for (int mode = 0; mode < 3; mode++) {
        if (!run_delete_test(mode)) {
            printf("%s: FAILED\n", names[mode]);
            return 1;
        }

        printf("%s: PASSED\n", names[mode]);
    }

    printf("All deletion tests passed!\n");

    return 0;
}
