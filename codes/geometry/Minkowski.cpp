// 1. 判斷兩個凸多邊形是否相交
// vector<Pt> negB;
// for (auto p : B) negB.pb(Pt(0, 0) - p);   // 取 -B
// auto D = minkowski(A, negB);
// 原點在 D 內（含邊界）⇔ A 與 B 相交
// bool hit = point_in_convex(D, Pt(0, 0));
// 2. 兩個凸多邊形之間的最短距離
// auto D = minkowski(A, negB);
// double dist = point_in_convex(D, Pt(0, 0)) ? 0 : dist_point_to_polygon(D, Pt(0, 0));
// 3. 把 B 沿著 A 拖一圈，問點 q 會不會被掃到
// auto C = minkowski(A, B);
// bool covered = point_in_convex(C, q);
// O((N + M)log(N + M))
auto minkowski(vector<Pt> a, vector<Pt> b) {
  a = convex_hull(a), b = convex_hull(b);
  int n = sz(a), m = sz(b);
  vector<Pt> c = {a[0] + b[0]}, s1, s2; 
  for(int i = 0; i < n; ++i) 
    s1.pb(a[(i + 1) % n] - a[i]);
  for(int i = 0; i < m; i++) 
    s2.pb(b[(i + 1) % m] - b[i]);
  for(int p1 = 0, p2 = 0; p1 < n || p2 < m;)
    if (p2 == m || (p1 < n && sign(s1[p1] ^ s2[p2]) >= 0))
      c.pb(c.back() + s1[p1++]);
    else
      c.pb(c.back() + s2[p2++]);
  return convex_hull(c);
}