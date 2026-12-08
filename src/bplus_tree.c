
#include <stdlib.h>
#include "bplus_tree.h"

#define MAX_KEYS (BPLUS_ORDER - 1)
#define MIN_LEAF_KEYS (BPLUS_ORDER / 2)
#define MIN_INTERNAL_KEYS ((BPLUS_ORDER / 2) - 1)

// 새 노드 생성
static BPlusNode *create_node(int is_leaf) {
    BPlusNode *node = calloc(1, sizeof(BPlusNode));

    if (node != NULL) {
        node->is_leaf = is_leaf;
    }

    return node;
}

// 트리 초기화
void bplus_tree_init(BPlusTree *tree) {
    if (tree != NULL) {
        tree->root = NULL;
        tree->size = 0;
    }
}

// 서브트리에서 가장 작은 키 찾기
static int get_min_key(BPlusNode *node) {
    while (node != NULL && !node->is_leaf) {
        node = node->children[0];
    }

    return node->keys[0];
}

// 내부 노드의 구분 키 갱신
static void update_keys(BPlusNode *node) {
    if (node == NULL || node->is_leaf) {
        return;
    }

    for (int i = 0; i < node->num_keys; i++) {
        node->keys[i] = get_min_key(node->children[i + 1]);
    }
}

// 자식 노드 위치 찾기
static int find_child_index(BPlusNode *node, int id) {
    int i = 0;

    while (i < node->num_keys && id >= node->keys[i]) {
        i++;
    }

    return i;
}

// 검색
int bplus_tree_search(BPlusTree *tree, int id) {
    if (tree == NULL || tree->root == NULL) {
        return 0;
    }

    BPlusNode *node = tree->root;

    while (!node->is_leaf) {
        node = node->children[find_child_index(node, id)];
    }

    for (int i = 0; i < node->num_keys; i++) {
        if (node->keys[i] == id) {
            return 1;
        }
    }

    return 0;
}

// 리프 노드에 키 삽입
static void insert_leaf_key(BPlusNode *node, int id) {
    int i = node->num_keys;

    while (i > 0 && node->keys[i - 1] > id) {
        node->keys[i] = node->keys[i - 1];
        i--;
    }

    node->keys[i] = id;
    node->num_keys++;
}

typedef struct {
    int split;
    int separator;
    BPlusNode *right;
} InsertResult;

// 재귀적 삽입
static InsertResult insert_recursive(BPlusNode *node, int id) {
    InsertResult result = {0, 0, NULL};

    // 리프 노드
    if (node->is_leaf) {
        insert_leaf_key(node, id);

        if (node->num_keys <= MAX_KEYS) {
            return result;
        }

        BPlusNode *right = create_node(1);

        if (right == NULL) {
            return result;
        }

        int left_count = node->num_keys / 2;

        right->num_keys = node->num_keys - left_count;

        for (int i = 0; i < right->num_keys; i++) {
            right->keys[i] = node->keys[left_count + i];
        }

        node->num_keys = left_count;

        right->next = node->next;
        node->next = right;

        result.split = 1;
        result.separator = right->keys[0];
        result.right = right;

        return result;
    }

    // 내부 노드
    int index = find_child_index(node, id);

    InsertResult child_result =
        insert_recursive(node->children[index], id);

    if (child_result.split) {
        int child_count = node->num_keys + 1;

        for (int i = child_count; i > index + 1; i--) {
            node->children[i] = node->children[i - 1];
        }

        node->children[index + 1] = child_result.right;
        node->num_keys++;
    }

    update_keys(node);

    if (node->num_keys <= MAX_KEYS) {
        return result;
    }

    // 내부 노드 분할
    BPlusNode *right = create_node(0);

    if (right == NULL) {
        return result;
    }

    int total_children = node->num_keys + 1;
    int left_children = total_children / 2;
    int right_children = total_children - left_children;

    for (int i = 0; i < right_children; i++) {
        right->children[i] =
            node->children[left_children + i];
    }

    right->num_keys = right_children - 1;

    for (int i = left_children; i < total_children; i++) {
        node->children[i] = NULL;
    }

    node->num_keys = left_children - 1;

    update_keys(node);
    update_keys(right);

    result.split = 1;
    result.separator = get_min_key(right);
    result.right = right;

    return result;
}

