const int N = 200005;
vector<int> G[N];
int low[N], depth[N];
bool vis[N];
vector<vector <int>> bcc;
stack<int> stk;
void dfs(int v, int p) {
	stk.push(v);
	vis[v] = true;
	low[v] = depth[v] = (p == -1 ? 1 : depth[p] + 1);
	for (int u : G[v]) {
		if (u == p) continue;
		if (!vis[u]) {
			dfs(u, v);
			low[v] = min(low[v], low[u]);
			if (low[u] >= depth[v]) {
				bcc.emplace_back();
				while (stk.top() != u) {
					bcc.back().push_back(stk.top());
					stk.pop();
				}
				bcc.back().push_back(stk.top());
				stk.pop();
				bcc.back().push_back(v);
			}
		} else {
			low[v] = min(low[v], depth[u]);
		}
	}
}