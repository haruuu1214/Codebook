#define lc (2 * node)
#define rc (2 * node + 1)
struct Node {
    int x, tag;
    Node() : x(0), tag(0) {}
    Node(int _x) : x(_x), tag(0) {}
    Node operator + (const Node &rhs) const {
        Node re;
        re.x = max(x, rhs.x);
        re.tag = 0;
        return re;
    }
} seg[N << 2];
void push(int node) {
    if (seg[node].tag) {
        for (int c : {lc, rc}) {
            seg[c].x   += seg[node].tag;
            seg[c].tag += seg[node].tag;
        }
        seg[node].tag = 0;
    }
}
void upd(int node, int l, int r, int ql, int qr, int va) {
    if (ql <= l && r <= qr) {
        seg[node].x += va;
        seg[node].tag += va;
        return;
    }
    push(node);
    int mid = (l + r) >> 1;
    if (qr <= mid)
        upd(lc, l, mid, ql, qr, va);
    else if (mid + 1 <= ql)
        upd(rc, mid + 1, r, ql, qr, va);
    else {
        upd(lc, l, mid, ql, qr, va);
        upd(rc, mid + 1, r, ql, qr, va);
    }
    seg[node] = seg[lc] + seg[rc];
}
Node que(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return seg[node];
    push(node);
    int mid = (l + r) >> 1;
    if (qr <= mid)
        return que(lc, l, mid, ql, qr);
    else if (mid + 1 <= ql)
        return que(rc, mid + 1, r, ql, qr);
    return que(lc, l, mid, ql, qr) + que(rc, mid + 1, r, ql, qr);
}