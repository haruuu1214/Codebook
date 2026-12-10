const int N = 200005;
const int LOG = 20;
int n, m;
vector<int> G[N];          // 原圖，點編號 1..n
vector<int> T[2 * N];      // 圓方樹：1..n 為圓點，n+1..cnt 為方點
int low[N], depth[N];
bool vis[N];
stack<int> stk;
int cnt;
// ================= 建圓方樹 =================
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
                int sq = ++cnt;
                int x;
                do {
                    x = stk.top(); stk.pop();
                    T[sq].push_back(x);
                    T[x].push_back(sq);
                } while (x != u);
                T[sq].push_back(v);
                T[v].push_back(sq);
            }
        } else {
            low[v] = min(low[v], depth[u]);
        }
    }
}
void build() {
    cnt = n;
    for (int i = 1; i <= n; i++)
        if (!vis[i]) {
            dfs(i, -1);
            stk.pop();
        }
}
// ================= 圓方樹上的 LCA（倍增） =================
int up[LOG][2 * N], tdep[2 * N];
bool tvis[2 * N];
void tree_dfs(int v, int p) {
    tvis[v] = true;
    up[0][v] = p;
    for (int j = 1; j < LOG; j++) up[j][v] = up[j - 1][up[j - 1][v]];
    for (int u : T[v]) if (u != p) {
        tdep[u] = tdep[v] + 1;
        tree_dfs(u, v);
    }
}
void init_lca() {
    for (int i = 1; i <= cnt; i++)
        if (!tvis[i]) { tdep[i] = 0; tree_dfs(i, i); }
}
int lca(int a, int b) {
    if (tdep[a] < tdep[b]) swap(a, b);
    for (int j = LOG - 1; j >= 0; j--)
        if (tdep[a] - (1 << j) >= tdep[b]) a = up[j][a];
    if (a == b) return a;
    for (int j = LOG - 1; j >= 0; j--)
        if (up[j][a] != up[j][b]) a = up[j][a], b = up[j][b];
    return up[0][a];
}
int tdist(int a, int b) { return tdep[a] + tdep[b] - 2 * tdep[lca(a, b)]; }
// 從 a 走到 b（a != b 且連通）必經的點數，不含 a、b 本身
// 圓方樹上的路徑一定圓方交替，所以 tdist 是偶數，路徑上的圓點數 = tdist/2 + 1
int must_pass(int a, int b) { return tdist(a, b) / 2 - 1; }
{
    build();
    init_lca();
    // 範例：判斷 v 是不是割點
    // 圓點 v 是割點 <=> T[v].size() >= 2
    int q; cin >> q;
    while (q--) {
        int a, b; cin >> a >> b;
        cout << must_pass(a, b) << "\n";
    }
}