// UOJ #712 简单数据结构 —— 朴素版（正确优先，subtask1 全过；无 op2 时用离线 BIT）
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
const int MAXN = 200005;
int n, q;
ll a[MAXN];
int op[MAXN];
ll V[MAXN];
int L[MAXN], R[MAXN];

struct BIT {
    ll t[MAXN]; int N;
    void init(int n) { N = n; for (int i = 0; i <= n + 1; i++) t[i] = 0; }
    void add(int i, ll v) { for (; i <= N; i += i & -i) t[i] += v; }
    ll sum(int i) const { ll s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
    ll range(int l, int r) const { return sum(r) - sum(l - 1); }
};

int main() {
    if (scanf("%d %d", &n, &q) != 2) abort();
    for (int i = 1; i <= n; i++) if (scanf("%lld", &a[i]) != 1) abort();
    bool has2 = false;
    for (int k = 1; k <= q; k++) {
        if (scanf("%d", &op[k]) != 1) abort();
        if (op[k] == 1) { if (scanf("%lld", &V[k]) != 1) abort(); }
        else if (op[k] == 2) { has2 = true; }
        else { if (scanf("%d %d", &L[k], &R[k]) != 2) abort(); }
    }
    if (!has2) {
        // min(B_i, m), m 单调不增：每个元素一旦被 cap 就永远 cap
        vector<int> idx(n);
        for (int i = 0; i < n; i++) idx[i] = i + 1;
        sort(idx.begin(), idx.end(), [](int x, int y) { return a[x] > a[y]; });
        BIT bitB, bitC; bitB.init(n); bitC.init(n);
        for (int i = 1; i <= n; i++) bitB.add(i, a[i]);
        int ptr = 0; ll m = (ll)4e18;
        for (int k = 1; k <= q; k++) {
            if (op[k] == 1) {
                if (V[k] >= m) continue;
                m = V[k];
                while (ptr < n && a[idx[ptr]] > m) {
                    int p = idx[ptr++];
                    bitB.add(p, -a[p]); bitC.add(p, 1);
                }
            } else {
                ll ans = bitB.range(L[k], R[k]) + m * bitC.range(L[k], R[k]);
                printf("%lld\n", ans);
            }
        }
    } else {
        for (int k = 1; k <= q; k++) {
            if (op[k] == 1) { ll v = V[k]; for (int i = 1; i <= n; i++) if (a[i] > v) a[i] = v; }
            else if (op[k] == 2) { for (int i = 1; i <= n; i++) a[i] += i; }
            else { ll s = 0; for (int i = L[k]; i <= R[k]; i++) s += a[i]; printf("%lld\n", s); }
        }
    }
    return 0;
}
