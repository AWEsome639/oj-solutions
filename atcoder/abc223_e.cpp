#include <bits/stdc++.h>
using namespace std;
typedef __int128 ll;
long long X, Y;
long long A[3];
long long cd(long long v, long long h) { return (v + h - 1) / h; }
bool tryPerm(const int *p, long long x, long long y) {
    ll areas[3] = {(ll)A[p[0]], (ll)A[p[1]], (ll)A[p[2]]};
    ll cx = (ll)x, cy = (ll)y;
    for (int i = 0; i < 3; i++) if (areas[i] > cx * cy) return false;
    {
        ll w0 = (areas[0] + cy - 1) / cy;
        ll w1 = (areas[1] + cy - 1) / cy;
        ll w2 = (areas[2] + cy - 1) / cy;
        if (w0 + w1 + w2 <= cx) return true;
    }
    {
        ll w0 = (areas[0] + cy - 1) / cy;
        if (w0 < cx) {
            ll rem = cx - w0;
            ll h1 = (areas[1] + rem - 1) / rem;
            ll h2 = (areas[2] + rem - 1) / rem;
            if (h1 + h2 <= cy) return true;
        }
    }
    {
        ll h0 = (areas[0] + cx - 1) / cx;
        if (h0 < cy) {
            ll rem = cy - h0;
            ll w1 = (areas[1] + rem - 1) / rem;
            ll w2 = (areas[2] + rem - 1) / rem;
            if (w1 + w2 <= cx) return true;
        }
    }
    return false;
}
int main() {
    long long x, y;
    if (scanf("%lld %lld %lld %lld %lld", &x, &y, &A[0], &A[1], &A[2]) != 5) return 0;
    int perm[6][3] = {{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
    for (int k = 0; k < 6; k++) {
        if (tryPerm(perm[k], x, y)) { printf("Yes\n"); return 0; }
        if (tryPerm(perm[k], y, x)) { printf("Yes\n"); return 0; }
    }
    printf("No\n");
    return 0;
}
