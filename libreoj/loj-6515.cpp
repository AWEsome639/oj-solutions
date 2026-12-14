#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll NEG = -(1LL << 60);
static const int MAXP = 505;
static const int MAXM = 50005;

int P;
ll baseDp[MAXP];
ll sp[10][MAXP];
int lg2_[MAXP];

struct Item { int w; ll v; ll *dp; };
struct Stack {
    vector<Item> a;
    void clearAll() {
        for (size_t i = 0; i < a.size(); i++) delete[] a[i].dp;
        a.clear();
    }
};
Stack st[2];

void pushItem(int k, int w, ll v) {
    w %= P; if (w < 0) w += P;
    ll tmp[MAXP];
    if (st[k].a.empty()) {
        for (int i = 0; i < P; i++) tmp[i] = baseDp[i];
    } else {
        memcpy(tmp, st[k].a.back().dp, sizeof(ll) * P);
    }
    ll *nd = new ll[P];
    memcpy(nd, tmp, sizeof(ll) * P);
    for (int i = 0; i < P; i++) {
        if (tmp[i] == NEG) continue;
        int to = (i + w) % P;
        ll val = tmp[i] + v;
        if (val > nd[to]) nd[to] = val;
    }
    Item it; it.w = w; it.v = v; it.dp = nd;
    st[k].a.push_back(it);
}

void rebalance(int k) {
    int o = k ^ 1;
    int num = (int)st[o].a.size();
    if (num == 0) return;
    vector<int> ow(num); vector<ll> ov(num);
    for (int i = 0; i < num; i++) { ow[i] = st[o].a[i].w; ov[i] = st[o].a[i].v; }
    st[0].clearAll();
    st[1].clearAll();
    int mid = (num + 1) >> 1;
    // target stack k: bottom->top = ow[mid-1], ow[mid-2], ..., ow[1]
    for (int idx = mid - 1; idx >= 1; idx--) pushItem(k, ow[idx], ov[idx]);
    // other stack o: bottom->top = ow[mid], ..., ow[num-1]
    for (int idx = mid; idx < num; idx++) pushItem(o, ow[idx], ov[idx]);
}

void delTop(int k) {
    if (!st[k].a.empty()) {
        Item it = st[k].a.back();
        delete[] it.dp;
        st[k].a.pop_back();
        return;
    }
    rebalance(k);
}

static inline ll rangeMax(int l, int r) {
    int k = lg2_[r - l + 1];
    ll a = sp[k][l], b = sp[k][r - (1 << k) + 1];
    return a > b ? a : b;
}

ll queryRange(int l, int r) {
    const ll *A = st[0].a.empty() ? baseDp : st[0].a.back().dp;
    const ll *B = st[1].a.empty() ? baseDp : st[1].a.back().dp;
    for (int i = 0; i < P; i++) sp[0][i] = A[i];
    for (int k = 1; (1 << k) <= P; k++) {
        int half = 1 << (k - 1);
        int len = 1 << k;
        for (int i = 0; i + len <= P; i++) {
            ll x = sp[k - 1][i], y = sp[k - 1][i + half];
            sp[k][i] = x > y ? x : y;
        }
    }
    ll ans = NEG;
    for (int i = 0; i < P; i++) {
        if (B[i] == NEG) continue;
        int Lm = (l - i) % P; if (Lm < 0) Lm += P;
        int Rm = (r - i) % P; if (Rm < 0) Rm += P;
        ll cur;
        if (Lm <= Rm) cur = rangeMax(Lm, Rm);
        else {
            ll x = rangeMax(Lm, P - 1), y = rangeMax(0, Rm);
            cur = x > y ? x : y;
        }
        if (cur == NEG) continue;
        if (cur + B[i] > ans) ans = cur + B[i];
    }
    return ans == NEG ? -1 : ans;
}

int main() {
    int testId;
    if (scanf("%d", &testId) != 1) return 0;
    int m;
    if (scanf("%d %d", &m, &P) != 2) return 0;
    for (int i = 0; i < P; i++) baseDp[i] = NEG;
    baseDp[0] = 0;
    lg2_[1] = 0;
    for (int i = 2; i < MAXP; i++) lg2_[i] = lg2_[i >> 1] + 1;
    string out;
    char cmd[8];
    for (int op = 0; op < m; op++) {
        scanf("%s", cmd);
        if (cmd[0] == 'I') {
            long long w, v; scanf("%lld %lld", &w, &v);
            int wm = (int)(w % P); if (wm < 0) wm += P;
            if (cmd[1] == 'F') pushItem(0, wm, v);
            else pushItem(1, wm, v);
        } else if (cmd[0] == 'D') {
            if (cmd[1] == 'F') delTop(0);
            else delTop(1);
        } else { // QU
            int l, r; scanf("%d %d", &l, &r);
            ll ans = queryRange(l, r);
            char buf[32];
            int len = snprintf(buf, sizeof(buf), "%lld\n", ans);
            out.append(buf, len);
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
