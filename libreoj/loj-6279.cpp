// LibreOJ #6279 数列分块入门 3
// 区间加 + 询问区间内「小于 c 的前驱」（比 c 小的最大元素），不存在输出 -1
#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long ll;
static const int MAXN = 100005;
static const int MAXB = 340;
static int n, B, nb;
static ll a[MAXN], lz[MAXB];
static vector<ll> srt[MAXB];
static void rebuild(int b) {
    int l = b * B, r = min(n, (b + 1) * B);
    srt[b].clear();
    for (int i = l; i < r; ++i) srt[b].push_back(a[i]);
    sort(srt[b].begin(), srt[b].end());
}
static void rangeAdd(int l, int r, ll c) {
    int bl = l / B, br = r / B;
    if (bl == br) { for (int i = l; i <= r; ++i) a[i] += c; rebuild(bl); return; }
    for (int i = l; i < (bl + 1) * B; ++i) a[i] += c;
    rebuild(bl);
    for (int b = bl + 1; b < br; ++b) lz[b] += c;
    for (int i = br * B; i <= r; ++i) a[i] += c;
    rebuild(br);
}
static const ll NEG = -(1LL << 62);
static ll queryPrev(int l, int r, ll c) {
    int bl = l / B, br = r / B;
    ll best = NEG;
    if (bl == br) {
        for (int i = l; i <= r; ++i) { ll v = a[i] + lz[bl]; if (v < c && v > best) best = v; }
        return best == NEG ? -1 : best;
    }
    for (int i = l; i < (bl + 1) * B; ++i) { ll v = a[i] + lz[bl]; if (v < c && v > best) best = v; }
    for (int b = bl + 1; b < br; ++b) {
        ll t = c - lz[b];                       // 找 < t 的最大值
        vector<ll>::iterator it = lower_bound(srt[b].begin(), srt[b].end(), t);
        if (it != srt[b].begin()) {
            ll v = *(it - 1) + lz[b];
            if (v > best) best = v;
        }
    }
    for (int i = br * B; i <= r; ++i) { ll v = a[i] + lz[br]; if (v < c && v > best) best = v; }
    return best == NEG ? -1 : best;
}
int main() {
    if (scanf("%d", &n) != 1) return 0;
    B = 1; while ((ll)B * B < n) ++B;
    nb = (n + B - 1) / B;
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    for (int b = 0; b < nb; ++b) { lz[b] = 0; rebuild(b); }
    for (int q = 0; q < n; ++q) {
        int opt, l, r; ll c;
        if (scanf("%d %d %d %lld", &opt, &l, &r, &c) != 4) break;
        --l; --r;
        if (l > r) { int t = l; l = r; r = t; }
        if (opt == 0) rangeAdd(l, r, c);
        else printf("%lld\n", queryPrev(l, r, c));
    }
    return 0;
}
