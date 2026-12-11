#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

static const int MAXN = 100005;

int n, m;
ll sv[MAXN << 2];   /* sum of v        */
ll si[MAXN << 2];   /* sum of v * i    */
ll sj[MAXN << 2];   /* sum of v * i^2  */
ll lz[MAXN << 2];
ll pre1[MAXN], pre2[MAXN];

struct Node {
    ll a, b, c;
};

void apply(int o, int l, int r, ll v) {
    sv[o] += v * (ll)(r - l + 1);
    si[o] += v * (pre1[r] - pre1[l - 1]);
    sj[o] += v * (pre2[r] - pre2[l - 1]);
    lz[o] += v;
}

void pushdown(int o, int l, int r) {
    if (lz[o] == 0) return;
    int mid = (l + r) >> 1;
    apply(o << 1, l, mid, lz[o]);
    apply(o << 1 | 1, mid + 1, r, lz[o]);
    lz[o] = 0;
}

void update(int o, int l, int r, int ql, int qr, ll v) {
    if (ql <= l && r <= qr) {
        apply(o, l, r, v);
        return;
    }
    pushdown(o, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(o << 1, l, mid, ql, qr, v);
    if (qr > mid) update(o << 1 | 1, mid + 1, r, ql, qr, v);
    sv[o] = sv[o << 1] + sv[o << 1 | 1];
    si[o] = si[o << 1] + si[o << 1 | 1];
    sj[o] = sj[o << 1] + sj[o << 1 | 1];
}

Node query(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        Node t;
        t.a = sv[o];
        t.b = si[o];
        t.c = sj[o];
        return t;
    }
    pushdown(o, l, r);
    int mid = (l + r) >> 1;
    if (qr <= mid) return query(o << 1, l, mid, ql, qr);
    if (ql > mid) return query(o << 1 | 1, mid + 1, r, ql, qr);
    Node x = query(o << 1, l, mid, ql, qr);
    Node y = query(o << 1 | 1, mid + 1, r, ql, qr);
    Node z;
    z.a = x.a + y.a;
    z.b = x.b + y.b;
    z.c = x.c + y.c;
    return z;
}

lll gcd128(lll a, lll b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) {
        lll t = a % b;
        a = b;
        b = t;
    }
    return a;
}

void print128(lll x) {
    if (x == 0) {
        putchar('0');
        return;
    }
    if (x < 0) {
        putchar('-');
        x = -x;
    }
    char s[50];
    int k = 0;
    while (x > 0) {
        s[k++] = (char)('0' + (int)(x % 10));
        x /= 10;
    }
    while (k > 0) putchar(s[--k]);
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) {
        pre1[i] = pre1[i - 1] + (ll)i;
        pre2[i] = pre2[i - 1] + (ll)i * (ll)i;
    }
    while (m--) {
        char op[4];
        if (scanf("%s", op) != 1) break;
        int l, r;
        scanf("%d %d", &l, &r);
        if (op[0] == 'C') {
            ll v;
            scanf("%lld", &v);
            if (l < r) update(1, 1, n - 1, l, r - 1, v);
        } else {
            if (l >= r || n < 2) {
                puts("0/1");
                continue;
            }
            Node t = query(1, 1, n - 1, l, r - 1);
            lll num = 2 * ((lll)(r - 1 + l) * t.b + (lll)((ll)r - (ll)l * (ll)r) * t.a - (lll)t.c);
            lll den = (lll)(r - l + 1) * (lll)(r - l);
            lll g = gcd128(num, den);
            if (g == 0) g = 1;
            num /= g;
            den /= g;
            print128(num);
            putchar('/');
            print128(den);
            putchar('\n');
        }
    }
    return 0;
}
