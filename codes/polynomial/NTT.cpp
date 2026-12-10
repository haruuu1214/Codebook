const int mod = 998244353;
const int G = 3;
const int N = 1 << 21;
int add(int x, int y) { x += y; return x >= mod ? x - mod : x; }
int sub(int x, int y) { x -= y; return x < 0 ? x + mod : x; }
int mul(int x, int y) { return 1LL * x * y % mod; }
int Pow(int a, long long b) {
    int r = 1;
    for (a %= mod; b; b >>= 1, a = mul(a, a))
        if (b & 1) r = mul(r, a);
    return r;
}
struct NTT {
	int w[N];
	NTT() {
		int dw = Pow(G, (mod - 1) / N);
		w[0] = 1;
		for (int i = 1; i < N; ++i)
			w[i] = mul(w[i - 1], dw);
	} // 0 <= a[i] < P
	void operator()(vector<int>& a, bool inv = false) {
		int n = sz(a);
		for (int j = 1, x = 0; j < n - 1; ++j) {
			for (int k = n >> 1; (x ^= k) < k; k >>= 1);
			if (j < x) swap(a[x], a[j]);
		}
		for (int L = 2; L <= n; L <<= 1) {
			int dx = N / L, dl = L >> 1;
			for (int i = 0; i < n; i += L) {
				for (int j = i, x = 0; j < i + dl; ++j, x += dx) {
					int tmp = mul(a[j + dl], w[x]);
					a[j + dl] = sub(a[j], tmp);
					a[j] = add(a[j], tmp);
				}
			}
		}
		if (inv) {
			reverse(1 + all(a));
			int invn = Pow(n, mod - 2);
			for (int i = 0; i < n; ++i)
				a[i] = mul(a[i], invn);
		}
	}
} ntt;
typedef vector<int> Poly;
// 多項式乘法（NTT），結果只保留前 bound 項
Poly Mul(Poly a, Poly b, int bound = N) {
	int m = sz(a) + sz(b) - 1, n = 1;
	while (n < m) n <<= 1;
	a.resize(n), b.resize(n);
	ntt(a), ntt(b);
	for (int i = 0; i < n; ++i) a[i] = mul(a[i], b[i]);
	ntt(a, true), a.resize(min(m, bound));
	return a;
}