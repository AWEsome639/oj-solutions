#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 400005;
const int LOG = 20;

int n, q;
ll c[MAXN];
ll s[MAXN];
int prv[MAXN];
int endAt[MAXN];
int up[LOG][MAXN];

int segMax[4 * MAXN];

void build(int o, int l, int r) {
    if (l == r) {
        segMax[o] = prv[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(o << 1, l, mid);
    build(o << 1 | 1, mid + 1, r);
    segMax[o] = max(segMax[o << 1], segMax[o << 1 | 1]);
}

int findFirst(int o, int l, int r, int ql, int th) {
    if (r < ql || segMax[o] < th) return -1;
    if (l == r) return l;
    int mid = (l + r) >> 1;
    int res = findFirst(o << 1, l, mid, ql, th);
    if (res == -1) res = findFirst(o << 1 | 1, mid + 1, r, ql, th);
    return res;
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%lld", &c[i]);
    s[0] = 0;
    for (int i = 1; i <= n; i++) s[i] = s[i - 1] + c[i];
    unordered_map<ll, int> last;
    last.reserve(n * 2);
    last[s[0]] = 0;
    for (int r = 1; r <= n; r++) {
        auto it = last.find(s[r]);
        prv[r] = (it == last.end()) ? -1 : it->second;
        last[s[r]] = r;
    }
    build(1, 1, n);
    endAt[n + 1] = n + 1;
    for (int i = 1; i <= n; i++) {
        int r = findFirst(1, 1, n, i, i - 1);
        endAt[i] = (r == -1) ? n + 1 : r;
    }
    for (int i = 1; i <= n + 1; i++) up[0][i] = endAt[i];
    for (int k = 1; k < LOG; k++) {
        for (int i = 1; i <= n + 1; i++) {
            int e = up[k - 1][i];
            up[k][i] = (e > n) ? n + 1 : up[k - 1][e + 1];
        }
    }
    scanf("%d", &q);
    while (q--) {
        int L, R;
        scanf("%d %d", &L, &R);
        int p = L, ans = 0;
        for (int k = LOG - 1; k >= 0; k--) {
            int e = up[k][p];
            if (e <= n && e <= R) {
                p = e + 1;
                ans += (1 << k);
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}
// Time: O((n + q) log n), Memory: O(n log n)
