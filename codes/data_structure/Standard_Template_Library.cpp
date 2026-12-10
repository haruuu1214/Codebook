struct Info { int x, y; };
// priority_queue
auto cmp = [](const Info &a, const Info &b) { return a.x < b.x; };
priority_queue<Info, vector<Info>, decltype(cmp)> pq(cmp);
// set
auto cmp = [](const Info &p, const Info &q) { return p.x < q.x; };
set<Info, decltype(cmp)> st(cmp);