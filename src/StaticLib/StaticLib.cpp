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
	memcpy(p->value, value, strlen(value) + 1);

	p->left = p->right = NULL;

	return p;
}

// keyの値を見てノードを追加する
bool add(tree* t, int key, const char* value)
{
	if (t == NULL) return false;

	node* p = generate(key, value);
	if (p == NULL) return false;// メモリ確保できなかった。

	if (t->root == NULL) {
		t->root = p;
		return true;
	}

	// Todo: t->rootの下にkeyの値の大小でleftかrightを切り替えながらpを追加する処理を実装する
	node* corrent = t->root;

	while (true) {
		if (key < corrent->key) {//大きいから左に進む
			if (corrent->left == NULL) {//進んだ先が空だったら
				corrent->left = p;
				return true;
			}
			else {
				corrent = corrent->left;
			}
		}
		else if (key > corrent->key) {//小さい
			if (corrent->right == NULL) {
				corrent->right = p;
				return true;
			}
			else {
				corrent = corrent->right;
			}
		}
		else {//keyが同じだったら
			memcpy(corrent->value, value, strlen(value) + 1);//上書き
			                             //↑授業で見たやつ！
			free(p);//新しいノードを解放
			return true;
		}
	}
	

	return true;
}

// keyの値を見てノードを検索して、値を取得する
const char* find(const tree* t, int key)
{
	// ToDo: 実装する
	if (t == NULL)return NULL;
	
	node* corrent = t->root;

	while (corrent != NULL) {
		if (key == corrent->key) {
			return corrent->value;
		}
		else if (key < corrent->key) {
			corrent = corrent->left;
		}
		else {
			corrent = corrent->right;
		}
	}
	return NULL;//見つからなかったよ
}
//外に持ってきてやるとスマートになるらしい
static void traverse(const node*n, void (*func)(const node* p))
{
	if (n == NULL)return;

	
	traverse(n->left, func);//左へ
	func(n);//自分処理
	traverse(n->right, func);//右へ
}

// keyの小さな順にコールバック関数funcを呼び出す(funkはノードを受け取ってなんかする関数)
void search(const tree* t, void (*func)(const node* p))
{
	// ToDo: 実装する
	if (t == NULL)return;
	traverse(t->root, func);
	
}