const int N = 2005;
vector <int> G[N];   // G[v]：左邊點 v 連到的右邊點
struct Matching {
	int n, m; // n = 左邊點數, m = 右邊點數
	vector<bool> vis; vector<int> match;   // match[u]：右邊 u 配到的左邊點
	Matching(int _n, int _m) : n(_n), m(_m), vis(_n + 1), match(_m + 1, -1) {}
	bool dfs(int v) {
		vis[v] = true;
		for (int u : G[v])
			if (match[u] == -1 || (! vis[match[u]] && dfs(match[u]))) {
				match[u] = v;
				return true;
			}
		return false;
	}
	int solve() {
		int cnt = 0;
		for (int i = 1; i <= n; i++) {
			vis.assign(n + 1, 0);
			if (dfs(i)) cnt++;
		}
		return cnt;
	}
	// ===== 最大匹配：回傳 (左, 右) 配對 =====
	vector<pii> getMatching() {
		vector<pii> res;
		for (int u = 1; u <= m; u++)
			if (match[u] != -1) res.push_back({match[u], u});
		return res;
	}
	// ===== 最小點覆蓋（König）=====
	// 回傳 {左邊選的點, 右邊選的點}，總數 = 最大匹配數
	vector<bool> visL, visR;
	void alt(int v) {
		visL[v] = true;
		for (int u : G[v]) if (!visR[u]) {
			visR[u] = true;
			if (match[u] != -1 && !visL[match[u]]) alt(match[u]);
		}
	}
	pair<vector<int>, vector<int>> getVertexCover() {
		vector<bool> matchedL(n + 1, false);
		for (int u = 1; u <= m; u++)
			if (match[u] != -1) matchedL[match[u]] = true;
		visL.assign(n + 1, false);
		visR.assign(m + 1, false);
		for (int v = 1; v <= n; v++)
			if (!matchedL[v]) alt(v);
		vector<int> L, R;
		for (int v = 1; v <= n; v++) if (!visL[v]) L.push_back(v);
		for (int u = 1; u <= m; u++) if (visR[u]) R.push_back(u);
		return {L, R};
	}
};