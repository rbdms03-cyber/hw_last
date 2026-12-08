
#include <stdlib.h>
#include <limits.h>
#include "hash_table.h"

#define LOAD_FACTOR_LIMIT 0.75

// 해시 함수
static int hash_function(int id, int capacity) {
    int index = id % capacity;

    if (index < 0) {
        index += capacity;
    }

    return index;
}

// 해시 테이블 크기 변경
static int hash_table_resize(HashTable *table, int new_capacity) {
    if (table == NULL || new_capacity <= 0) {
        return 0;
    }

    HashNode **new_buckets =
        calloc((size_t)new_capacity, sizeof(HashNode *));

    if (new_buckets == NULL) {
        return 0;
    }

    // 기존 노드를 새로운 버킷으로 이동
    for (int i = 0; i < table->capacity; i++) {
        HashNode *current = table->buckets[i];

        while (current != NULL) {
            HashNode *next = current->next;

            int index = hash_function(
                current->id, new_capacity
            );

            current->next = new_buckets[index];
            new_buckets[index] = current;

            current = next;
        }
    }

    free(table->buckets);

    table->buckets = new_buckets;
    table->capacity = new_capacity;

    return 1;
}

// 해시 테이블 초기화
int hash_table_init(HashTable *table, int capacity) {
    if (table == NULL || capacity <= 0) {
        return 0;
    }

    table->buckets =
        calloc((size_t)capacity, sizeof(HashNode *));

    if (table->buckets == NULL) {
        return 0;
    }

    table->capacity = capacity;
    table->size = 0;

    return 1;
}

// 카드 ID 검색
int hash_table_search(HashTable *table, int id) {
    if (table == NULL || table->buckets == NULL ||
        table->capacity <= 0) {
        return 0;
    }

    int index = hash_function(id, table->capacity);
    HashNode *current = table->buckets[index];

    while (current != NULL) {
        if (current->id == id) {
            return 1;
        }

        current = current->next;
    }

    return 0;
}

// 카드 ID 삽입
int hash_table_insert(HashTable *table, int id) {
    if (table == NULL || table->buckets == NULL ||
        table->capacity <= 0) {
        return 0;
    }

    // 중복 삽입 방지
    if (hash_table_search(table, id)) {
        return 0;
    }

    // 적재율이 0.75를 초과할 예정이면 확장
    double next_load =
        (double)(table->size + 1) / table->capacity;

    if (next_load > LOAD_FACTOR_LIMIT) {
        if (table->capacity > INT_MAX / 2) {
            return 0;
        }

        int new_capacity = table->capacity * 2;

        if (!hash_table_resize(table, new_capacity)) {
            return 0;
        }
    }

    int index = hash_function(id, table->capacity);

    HashNode *new_node = malloc(sizeof(HashNode));

    if (new_node == NULL) {
        return 0;
    }

    new_node->id = id;
    new_node->next = table->buckets[index];

    table->buckets[index] = new_node;
    table->size++;

    return 1;
}

// 카드 ID 삭제
int hash_table_delete(HashTable *table, int id) {
    if (table == NULL || table->buckets == NULL ||
        table->capacity <= 0) {
        return 0;
    }

    int index = hash_function(id, table->capacity);

    HashNode *current = table->buckets[index];
    HashNode *previous = NULL;

    while (current != NULL) {
        if (current->id == id) {
            if (previous == NULL) {
                table->buckets[index] = current->next;
            } else {
                previous->next = current->next;
            }

            free(current);
            table->size--;

            return 1;
        }

        previous = current;
        current = current->next;
    }

    return 0;
}

// 범위 검색
int hash_table_range_search(
    HashTable *table,
    int min_id,
    int max_id
) {
    if (table == NULL || table->buckets == NULL ||
        min_id > max_id) {
        return 0;
    }

    int count = 0;

    for (int i = 0; i < table->capacity; i++) {
        HashNode *current = table->buckets[i];

        while (current != NULL) {
            if (current->id >= min_id &&
                current->id <= max_id) {
                count++;
            }

            current = current->next;
        }
    }

    return count;
}

// 메모리 해제
void hash_table_free(HashTable *table) {
    if (table == NULL || table->buckets == NULL) {
        return;
    }

    for (int i = 0; i < table->capacity; i++) {
        HashNode *current = table->buckets[i];

        while (current != NULL) {
            HashNode *next = current->next;
            free(current);
            current = next;
        }
    }

    free(table->buckets);

    table->buckets = NULL;
    table->capacity = 0;
    table->size = 0;
}
