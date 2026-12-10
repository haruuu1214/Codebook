const int N = 200005;
vector<int> G[N];
int low[N], depth[N];
bool vis[N], cut[N];
void dfs(int v, int p) {
	vis[v] = true;
	int child = 0;
	low[v] = depth[v] = (p == -1 ? 1 : depth[p] + 1);
	for (int u : G[v]) {
		if (u == p) continue;
		if (!vis[u]) {
			dfs(u, v);
			child++;
			low[v] = min(low[v], low[u]);
			if (low[u] >= depth[v] && p != -1)
				cut[v] = true;
		} else {
			low[v] = min(low[v], depth[u]);
		}
	}
	if (p == -1 && child >= 2)
		cut[v] = true;
}