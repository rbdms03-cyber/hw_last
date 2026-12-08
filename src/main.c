
#include <stdio.h>
#include "linear_search.h"

int main(void) {
    int cards[11] = {
        10482731, 20563842, 30917452,
        41258361, 52819473, 63172845,
        74519382, 85620419, 92736105,
        13847290
    };

    int size = 10;
    int target = 52819473;

    printf("=== Linear Search Test ===\n");

    // 검색 테스트
    int index = linear_search(cards, size, target);

    if (index != -1) {
        printf("Search success: ID %d found at index %d\n",
               target, index);
    } else {
        printf("Search failed: ID %d not found\n", target);
    }

    // 존재하지 않는 ID 검색
    target = 11111111;
    index = linear_search(cards, size, target);

    if (index == -1) {
        printf("Unsuccessful search test passed\n");
    }

    // 삽입 테스트
printf("Before insert: size = %d\n", size);

int insert_result = linear_insert(cards, &size, 11, 77777777);

printf("Insert result: %d\n", insert_result);
printf("After insert: size = %d\n", size);

if (insert_result) {
    printf("Insert success: 77777777\n");
} else {
    printf("Insert failed\n");
}


    // 삭제 테스트
    if (linear_delete(cards, &size, 10482731)) {
        printf("Delete success: 10482731\n");
    }

    // 범위 검색 테스트
    int count = linear_range_search(
        cards, size, 20000000, 60000000
    );

    printf("Range search count: %d\n", count);

    return 0;
}

