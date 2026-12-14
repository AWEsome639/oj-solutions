#include <bits/stdc++.h>
using namespace std;

const int N = 500005;
int n, m;
int a[N];
int b[N]; /* suffix sum b[i] = sum of t[i..n] */
int cnt[2 * N];
int zpos[N], zcnt;

struct Rec { int x, id; };
Rec pool[N];
int start[2 * N], ql[2 * N], qr[2 * N];

void qpush(int v, Rec rec) {
    while (ql[v] <= qr[v] && rec.x < pool[qr[v]].x) qr[v]--;
    pool[++qr[v]] = rec;
}

void qget(int v, int now, Rec &ans) {
    while (ql[v] <= qr[v] && pool[ql[v]].id < now) ql[v]++;
    if (ql[v] <= qr[v] && pool[ql[v]].x < ans.x) ans = pool[ql[v]];
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++) {
        scanf("%d%d", &a[i], &b[i]);
        b[i] = b[i] ? 1 : -1;
    }
    b[n + 1] = 0;
    for (int i = n; i >= 1; i--) b[i] += b[i + 1];

    int tot = 0;
    for (int i = 1; i <= n; i++) {
        cnt[b[i + 1] + n]++;
        if (b[i] == 0) tot++;
    }

    int d;
    if (b[1] == 0) d = (tot < m) ? 1 : 0;
    else d = (abs(b[1]) - 1) / m + 1;

    for (int v = 0; v <= 2 * n; v++) start[v + 1] = start[v] + cnt[v];
    for (int v = 0; v <= 2 * n; v++) {
        ql[v] = start[v];
        qr[v] = start[v] - 1;
    }

    if (d == 0) {
        for (int i = 1; i <= n; i++)
            if (b[i + 1] == 0) zpos[++zcnt] = i;
        int now = 1, j = 1;
        for (int i = 1; i < m; i++) {
            while (zcnt - j >= m - i) {
                qpush(n, Rec{a[zpos[j]], zpos[j]});
                j++;
            }
            Rec ans{N, 0};
            qget(n, now, ans);
            printf("%d ", ans.x);
            now = ans.id + 1;
        }
        printf("%d\n", a[n]);
        return 0;
    }

    int now = 1, remain = m, r = 1;
    while (n - r >= remain - 1) {
        qpush(b[r + 1] + n, Rec{a[r], r});
        r++;
    }
    while (remain > 1) {
        Rec ans{N, 0};
        int x = b[now] + n;
        int lo = max(0, x - d);
        int hi = min(2 * n, x + d);
        for (int v = lo; v <= hi; v++) {
            if (abs(v - n) <= (remain - 1) * d) qget(v, now, ans);
        }
        printf("%d ", ans.x);
        now = ans.id + 1;
        remain--;
        if (n - r >= remain - 1) {
            qpush(b[r + 1] + n, Rec{a[r], r});
            r++;
        }
    }
    printf("%d\n", a[n]);
    return 0;
}
