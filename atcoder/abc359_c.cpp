#include <bits/stdc++.h>
using namespace std;

// Each tile is [i,i+2] x [j,j+1] with i+j even. A point cell A_{x,y} is in
// the tile with left index i = x if x+y is even, else i = x-1, and row j = y.
// Map tile (i,j) to p=(i-j)/2, q=(i+j)/2; adjacent tiles differ by one of
// (1,1),(-1,-1),(1,0),(-1,0),(0,1),(0,-1).
static pair<long long, long long> tileOf(long long x, long long y) {
    long long i = ((x + y) & 1LL) ? (x - 1) : x;
    long long p = (i - y) / 2;
    long long q = (i + y) / 2;
    return {p, q};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long Sx, Sy, Tx, Ty;
    if (!(cin >> Sx >> Sy >> Tx >> Ty)) return 0;
    auto s = tileOf(Sx, Sy);
    auto t = tileOf(Tx, Ty);
    long long dx = t.first - s.first;
    long long dy = t.second - s.second;
    long long ax = llabs(dx), ay = llabs(dy);
    long long ans;
    if ((dx >= 0) == (dy >= 0))
        ans = max(ax, ay);
    else
        ans = ax + ay;
    cout << ans << '\n';
    return 0;
}
