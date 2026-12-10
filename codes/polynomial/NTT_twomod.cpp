using ll = long long;
using Poly = vector<int>;
template <int P, int G, int N>
struct NTT {
    int w[N];
    static int add(int x, int y) { x += y; return x >= P ? x - P : x; }
    static int sub(int x, int y) { x -= y; return x < 0 ? x + P : x; }
    static int mul(int x, int y) { return 1LL * x * y % P; }
    static int Pow(int a, ll b) {
        int r = 1;
        for (a %= P; b; b >>= 1, a = mul(a, a))
            if (b & 1) r = mul(r, a);
        return r;
    }
    NTT() {
        int dw = Pow(G, (P - 1) / N);
        w[0] = 1;
        for (int i = 1; i < N; ++i) w[i] = mul(w[i - 1], dw);
    }
    void operator()(Poly& a, bool inv = false) {
        int n = sz(a);
        for (int j = 1, x = 0; j < n - 1; ++j) {
            for (int k = n >> 1; (x ^= k) < k; k >>= 1);
            if (j < x) swap(a[x], a[j]);
        }
        for (int L = 2; L <= n; L <<= 1) {
            int dx = N / L, dl = L >> 1;
            for (int i = 0; i < n; i += L)
                for (int j = i, x = 0; j < i + dl; ++j, x += dx) {
                    int tmp = mul(a[j + dl], w[x]);
                    a[j + dl] = sub(a[j], tmp);
                    a[j] = add(a[j], tmp);
                }
        }
        if (inv) {
            reverse(1 + all(a));
            int invn = Pow(n, P - 2);
            for (int i = 0; i < n; ++i) a[i] = mul(a[i], invn);
        }
    }
    Poly Mul(Poly a, Poly b) {
        int m = sz(a) + sz(b) - 1, n = 1;
        while (n < m) n <<= 1;
        a.resize(n), b.resize(n);
        (*this)(a), (*this)(b);
        for (int i = 0; i < n; ++i) a[i] = mul(a[i], b[i]);
        (*this)(a, true);
        a.resize(m);
        return a;
    }
};
const int LEN = 1 << 20;
const int P1 = 998244353, P2 = 469762049;
NTT<P1, 3, LEN> ntt1;
NTT<P2, 3, LEN> ntt2;
{
    Poly r1 = ntt1.Mul(A, B);
    Poly r2 = ntt2.Mul(A, B);
    // CRT：x ≡ r1 (mod P1), x ≡ r2 (mod P2)
    // x = r1 + P1 * t，其中 t = (r2 - r1) * P1^{-1} mod P2
    ll invP1 = NTT<P2, 3, LEN>::Pow(P1 % P2, P2 - 2);
    for (int i = 2; i <= 2 * n; i++) {
        ll t = ((ll)r2[i] - r1[i] % P2 + P2) % P2 * invP1 % P2;
        ll ans = r1[i] + (ll)P1 * t;
        cout << ans << " \n"[i == 2 * n];
    }
}