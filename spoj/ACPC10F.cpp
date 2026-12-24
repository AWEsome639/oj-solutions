#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Point { ll x, y, z; };

bool covers(vector<pair<ll,ll>> segs, ll H) {
    if (H <= 0) return true;
    if (segs.empty()) return false;
    sort(segs.begin(), segs.end());
    ll cur = 0;
    for (size_t i = 0; i < segs.size(); ++i) {
        ll l = max(0LL, segs[i].first);
        ll r = min(H, segs[i].second);
        if (l > r) continue;
        if (l > cur) return false;
        if (r > cur) cur = r;
        if (cur >= H) return true;
    }
    return cur >= H;
}

struct Solver {
    int n;
    ll Hx, Hy, Hz;
    vector<Point> p;
    vector<ll> xl, xr, yl, yr, zl, zr;
    vector<char> ok;

    bool checkZ(const vector<int>& act) {
        vector<pair<ll,ll>> segs;
        segs.reserve(act.size());
        for (int i : act) {
            if (zl[i] <= zr[i]) segs.push_back({zl[i], zr[i]});
        }
        return covers(segs, Hz);
    }

    bool checkYZ(const vector<int>& act) {
        vector<ll> ys;
        ys.reserve(2 * act.size() + 2);
        ys.push_back(0);
        ys.push_back(Hy);
        for (int i : act) {
            ys.push_back(yl[i]);
            ys.push_back(yr[i]);
        }
        sort(ys.begin(), ys.end());
        ys.erase(unique(ys.begin(), ys.end()), ys.end());

        vector<int> cur;
        cur.reserve(act.size());

        for (int i : act) if (yl[i] <= 0 && 0 <= yr[i]) cur.push_back(i);
        if (!checkZ(cur)) return false;

        for (size_t k = 0; k + 1 < ys.size(); ++k) {
            ll a = ys[k], b = ys[k + 1];
            if (a >= b) continue;
            cur.clear();
            for (int i : act) if (yl[i] < b && yr[i] > a) cur.push_back(i);
            if (!checkZ(cur)) return false;
        }

        cur.clear();
        for (int i : act) if (yl[i] <= Hy && Hy <= yr[i]) cur.push_back(i);
        return checkZ(cur);
    }

    bool feasible(ll D) {
        xl.assign(n, 0); xr.assign(n, 0);
        yl.assign(n, 0); yr.assign(n, 0);
        zl.assign(n, 0); zr.assign(n, 0);
        ok.assign(n, 1);
        vector<ll> xs;
        xs.reserve(2 * n + 2);
        xs.push_back(0);
        xs.push_back(Hx);
        for (int i = 0; i < n; ++i) {
            xl[i] = max(0LL, 2 * p[i].x - D);
            xr[i] = min(Hx, 2 * p[i].x + D);
            yl[i] = max(0LL, 2 * p[i].y - D);
            yr[i] = min(Hy, 2 * p[i].y + D);
            zl[i] = max(0LL, 2 * p[i].z - D);
            zr[i] = min(Hz, 2 * p[i].z + D);
            if (xl[i] > xr[i] || yl[i] > yr[i] || zl[i] > zr[i]) {
                ok[i] = 0;
                continue;
            }
            xs.push_back(xl[i]);
            xs.push_back(xr[i]);
        }
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());

        vector<int> act;
        act.reserve(n);

        for (int i = 0; i < n; ++i) if (ok[i] && xl[i] <= 0 && 0 <= xr[i]) act.push_back(i);
        if (!checkYZ(act)) return false;

        for (size_t k = 0; k + 1 < xs.size(); ++k) {
            ll a = xs[k], b = xs[k + 1];
            if (a >= b) continue;
            act.clear();
            for (int i = 0; i < n; ++i) if (ok[i] && xl[i] < b && xr[i] > a) act.push_back(i);
            if (!checkYZ(act)) return false;
        }

        act.clear();
        for (int i = 0; i < n; ++i) if (ok[i] && xl[i] <= Hx && Hx <= xr[i]) act.push_back(i);
        return checkYZ(act);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tc = 0;
    while (true) {
        int N;
        ll X, Y, Z;
        if (!(cin >> N >> X >> Y >> Z)) break;
        if (N == 0 && X == 0 && Y == 0 && Z == 0) break;
        Solver sol;
        sol.n = N;
        sol.Hx = 2 * X;
        sol.Hy = 2 * Y;
        sol.Hz = 2 * Z;
        sol.p.resize(N);
        for (int i = 0; i < N; ++i) cin >> sol.p[i].x >> sol.p[i].y >> sol.p[i].z;

        ll lo = 0, hi = 2 * max(X, max(Y, Z));
        while (lo < hi) {
            ll mid = (lo + hi) / 2;
            if (sol.feasible(mid)) hi = mid;
            else lo = mid + 1;
        }
        cout << ++tc << ". " << lo << "\n";
    }
    return 0;
}
