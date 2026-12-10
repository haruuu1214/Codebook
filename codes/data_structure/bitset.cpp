#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
#pragma GCC target("sse4.2,avx2,popcnt")
b.flip();
b.count()
b.none()         // 是否全為 0
b.any()          // 是否有 1
b._Find_first()  // 第一個 bit = 1 的位置
int x = 2;
b._Find_next(x)  // 回傳 x 後，第 1 個 bit = 1 的位置

__builtin_popcount(114514)