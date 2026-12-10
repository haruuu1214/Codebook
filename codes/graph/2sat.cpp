struct TwoSat {
	int n;
	vector<vector<int>> g, rg;
	vector<int> ord, comp;
	vector<bool> vis, val; // 是否走訪過、每個變數的解
	// 變數 x 對應兩個節點：2x 表示「x 為真」，2x+1 表示「x 為假」
	static int lit(int x, bool neg) { return 2 * x + neg; }
	void init(int n_) {
		n = n_;
		g.assign(2 * n, {});
		rg.assign(2 * n, {});
	}
	// 加入子句 (a ∨ b)；na / nb 為 true 表示該變數取反
	void add_or(int a, bool na, int b, bool nb) {
		int x = lit(a, na), y = lit(b, nb);
		add_edge(x ^ 1, y);   // ¬x → y
		add_edge(y ^ 1, x);   // ¬y → x
	}
	// 有解回傳 true，解存在 val
	bool solve() {
		int N = 2 * n;
		vis.assign(N, false);
		ord.clear();
		for (int v = 0; v < N; v++)
			if (!vis[v]) dfs1(v);
		comp.assign(N, -1);
		int c = 0;
		for (int i = N - 1; i >= 0; i--)
			if (comp[ord[i]] == -1) dfs2(ord[i], c++);
		val.assign(n, false);
		for (int x = 0; x < n; x++) {
			if (comp[2 * x] == comp[2 * x + 1]) return false;
			val[x] = comp[2 * x] > comp[2 * x + 1];
		}
		return true;
	}
	void add_edge(int u, int v) {
		g[u].push_back(v);
		rg[v].push_back(u);
	}
	void dfs1(int v) {
		vis[v] = true;
		for (int u : g[v])
			if (!vis[u]) dfs1(u);
		ord.push_back(v);
	}
	void dfs2(int v, int c) {
		comp[v] = c;
		for (int u : rg[v])
			if (comp[u] == -1) dfs2(u, c);
	}
};