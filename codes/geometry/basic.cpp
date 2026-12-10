const double eps = 1e-8, PI = acos(-1);
// 回傳 x 的正負號：誤差 eps 以內當 0，正數 1，負數 -1
int sign(double x)
{ return fabs(x) <= eps ? 0 : (x > 0 ? 1 : -1); }
// 把角度調整到 [0, 2π]
double normalize(double x) {
  while (x < -eps) x += PI * 2;
  while (x > PI * 2 + eps) x -= PI * 2;
  return x; }
// 點／向量結構
template <typename T> struct P {
  T x, y;
  P (T _x = 0, T _y = 0) : x(_x), y(_y) {}
  // 向量相加
  P<T> operator + (P<T> o) {
    return P<T>(x + o.x, y + o.y);}
  // 向量相減
  P<T> operator - (P<T> o) {
    return P<T>(x - o.x, y - o.y);}
  // 乘上純量
  P<T> operator * (T k) {return P<T>(x * k, y * k);}
  // 除以純量
  P<T> operator / (T k) {return P<T>(x / k, y / k);}
  // 內積 (dot)
  T operator * (P<T> o) {return x * o.x + y * o.y;}
  // 叉積 (cross)，> 0 代表 o 在自己的逆時針方向
  T operator ^ (P<T> o) {return x * o.y - y * o.x;}
  // 輸出成 (x, y)
  friend ostream& operator << (ostream &o, P<T> a) {
    return o << "(" << a.x << ", " << a.y << ")"; }
  // 兩點是否相同（容許 eps 誤差）
  bool operator == (P<T> o) {
    return sign(x - o.x) == 0 && sign(y - o.y) == 0;}
};
using Pt = P<ll>;
struct Line { Pt a, b; };    // 經過 a、b 兩點的直線／線段
struct Cir { Pt o; double r; };  // 圓心 o、半徑 r
// 向量長度的平方
ll abs2(Pt a) { return a * a; }
// 向量長度
double abs(Pt a) { return sqrt(abs2(a)); }
// 方向判斷：o→a→b 逆時針 1、順時針 -1、共線 0
int ori(Pt o, Pt a, Pt b)
{ return sign((o - a) ^ (o - b)); }
// c 是否在線段 ab 上（含端點）
bool btw(Pt a, Pt b, Pt c) // c on segment ab?
{ return ori(a, b, c) == 0 &&
         sign((c - a) * (c - b)) <= 0; }
// 象限分組：上半平面（含正 x 軸）0，下半平面（含負 x 軸）1
int pos(Pt a)
{ return sign(a.y) == 0 ? sign(a.x) < 0 : a.y < 0; }
// 極角排序比較函式：從正 x 軸開始逆時針排
bool cmp(Pt a, Pt b)
{ return pos(a) == pos(b) ? sign(a ^ b) > 0 :
         pos(a) < pos(b); }
// 兩向量是否平行；d = 1 時還要求同向
bool same_vec(Pt a, Pt b, int d) // d = 1: check dir
{ return sign(a ^ b) == 0 && sign(a * b) > d * 2 - 2; }
// 兩條線是否平行；d = 1 時還要求同向
bool same_vec(Line a, Line b, int d)
{ return same_vec(a.b - a.a, b.b - b.a, d); }
// 逆時針轉 90 度
Pt perp(Pt a) { return Pt(-a.y, a.x); } // CCW 90 deg
// 下半平面的向量翻成反向，讓所有方向都落在上半平面（不分正反向）
Pt ref(Pt a) {return pos(a) == 1 ? Pt(-a.x, -a.y) : a;}
// double part
// 向量的極角，範圍 [0, 2π]
double theta(Pt a)
{ return normalize(atan2(a.y, a.x)); }
// 單位向量
Pt unit(Pt o) { return o / abs(o); }
// 逆時針旋轉 o 弧度
Pt rot(Pt a, double o) // CCW
{ double c = cos(o), s = sin(o);
  return Pt(c * a.x - s * a.y, s * a.x + c * a.y); }
// 向量 ac 投影到 ab 方向上的分量
Pt proj_vec(Pt a, Pt b, Pt c) // vector ac proj to ab
{return (b - a) * ((c - a) * (b - a)) / (abs2(b - a));}
// 點 c 在直線 ab 上的垂足
Pt proj_pt(Pt a, Pt b, Pt c) // point c proj to ab
{ return proj_vec(a, b, c) + a; }