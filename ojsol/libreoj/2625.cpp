#include <bits/stdc++.h>
using namespace std;

const int MAXT = 50000;
const int MAXN = 100005;

double k[MAXN], b[MAXN];
int tr[4 * MAXT + 10];
int cnt = 0;

inline double f(int i, int x) {
    if (i == 0) return 0.0;
    return k[i] * (double)(x - 1) + b[i];
}

void ins(int id, int l, int r, int cur) {
    int mid = (l + r) >> 1;
    bool lef = f(cur, l) > f(tr[id], l);
    bool midb = f(cur, mid) > f(tr[id], mid);
    bool rig = f(cur, r) > f(tr[id], r);
    if (midb) swap(tr[id], cur);
    if (l == r) return;
    if (lef != midb) ins(id << 1, l, mid, cur);
    else if (rig != midb) ins(id << 1 | 1, mid + 1, r, cur);
}

double qry(int id, int l, int r, int x) {
    double res = f(tr[id], x);
    if (l == r) return res;
    int mid = (l + r) >> 1;
    if (x <= mid) res = max(res, qry(id << 1, l, mid, x));
    else res = max(res, qry(id << 1 | 1, mid + 1, r, x));
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    while (n--) {
        string op;
        cin >> op;
        if (op[0] == 'P') {
            double S, P;
            cin >> S >> P;
            ++cnt;
            k[cnt] = P;
            b[cnt] = S;
            ins(1, 1, MAXT, cnt);
        } else {
            int t;
            cin >> t;
            double ans = qry(1, 1, MAXT, t);
            if (ans < 0.0) ans = 0.0;
            cout << (long long)floor(ans / 100.0) << '\n';
        }
    }
    return 0;
}