// 삽입
int bplus_tree_insert(BPlusTree *tree, int id) {
    if (tree == NULL || bplus_tree_search(tree, id)) {
        return 0;
    }

    // 빈 트리
    if (tree->root == NULL) {
        BPlusNode *root = create_node(1);

        if (root == NULL) {
            return 0;
        }

        root->keys[0] = id;
        root->num_keys = 1;

        tree->root = root;
        tree->size = 1;

        return 1;
    }

    InsertResult result = insert_recursive(tree->root, id);

    // 분할이 발생하면 새 루트 생성
    if (result.split) {
        BPlusNode *new_root = create_node(0);

        if (new_root == NULL) {
            return 0;
        }

        new_root->children[0] = tree->root;
        new_root->children[1] = result.right;
        new_root->num_keys = 1;

        update_keys(new_root);

        tree->root = new_root;
    } else if (!bplus_tree_search(tree, id)) {
        return 0;
    }

    tree->size++;

    return 1;
}

// 리프 노드에서 키 삭제
static int delete_leaf_key(BPlusNode *node, int id) {
    int index = 0;

    while (index < node->num_keys &&
           node->keys[index] < id) {
        index++;
    }

    if (index == node->num_keys ||
        node->keys[index] != id) {
        return 0;
    }

    for (int i = index; i < node->num_keys - 1; i++) {
        node->keys[i] = node->keys[i + 1];
    }

    node->num_keys--;

    return 1;
}

// 부모에서 자식 포인터 제거
static void remove_child(BPlusNode *parent, int index) {
    int child_count = parent->num_keys + 1;

    for (int i = index; i < child_count - 1; i++) {
        parent->children[i] = parent->children[i + 1];
    }

    parent->children[child_count - 1] = NULL;
    parent->num_keys--;
}

// 부족한 자식 노드 재분배 또는 병합
static void rebalance_child(BPlusNode *parent, int index) {
    BPlusNode *child = parent->children[index];

    BPlusNode *left =
        index > 0 ? parent->children[index - 1] : NULL;

    BPlusNode *right =
        index < parent->num_keys
        ? parent->children[index + 1] : NULL;

    // 리프 노드 처리
    if (child->is_leaf) {

        // 왼쪽 형제에서 키 빌리기
        if (left && left->num_keys > MIN_LEAF_KEYS) {
            for (int i = child->num_keys; i > 0; i--) {
                child->keys[i] = child->keys[i - 1];
            }

            child->keys[0] = left->keys[left->num_keys - 1];

            left->num_keys--;
            child->num_keys++;

            return;
        }

        // 오른쪽 형제에서 키 빌리기
        if (right && right->num_keys > MIN_LEAF_KEYS) {
            child->keys[child->num_keys++] = right->keys[0];

            for (int i = 0; i < right->num_keys - 1; i++) {
                right->keys[i] = right->keys[i + 1];
            }

            right->num_keys--;

            return;
        }

        // 왼쪽 형제와 병합
        if (left) {
            for (int i = 0; i < child->num_keys; i++) {
                left->keys[left->num_keys + i] =
                    child->keys[i];
            }

            left->num_keys += child->num_keys;
            left->next = child->next;

            free(child);
            remove_child(parent, index);
        }

        // 오른쪽 형제와 병합
        else if (right) {
            for (int i = 0; i < right->num_keys; i++) {
                child->keys[child->num_keys + i] =
                    right->keys[i];
            }

            child->num_keys += right->num_keys;
            child->next = right->next;

            free(right);
            remove_child(parent, index + 1);
        }

        return;
    }

    // 내부 노드 처리
    int child_children = child->num_keys + 1;

    // 왼쪽 형제에서 자식 포인터 빌리기
    if (left && left->num_keys + 1 > BPLUS_ORDER / 2) {
        for (int i = child_children; i > 0; i--) {
            child->children[i] = child->children[i - 1];
        }

        child->children[0] = left->children[left->num_keys];
        left->children[left->num_keys] = NULL;

        left->num_keys--;
        child->num_keys++;

        update_keys(left);
        update_keys(child);

        return;
    }

    // 오른쪽 형제에서 자식 포인터 빌리기
    if (right && right->num_keys + 1 > BPLUS_ORDER / 2) {
        child->children[child_children] = right->children[0];
        child->num_keys++;

        int right_children = right->num_keys + 1;

        for (int i = 0; i < right_children - 1; i++) {
            right->children[i] = right->children[i + 1];
        }

        right->children[right_children - 1] = NULL;
        right->num_keys--;

        update_keys(child);
        update_keys(right);

        return;
    }

    // 왼쪽 형제와 병합
    if (left) {
        int left_children = left->num_keys + 1;

        for (int i = 0; i < child_children; i++) {
            left->children[left_children + i] =
                child->children[i];
        }

        left->num_keys =
            left_children + child_children - 1;

        update_keys(left);

        free(child);
        remove_child(parent, index);
    }

    // 오른쪽 형제와 병합
    else if (right) {
        int right_children = right->num_keys + 1;

        for (int i = 0; i < right_children; i++) {
            child->children[child_children + i] =
                right->children[i];
        }

        child->num_keys =
            child_children + right_children - 1;

        update_keys(child);

        free(right);
        remove_child(parent, index + 1);
    }
}

