
#ifndef BPLUS_TREE_H
#define BPLUS_TREE_H

#define BPLUS_ORDER 32

// B+ 트리 노드 구조체
typedef struct BPlusNode {
    int is_leaf;
    int num_keys;

    int keys[BPLUS_ORDER];

    struct BPlusNode *children[BPLUS_ORDER + 1];

    struct BPlusNode *next;
} BPlusNode;

// B+ 트리 구조체
typedef struct {
    BPlusNode *root;
    int size;
} BPlusTree;

// B+ 트리 초기화
void bplus_tree_init(BPlusTree *tree);

// 특정 출입 카드 ID 검색
int bplus_tree_search(BPlusTree *tree, int id);

// 새로운 출입 카드 ID 삽입
int bplus_tree_insert(BPlusTree *tree, int id);

// 출입 카드 ID 삭제
int bplus_tree_delete(BPlusTree *tree, int id);

// 특정 범위의 출입 카드 ID 개수 확인
int bplus_tree_range_search(
    BPlusTree *tree,
    int min_id,
    int max_id
);

// B+ 트리 메모리 해제
void bplus_tree_free(BPlusTree *tree);

#endif
