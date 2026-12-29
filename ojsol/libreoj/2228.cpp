#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

const int MAXN = 100005;
int N, Q;
ll L, R;
struct Inst { int op; ll a; } inst[MAXN];
struct Qry { ll x; int id; } q[MAXN];
ll X[MAXN], ans[MAXN];

namespace Seg {
#define ls i << 1
#define rs i << 1 | 1
int Lf[MAXN * 4], Rf[MAXN * 4];
lll mn[MAXN * 4], mx[MAXN * 4], l1[MAXN * 4], l2[MAXN * 4], l3[MAXN * 4];

void pup(int i) { mn[i] = mn[ls]; mx[i] = mx[rs]; }

// v -> k1*v + k2*X0 + k3
void pnow(int i, lll k1, lll k2, lll k3) {
    mn[i] = k1 * mn[i] + k2 * X[Lf[i]] + k3;
    mx[i] = k1 * mx[i] + k2 * X[Rf[i]] + k3;
    l2[i] = l2[i] * k1 + k2;
    l3[i] = l3[i] * k1 + k3;
    l1[i] *= k1;
}

void pdown(int i) {
    pnow(ls, l1[i], l2[i], l3[i]);
    pnow(rs, l1[i], l2[i], l3[i]);
    l1[i] = 1; l2[i] = 0; l3[i] = 0;
}

void build(int i, int l, int r) {
    Lf[i] = l; Rf[i] = r; l1[i] = 1; l2[i] = l3[i] = 0;
    if (l == r) { mn[i] = mx[i] = X[l]; return; }
    int mid = (l + r) >> 1;
    build(ls, l, mid); build(rs, mid + 1, r);
    pup(i);
}

// all values < L form a prefix; cover that prefix with L
void clipLow(int i) {
    if (Lf[i] == Rf[i]) { pnow(i, 0, 0, (lll)L); return; }
    pdown(i);
    if (mn[rs] < L) { pnow(ls, 0, 0, (lll)L); clipLow(rs); }
    else clipLow(ls);
    pup(i);
}

// all values > R form a suffix; cover that suffix with R
void clipHigh(int i) {
    if (Lf[i] == Rf[i]) { pnow(i, 0, 0, (lll)R); return; }
    pdown(i);
    if (mx[ls] > R) { pnow(rs, 0, 0, (lll)R); clipHigh(ls); }
    else clipHigh(rs);
    pup(i);
}

void collect(int i) {
    if (Lf[i] == Rf[i]) { ans[q[Lf[i]].id] = (ll)mx[i]; return; }
    pdown(i);
    collect(ls); collect(rs);
}
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> L >> R;
    for (int i = 1; i <= N; ++i) {
        char c; cin >> c >> inst[i].a;
        if (c == '+') inst[i].op = 1;
        else if (c == '-') inst[i].op = 2;
        else if (c == '*') inst[i].op = 3;
        else inst[i].op = 4;
    }
    cin >> Q;
    for (int i = 1; i <= Q; ++i) { cin >> q[i].x; q[i].id = i; }
    sort(q + 1, q + Q + 1, [](const Qry &a, const Qry &b) { return a.x < b.x; });
    for (int i = 1; i <= Q; ++i) X[i] = q[i].x;
    Seg::build(1, 1, Q);
    for (int i = 1; i <= N; ++i) {
        ll a = inst[i].a;
        if (inst[i].op == 1) Seg::pnow(1, 1, 0, (lll)a);
        else if (inst[i].op == 2) Seg::pnow(1, 1, 0, -(lll)a);
        else if (inst[i].op == 3) Seg::pnow(1, (lll)a, 0, 0);
        else Seg::pnow(1, 1, (lll)a, 0);
        if (Seg::mn[1] < L) Seg::clipLow(1);
        if (Seg::mx[1] > R) Seg::clipHigh(1);
    }
    Seg::collect(1);
    for (int i = 1; i <= Q; ++i) cout << ans[i] << '\n';
    return 0;
}
