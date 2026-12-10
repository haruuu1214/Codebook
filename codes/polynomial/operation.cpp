// 乘法反元素：求 B 使 A·B ≡ 1 (mod x^n)，牛頓迭代
Poly Inverse(Poly a) {
	// O(NlogN), a[0] != 0
	int n = sz(a);
	Poly res(1, Pow(a[0], mod - 2));
	for (int m = 1; m < n; m <<= 1) {
		if (n < m * 2) a.resize(m * 2);
		Poly v1(a.begin(), a.begin() + m * 2), v2 = res;
		v1.resize(m * 4), v2.resize(m * 4);
		ntt(v1), ntt(v2);
		for (int i = 0; i < m * 4; ++i)
			v1[i] = mul(mul(v1[i], v2[i]), v2[i]);
		ntt(v1, true);
		res.resize(m * 2);
		for (int i = 0; i < m; ++i)
			res[i] = add(res[i], res[i]);
		for (int i = 0; i < m * 2; ++i)
			res[i] = sub(res[i], v1[i]);
	}
	res.resize(n);
	return res;
}
// 多項式帶餘除法：回傳 {商 Q, 餘式 R}，滿足 a = bQ + R
pair <Poly, Poly> Divide(Poly a, Poly b) {
	// a = bQ + R, O(NlogN), b.back() != 0
	int n = sz(a), m = sz(b), k = n - m + 1;
	if (n < m) return {{0}, a};
	Poly ra = a, rb = b;
	reverse(all(ra)), ra.resize(k);
	reverse(all(rb)), rb.resize(k);
	Poly Q = Mul(ra, Inverse(rb), k);
	reverse(all(Q));
	Poly res = Mul(b, Q), R(m - 1);
	for (int i = 0; i < m - 1; ++i)
		R[i] = sub(a[i], res[i]);
	return {Q, R};
}
// 微分
Poly Derivative(Poly a) {
	int n = sz(a);
	Poly res(n - 1);
	for (int i = 0; i < n - 1; ++i)
		res[i] = mul(a[i + 1], i + 1);
	return res;
}
// 積分（常數項為 0）
Poly Integral(Poly a) {
	int n = sz(a);
	Poly res(n + 1);
	for (int i = 0; i < n; ++i)
		res[i + 1] = mul(a[i], Pow(i + 1, mod - 2));
	return res;
}
// 多項式 ln (mod x^n)：ln A = ∫ A'/A
Poly Ln(Poly a) {
	// O(NlogN), a[0] = 1
	int n = sz(a);
	if (n == 1) return {0};
	Poly d = Derivative(a);
	a.pop_back();
	return Integral(Mul(d, Inverse(a), n - 1));
}
// 多點求值：回傳 a(x[0]), a(x[1]), ...，用乘積樹 + 取餘，O(N log² N)
vector <int> Evaluate(Poly a, vector <int> x) {
	if (x.empty()) return {};
	int n = sz(x);
	vector <Poly> up(n * 2);
	for (int i = 0; i < n; ++i)
		up[i + n] = {sub(0, x[i]), 1};
	for (int i = n - 1; i > 0; --i)
		up[i] = Mul(up[i * 2], up[i * 2 + 1]);
	vector <Poly> down(n * 2);
	down[1] = Divide(a, up[1]).second;
	for (int i = 2; i < n * 2; ++i)
		down[i] = Divide(down[i >> 1], up[i]).second;
	Poly y(n);
	for (int i = 0; i < n; ++i) y[i] = down[i + n][0];
	return y;
}
// 快速插值：給 n 個點 (x_i, y_i)，求過這些點的多項式，O(N log² N)
Poly Interpolate(vector <int> x, vector <int> y) {
	int n = sz(x);
	vector <Poly> up(n * 2);
	for (int i = 0; i < n; ++i)
		up[i + n] = {sub(0, x[i]), 1};
	for (int i = n - 1; i > 0; --i)
		up[i] = Mul(up[i * 2], up[i * 2 + 1]);
	Poly a = Evaluate(Derivative(up[1]), x);
	for (int i = 0; i < n; ++i)
		a[i] = mul(y[i], Pow(a[i], mod - 2));
	vector <Poly> down(n * 2);
	for (int i = 0; i < n; ++i) down[i + n] = {a[i]};
	for (int i = n - 1; i > 0; --i) {
		Poly lhs = Mul(down[i * 2], up[i * 2 + 1]);
		Poly rhs = Mul(down[i * 2 + 1], up[i * 2]);
		down[i].resize(sz(lhs));
		for (int j = 0; j < sz(lhs); ++j)
			down[i][j] = add(lhs[j], rhs[j]);
	}
	return down[1];
}