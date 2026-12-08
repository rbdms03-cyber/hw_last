
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

// 해시 테이블 노드 구조체
typedef struct HashNode {
    int id;
    struct HashNode *next;
} HashNode;

// 해시 테이블 구조체
typedef struct {
    HashNode **buckets;
    int capacity;
    int size;
} HashTable;

// 해시 테이블 초기화
int hash_table_init(HashTable *table, int capacity);

// 특정 출입 카드 ID 검색
int hash_table_search(HashTable *table, int id);

// 새로운 출입 카드 ID 삽입
int hash_table_insert(HashTable *table, int id);

// 출입 카드 ID 삭제
int hash_table_delete(HashTable *table, int id);

// 특정 범위의 출입 카드 ID 개수 확인
int hash_table_range_search(
    HashTable *table,
    int min_id,
    int max_id
);

// 해시 테이블 메모리 해제
void hash_table_free(HashTable *table);

#endif
