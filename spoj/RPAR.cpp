#include <cstdio>
#include <cstring>

static const int MD = 10007;
static const int MAXN = 100005;

static int p1[MAXN], p2[MAXN];
static int sum[4 * MAXN], la[4 * MAXN], lb[4 * MAXN], lc[4 * MAXN];

static int gsum1(int l, int r) { int v = p1[r] - (l ? p1[l - 1] : 0); return v < 0 ? v + MD : v; }
static int gsum2(int l, int r) { int v = p2[r] - (l ? p2[l - 1] : 0); return v < 0 ? v + MD : v; }

static void apply(int node, int l, int r, int a, int b, int c) {
    long long add = (long long)a * gsum2(l, r) % MD + (long long)b * gsum1(l, r) % MD + (long long)c * (r - l + 1) % MD;
    add %= MD;
    sum[node] = (int)((sum[node] + add) % MD);
    la[node] = (la[node] + a) % MD;
    lb[node] = (lb[node] + b) % MD;
    lc[node] = (lc[node] + c) % MD;
}

static void push(int node, int l, int r) {
    if (la[node] == 0 && lb[node] == 0 && lc[node] == 0) return;
    int mid = (l + r) >> 1;
    apply(2 * node, l, mid, la[node], lb[node], lc[node]);
    apply(2 * node + 1, mid + 1, r, la[node], lb[node], lc[node]);
    la[node] = lb[node] = lc[node] = 0;
}

static void update(int node, int l, int r, int ql, int qr, int a, int b, int c) {
    if (ql <= l && r <= qr) { apply(node, l, r, a, b, c); return; }
    push(node, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(2 * node, l, mid, ql, qr, a, b, c);
    if (qr > mid) update(2 * node + 1, mid + 1, r, ql, qr, a, b, c);
    sum[node] = (sum[2 * node] + sum[2 * node + 1]) % MD;
}

static int query(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return sum[node];
    push(node, l, r);
    int mid = (l + r) >> 1, res = 0;
    if (ql <= mid) res += query(2 * node, l, mid, ql, qr);
    if (qr > mid) res += query(2 * node + 1, mid + 1, r, ql, qr);
    return res % MD;
}

int main() {
    p1[0] = 0; p2[0] = 0;
    for (int i = 1; i < MAXN; i++) {
        p1[i] = (p1[i - 1] + i % MD) % MD;
        p2[i] = (int)((p2[i - 1] + (long long)(i % MD) * (i % MD)) % MD);
    }
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    memset(sum, 0, sizeof(int) * 4 * (n + 2));
    memset(la, 0, sizeof(int) * 4 * (n + 2));
    memset(lb, 0, sizeof(int) * 4 * (n + 2));
    memset(lc, 0, sizeof(int) * 4 * (n + 2));
    while (m-- > 0) {
        int t;
        if (scanf("%d", &t) != 1) break;
        if (t == 0) {
            int x0, x1, a, b, c;
            scanf("%d %d %d %d %d", &x0, &x1, &a, &b, &c);
            update(1, 0, n - 1, x0, x1, a % MD, b % MD, c % MD);
        } else {
            int x0, x1;
            scanf("%d %d", &x0, &x1);
            printf("%d\n", query(1, 0, n - 1, x0, x1));
        }
    }
    return 0;
}
