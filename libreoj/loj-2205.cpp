#include <bits/stdc++.h>
using namespace std;

const int N = 71;
const int INF = 1e9;

int n;
int a[N][N], b[N][N], w[N][N];
int lx[N], ly[N], tg[N], to[N];
bool vx[N], vy[N];

struct Vec { int x, y; };
Vec operator-(const Vec &a, const Vec &b) { return {a.x - b.x, a.y - b.y}; }
int cross(const Vec &a, const Vec &b) { return a.x * b.y - a.y * b.x; }

bool dfs(int u) {
    vx[u] = true;
    for (int v = 1; v <= n; ++v) {
        if (vy[v]) continue;
        int e = lx[u] + ly[v] - w[u][v];
        if (e == 0) {
            vy[v] = true;
            if (!to[v] || dfs(to[v])) {
                to[v] = u;
                return true;
            }
        } else if (e < tg[v]) {
            tg[v] = e;
        }
    }
    return false;
}

// minimize x * sumA + y * sumB; return the (sumA, sumB) of the matching
Vec KM(int x, int y) {
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            w[i][j] = -(x * a[i][j] + y * b[i][j]);

    for (int i = 1; i <= n; ++i) {
        lx[i] = -INF;
        ly[i] = 0;
        to[i] = 0;
        for (int j = 1; j <= n; ++j)
            lx[i] = max(lx[i], w[i][j]);
    }

    for (int i = 1; i <= n; ++i) {
        while (true) {
            fill(vx + 1, vx + n + 1, false);
            fill(vy + 1, vy + n + 1, false);
            fill(tg + 1, tg + n + 1, INF);
            if (dfs(i)) break;
            int d = INF;
            for (int j = 1; j <= n; ++j)
                if (!vy[j]) d = min(d, tg[j]);
            for (int j = 1; j <= n; ++j) {
                if (vx[j]) lx[j] -= d;
                if (vy[j]) ly[j] += d;
                else tg[j] -= d;
            }
        }
    }

    Vec res = {0, 0};
    for (int j = 1; j <= n; ++j) {
        int i = to[j];
        res.x += a[i][j];
        res.y += b[i][j];
    }
    return res;
}

long long ans;

void QH(const Vec &L, const Vec &D) {
    Vec P = KM(L.y - D.y, D.x - L.x);
    ans = min(ans, (long long)P.x * P.y);
    if (cross(D - L, P - L) < 0) {
        QH(L, P);
        QH(P, D);
    }
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> a[i][j];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> b[i][j];

    Vec L = KM(1, 0);
    Vec D = KM(0, 1);
    ans = min((long long)L.x * L.y, (long long)D.x * D.y);
    QH(L, D);
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
