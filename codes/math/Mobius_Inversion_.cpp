vector<int> mu(MAX_V + 1), primes;
vector<bool> comp(MAX_V + 1);
mu[1] = 1;
for (int i = 2; i <= MAX_V; i++) {
    if (!comp[i]) {
        primes.push_back(i);
        mu[i] = -1;
    }
    for (int p : primes) {
        if (i * p > MAX_V) break;
        comp[i * p] = true;
        if (i % p == 0) { mu[i * p] = 0; break; }
        mu[i * p] = -mu[i];
    }
}