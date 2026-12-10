// ================= 1. 線性篩：mu、phi 及其前綴和 =================
// 時間 O(N)
struct Sieve {
    int n;
    vector<int> mu, phi, primes;
    vector<ll> smu, sphi;          // 前綴和
    vector<bool> comp;
    Sieve(int n) : n(n), mu(n + 1), phi(n + 1), smu(n + 1), sphi(n + 1), comp(n + 1) {
        mu[1] = phi[1] = 1;
        for (int i = 2; i <= n; i++) {
            if (!comp[i]) primes.push_back(i), mu[i] = -1, phi[i] = i - 1;
            for (int p : primes) {
                if ((ll)i * p > n) break;
                comp[i * p] = true;
                if (i % p == 0) { mu[i * p] = 0; phi[i * p] = phi[i] * p; break; }
                mu[i * p] = -mu[i];
                phi[i * p] = phi[i] * (p - 1);
            }
        }
        for (int i = 1; i <= n; i++) smu[i] = smu[i - 1] + mu[i], sphi[i] = sphi[i - 1] + phi[i];
    }
};
// ================= 2. 單點求 mu(x)，O(sqrt x) =================
int mu_single(ll x) {
    int r = 1;
    for (ll p = 2; p * p <= x; p++) if (x % p == 0) {
        x /= p;
        if (x % p == 0) return 0;
        r = -r;
    }
    if (x > 1) r = -r;
    return r;
}
// ================= 3. 數論分塊（整除分塊）+ 反演 =================
// 計數 #{(x,y) : 1<=x<=n, 1<=y<=m, gcd(x,y)=k}
//   = sum_{d>=1} mu(d) * floor(n/(kd)) * floor(m/(kd))
// 每次詢問 O(sqrt n)
ll count_gcd_eq_k(ll n, ll m, ll k, const Sieve& S) {
    n /= k; m /= k;
    if (n > m) swap(n, m);
    ll res = 0;
    for (ll l = 1, r; l <= n; l = r + 1) {
        r = min(n / (n / l), m / (m / l));
        res += (S.smu[r] - S.smu[l - 1]) * (n / l) * (m / l);
    }
    return res;
}
// ================= 4. 倍數形式反演（陣列 gcd 計數） =================
// F(d) = sum_{d|n} f(n)  =>  f(d) = sum_{d|n} mu(n/d) F(n)
// 例：給陣列 a，求 gcd(a_i,a_j)=1 的無序對數 (i<j)
// 複雜度 O(V log V)，V = max a
ll coprime_pairs(const vector<int>& a, const Sieve& S) {
    int V = *max_element(a.begin(), a.end());
    vector<ll> cnt(V + 1, 0);
    for (int x : a) cnt[x]++;
    ll ans = 0;
    for (int d = 1; d <= V; d++) {
        if (!S.mu[d]) continue;
        ll c = 0;
        for (int k = d; k <= V; k += d) c += cnt[k];   // 能被 d 整除的個數
        ans += S.mu[d] * (c * (c - 1) / 2);
    }
    return ans;
}