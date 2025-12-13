#define WIN32_LEAN_AND_MEAN             // Windows ヘッダーからほとんど使用されていない部分を除外する
#include "Windows.h"                    // Windows API の機能定義
#include <stdlib.h>

#include "../include/lib_func.h"


// 2分木の初期化
void initialize(tree* t)
{
	if (t == NULL) return;

	t->root = NULL;
}

static void release_recursive(node* n)
{
	if (n == NULL) return;

	if (n->right) {
		release_recursive(n->right);
		n->right = NULL;
	}

	if (n->left) {
		release_recursive(n->left);
		n->left = NULL;
	}

	free(n);
}

// 使用メモリの全解放
void finalize(tree* t)
{
	if (t == NULL) return;

	release_recursive(t->root);
	t->root = NULL;
}


static node* generate(int key, const char* value)
{
	node* p = (node*)malloc(sizeof(node));

	if (p == NULL) return NULL;

	p->key = key;
	int n = (int)strlen(value);
	memcpy(p->value, value, strlen(value)+1);

	p->left = p->right = NULL;

	return p;
}

// keyの値を見てノードを追加する
bool add(tree* t, int key, const char* value)
{
	if (t == NULL) return false;

	if (t->root == NULL) {
		t->root = generate(key, value);
		return t->root != NULL;
	}

	node* current = t->root;
	while (true) {
		if (key == current->key) {
			// 上書き処理（generateは不要）
			memcpy(current->value, value, strlen(value) + 1);
			return true;
		}
		else if (key < current->key) {
			if (current->left == NULL) {
				current->left = generate(key, value);
				return current->left != NULL;
			}
			current = current->left;
		}
		else {
			if (current->right == NULL) {
				current->right = generate(key, value);
				return current->right != NULL;
			}
			current = current->right;
		}
	}
}

// keyの値を見てノードを検索して、値を取得する
const char* find(const tree* t, int key)
{
	if (t == NULL) return NULL;

	node* current = t->root;
	while (current != NULL) {
		if (key == current->key) {
			return current->value;
		}
		else if (key < current->key) {
			current = current->left;
		}
		else {
			current = current->right;
		}
	}
	return NULL;
}

// 左→根→右でノードを訪問してコールバック関数を呼び出す
static void inorder_traversal(const node* n, void (*func)(const node* p))
{
	if (n == NULL) return;

	inorder_traversal(n->left, func);
	func(n);
	inorder_traversal(n->right, func);
}

// keyの小さな順にコールバック関数funcを呼び出す
void search(const tree* t, void (*func)(const node* p))
{
	if (t == NULL || func == NULL) return;

	inorder_traversal(t->root, func);
}