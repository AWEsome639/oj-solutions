#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 i128;

static int segN;
static vector<ll> segSum, segMax;

static ll isqrtll(ll v) {
    if (v <= 0) return 0;
    ll r = (ll)sqrtl((long double)v);
    while ((i128)(r + 1) * (r + 1) <= v) r++;
    while ((i128)r * r > v) r--;
    return r;
}

static void update(int node, int l, int r, int ql, int qr) {
    if (segMax[node] <= 1) return;
    if (l == r) {
        ll v = isqrtll(segMax[node]);
        segSum[node] = v;
        segMax[node] = v;
        return;
    }
    int mid = (l + r) >> 1;
    if (ql <= mid) update(node << 1, l, mid, ql, qr);
    if (qr > mid) update(node << 1 | 1, mid + 1, r, ql, qr);
    segSum[node] = segSum[node << 1] + segSum[node << 1 | 1];
    segMax[node] = max(segMax[node << 1], segMax[node << 1 | 1]);
}

static ll query(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return segSum[node];
    int mid = (l + r) >> 1;
    ll res = 0;
    if (ql <= mid) res += query(node << 1, l, mid, ql, qr);
    if (qr > mid) res += query(node << 1 | 1, mid + 1, r, ql, qr);
    return res;
}

int main() {
    int N, caseNo = 0;
    while (scanf("%d", &N) == 1) {
        caseNo++;
        segN = 1;
        while (segN < N) segN <<= 1;
        segSum.assign(2 * segN, 0);
        segMax.assign(2 * segN, 0);
        for (int i = 0; i < N; i++) {
            ll v;
            scanf("%lld", &v);
            segSum[segN + i] = v;
            segMax[segN + i] = v;
        }
        for (int i = segN - 1; i >= 1; i--) {
            segSum[i] = segSum[i << 1] + segSum[i << 1 | 1];
            segMax[i] = max(segMax[i << 1], segMax[i << 1 | 1]);
        }
        printf("Case #%d:\n", caseNo);
        int M;
        scanf("%d", &M);
        for (int i = 0; i < M; i++) {
            int type, x, y;
            scanf("%d %d %d", &type, &x, &y);
            if (x > y) swap(x, y);
            if (type == 0) {
                update(1, 1, segN, x, y);
            } else {
                printf("%lld\n", query(1, 1, segN, x, y));
            }
        }
        printf("\n");
    }
    return 0;
}
