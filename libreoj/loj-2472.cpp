#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500010;

int N;
double K;
int cnt[MAXN], fa[MAXN], siz[MAXN], ans[MAXN], a[MAXN];

#define ls k << 1
#define rs k << 1 | 1

struct Node {
    int l, r, f, mn;
} T[MAXN << 2];

void update(int k) { T[k].mn = min(T[ls].mn, T[rs].mn); }
void add(int k, int val) { T[k].f += val; T[k].mn += val; }
void pushdown(int k) {
    if (!T[k].f) return;
    add(ls, T[k].f); add(rs, T[k].f);
    T[k].f = 0;
}
void Build(int k, int ll, int rr) {
    T[k] = Node{ll, rr, 0, 0};
    if (ll == rr) { T[k].mn = ll; return; }
    int mid = (ll + rr) >> 1;
    Build(ls, ll, mid); Build(rs, mid + 1, rr);
    update(k);
}
void IntervalAdd(int k, int ll, int rr, int val) {
    if (ll <= T[k].l && T[k].r <= rr) { add(k, val); return; }
    pushdown(k);
    int mid = (T[k].l + T[k].r) >> 1;
    if (ll <= mid) IntervalAdd(ls, ll, rr, val);
    if (rr > mid) IntervalAdd(rs, ll, rr, val);
    update(k);
}
int Query(int k, int sz) {
    if (T[k].l == T[k].r) return T[k].mn >= sz ? T[k].l : T[k].l + 1;
    pushdown(k);
    if (T[rs].mn >= sz) return Query(ls, sz);
    return Query(rs, sz);
}

int main() {
    if (scanf("%d %lf", &N, &K) != 2 || N < 1) return 0;   // EOF / empty input guard
    for (int i = 1; i <= N; ++i) {
        a[i] = 0;
        scanf("%d", &a[i]);
        int t = (int)floor(i / K);
        fa[i] = t;
        siz[i] = 1;
    }
    for (int i = N; i >= 0; --i) siz[fa[i]] += siz[i];
    Build(1, 1, N);
    sort(a + 1, a + N + 1, greater<int>());
    for (int i = N - 1; i >= 1; --i)
        cnt[i] = (a[i] == a[i + 1]) ? cnt[i + 1] + 1 : 0;
    for (int i = 1; i <= N; ++i) {
        if (fa[i] && fa[i] != fa[i - 1])
            IntervalAdd(1, ans[fa[i]], N, siz[fa[i]] - 1);
        int t = Query(1, siz[i]);
        t += cnt[t];
        cnt[t]++;
        t -= (cnt[t] - 1);
        ans[i] = t;
        IntervalAdd(1, t, N, -siz[i]);
    }
    for (int i = 1; i <= N; ++i) printf("%d ", a[ans[i]]);
    printf("\n");
    return 0;
}
// Time: O(n log n), Memory: O(n)
