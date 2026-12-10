mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
struct node {
	int data, sz;
	bool rev;          // 懶標：區間反轉
	node *l, *r;
	node(int k) : data(k), sz(1), rev(0), l(0), r(0) {}
	void up() { // 重新計算子樹大小
		sz = 1;
		if (l) sz += l->sz;
		if (r) sz += r->sz;
	}
	void down() { // 下推懶標記
		if (rev) {
			swap(l, r);
			if (l) l->rev ^= 1;
			if (r) r->rev ^= 1;
			rev = 0;
		}
	}
};
int sz(node *a) { return a ? a->sz : 0; }
// 合併：a 的所有元素都必須在 b 之前
node *merge(node *a, node *b) {
	if (!a || !b) return a ? a : b;
	if (rng() % (sz(a) + sz(b)) < (unsigned)sz(a))
		return a->down(), a->r = merge(a->r, b), a->up(), a;
	return b->down(), b->l = merge(a, b->l), b->up(), b;
}
// 按值分割：a = {<= k}, b = {> k}
void split1(node *o, node *&a, node *&b, int k) {
	if (!o) return a = b = 0, void();
	o->down();
	if (o->data <= k)
		a = o, split1(o->r, a->r, b, k), a->up();
	else
		b = o, split1(o->l, a, b->l, k), b->up();
}
// 按排名分割：a = 前 k 個, b = 其餘
void split2(node *o, node *&a, node *&b, int k) {
	if (sz(o) <= k) return a = o, b = 0, void();
	o->down();
	if (sz(o->l) + 1 <= k)
		a = o, split2(o->r, a->r, b, k - sz(o->l) - 1);
	else
		b = o, split2(o->l, a, b->l, k);
	o->up();
}
// 第 k 小（1-indexed），超出範圍回傳 nullptr
node *kth(node *o, int k) {
	if (!o || k < 1 || k > sz(o)) return 0;
	while (o) {
		o->down();
		if (k <= sz(o->l)) o = o->l;
		else if (k == sz(o->l) + 1) return o;
		else k -= sz(o->l) + 1, o = o->r;
	}
	return 0;
}
// 嚴格小於 key 的個數
int Rank(node *o, int key) {
	if (!o) return 0;
	o->down();
	if (o->data < key)
		return sz(o->l) + 1 + Rank(o->r, key);
	return Rank(o->l, key);
}
// 刪除一個值為 k 的節點，成功回傳 true
bool erase(node *&o, int k) {
	if (!o) return 0;
	o->down();
	if (o->data == k) {
		node *t = o;
		o = merge(o->l, o->r);
		delete t;
		return 1;
	}
	node *&t = k < o->data ? o->l : o->r;
	return erase(t, k) ? (o->up(), 1) : 0;
}
// 插入值 k
void insert(node *&o, int k) {
	node *a, *b;
	split1(o, a, b, k);
	o = merge(a, merge(new node(k), b));
}
// 對序列第 l..r 個元素做操作（區間反轉）
void interval(node *&o, int l, int r) {
	node *a, *b, *c;
	split2(o, a, b, l - 1);
	split2(b, b, c, r - l + 1);
	if (b) b->rev ^= 1;   // operate
	o = merge(a, merge(b, c));
}
// 中序輸出
void print(node *o) {
	if (!o) return;
	o->down();
	print(o->l);
	cout << o->data << ' ';
	print(o->r);
}
// 釋放記憶體
void destroy(node *o) {
	if (!o) return;
	destroy(o->l), destroy(o->r);
	delete o;
}