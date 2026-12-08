
#include <stdio.h>
#include "linear_search.h"

// 배열에서 특정 출입 카드 ID 탐색
int linear_search(const int arr[], int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i;
        }
    }

    return -1;
}

// 새로운 출입 카드 ID 추가
int linear_insert(int arr[], int *size, int capacity, int id) {
    if (*size >= capacity) {
        return 0;
    }

    // 중복 ID 확인
    if (linear_search(arr, *size, id) != -1) {
        return 0;
    }

    arr[*size] = id;
    (*size)++;

    return 1;
}

// 출입 카드 ID 삭제
int linear_delete(int arr[], int *size, int id) {
    int index = linear_search(arr, *size, id);

    if (index == -1) {
        return 0;
    }

    // 삭제된 위치 이후의 원소들을 한 칸씩 이동
    for (int i = index; i < *size - 1; i++) {
        arr[i] = arr[i + 1];
    }

    (*size)--;

    return 1;
}

// 특정 범위에 속하는 ID 개수 확인
int linear_range_search(
    const int arr[],
    int size,
    int min_id,
    int max_id
) {
    int count = 0;

    for (int i = 0; i < size; i++) {
        if (arr[i] >= min_id && arr[i] <= max_id) {
            count++;
        }
    }

    return count;
}