// 재귀적 삭제
static int delete_recursive(BPlusNode *node, int id) {
    if (node->is_leaf) {
        return delete_leaf_key(node, id);
    }

    int index = find_child_index(node, id);
    BPlusNode *child = node->children[index];

    int deleted = delete_recursive(child, id);

    if (!deleted) {
        return 0;
    }

    int underflow;

    if (child->is_leaf) {
        underflow = child->num_keys < MIN_LEAF_KEYS;
    } else {
        underflow = child->num_keys < MIN_INTERNAL_KEYS;
    }

    if (underflow) {
        rebalance_child(node, index);
    }

    update_keys(node);

    return 1;
}

// 삭제
int bplus_tree_delete(BPlusTree *tree, int id) {
    if (tree == NULL || tree->root == NULL ||
        !bplus_tree_search(tree, id)) {
        return 0;
    }

    if (!delete_recursive(tree->root, id)) {
        return 0;
    }

    tree->size--;

    // 루트 축소
    if (!tree->root->is_leaf &&
        tree->root->num_keys == 0) {
        BPlusNode *old_root = tree->root;

        tree->root = old_root->children[0];

        free(old_root);
    }

    // 빈 리프 루트 제거
    if (tree->root != NULL &&
        tree->root->is_leaf &&
        tree->root->num_keys == 0) {
        free(tree->root);
        tree->root = NULL;
    }

    return 1;
}

// 범위 검색
int bplus_tree_range_search(
    BPlusTree *tree,
    int min_id,
    int max_id
) {
    if (tree == NULL || tree->root == NULL ||
        min_id > max_id) {
        return 0;
    }

    BPlusNode *node = tree->root;

    while (!node->is_leaf) {
        node = node->children[find_child_index(node, min_id)];
    }

    int count = 0;

    // 연결된 리프 노드 탐색
    while (node != NULL) {
        for (int i = 0; i < node->num_keys; i++) {
            if (node->keys[i] > max_id) {
                return count;
            }

            if (node->keys[i] >= min_id) {
                count++;
            }
        }

        node = node->next;
    }

    return count;
}

// 노드 메모리 해제
static void free_node(BPlusNode *node) {
    if (node == NULL) {
        return;
    }

    if (!node->is_leaf) {
        for (int i = 0; i <= node->num_keys; i++) {
            free_node(node->children[i]);
        }
    }

    free(node);
}

// 트리 메모리 해제
void bplus_tree_free(BPlusTree *tree) {
    if (tree == NULL) {
        return;
    }

    free_node(tree->root);

    tree->root = NULL;
    tree->size = 0;
}
