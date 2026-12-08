
#ifndef LINEAR_SEARCH_H
#define LINEAR_SEARCH_H

// 배열에서 특정 출입 카드 ID를 탐색
int linear_search(const int arr[], int size, int target);

// 배열에 새로운 출입 카드 ID 추가
int linear_insert(int arr[], int *size, int capacity, int id);

// 배열에서 출입 카드 ID 삭제
int linear_delete(int arr[], int *size, int id);

// 특정 범위의 출입 카드 ID 개수 확인
int linear_range_search(const int arr[], int size, int min_id, int max_id);

#endif
