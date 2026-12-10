struct DSU {
    // 把 y 接到 x 底下；base 是合併當下的 tag[x]
    struct Op { int x, y, base; };
    vector<int> par, siz, tag;
    vector<Op> stk;
    DSU(int n) : par(n + 1), siz(n + 1, 1), tag(n + 1, 0) {
        iota(par.begin(), par.end(), 0);
    }
    int find(int x) const {
        while (par[x] != x) x = par[x];
        return x;
    }
    bool merge(int x, int y) {
        x = find(x), y = find(y);
        if (x == y) return false;
        if (siz[x] < siz[y]) swap(x, y);
        stk.push_back({x, y, tag[x]});
        par[y] = x;
        siz[x] += siz[y];
        return true;
    }
    void add(int x, int val) { tag[find(x)] += val; }
    void undo() {
        auto [x, y, base] = stk.back();
        stk.pop_back();
        par[y] = y;
        siz[x] -= siz[y];
        tag[y] += tag[x] - base;
    }
    int snapshot() const { return sz(stk); }
    void rollback(int t) { while (sz(stk) > t) undo(); }
};