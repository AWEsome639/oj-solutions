#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int r; long long m;
        cin >> r >> m;
        vector<long double> l(r), t(r);
        for (int i = 0; i < r; i++) { string a, b; cin >> a >> b; l[i] = stold(a); t[i] = stold(b); }
        long double S = (long double)m / 2.0L;
        vector<long double> sl = l, stt = t;
        sort(sl.begin(), sl.end());
        sort(stt.begin(), stt.end());
        vector<long double> preL(r + 1, 0), preT(r + 1, 0);
        for (int i = 0; i < r; i++) { preL[i + 1] = preL[i] + sl[i] * sl[i]; preT[i + 1] = preT[i] + stt[i] * stt[i]; }
        auto minSum = [&](long double a) -> long double {
            int p = upper_bound(sl.begin(), sl.end(), a) - sl.begin();
            return (preL[r] - preL[p]) + (long double)p * a * a;
        };
        auto checkMin = [&](long double D) -> bool {
            long double Lmax = sl.back(), Tmin = stt.front();
            long double lo = max((long double)0, Lmax - D), hi = Tmin;
            if (lo > hi + 1e-14L) return false;
            auto maxSum = [&](long double a) -> long double {
                long double x = a + D;
                int qq = upper_bound(stt.begin(), stt.end(), x) - stt.begin();
                return preT[qq] + (long double)(r - qq) * x * x;
            };
            const long double EPS = 1e-9L;
            if (maxSum(hi) + EPS < S) return false;
            if (minSum(lo) - EPS > S) return false;
            long double lo1 = lo, hi1 = hi;
            for (int it = 0; it < 80; it++) {
                long double mid = (lo1 + hi1) / 2;
                if (maxSum(mid) >= S) hi1 = mid; else lo1 = mid;
            }
            long double a1 = hi1;
            long double lo2 = lo, hi2 = hi;
            for (int it = 0; it < 80; it++) {
                long double mid = (lo2 + hi2) / 2;
                if (minSum(mid) <= S) lo2 = mid; else hi2 = mid;
            }
            long double a2 = lo2;
            return a1 <= a2 + 1e-9L;
        };
        long double Smin = preL[r], Smax = preT[r];
        long double slackMin = S - Smin, slackMax = Smax - S;
        vector<int> ord(r); iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int a, int b) { return l[a] < l[b]; });
        vector<long double> sortedL(r);
        for (int i = 0; i < r; i++) sortedL[i] = l[ord[i]];
        const long double NEG = -1e100L;
        vector<pair<long double,int>> suf1(r + 1), suf2(r + 1);
        suf1[r] = {NEG, -1}; suf2[r] = {NEG, -1};
        for (int i = r - 1; i >= 0; i--) {
            pair<long double,int> cur = {t[ord[i]], ord[i]};
            auto a1 = suf1[i + 1], a2 = suf2[i + 1];
            if (cur.first >= a1.first) { suf1[i] = cur; suf2[i] = a1; }
            else if (cur.first >= a2.first) { suf1[i] = a1; suf2[i] = cur; }
            else { suf1[i] = a1; suf2[i] = a2; }
        }
        auto checkMax = [&](long double D) -> bool {
            if (D <= 0) return true;
            const long double EPS = 1e-9L;
            for (int j = 0; j < r; j++) {
                long double ljD = l[j] + D;
                long double c2 = ljD * ljD - slackMin;
                long double C = c2 > 0 ? sqrtl(c2) : 0.0L;
                long double f2 = t[j] * t[j] - slackMax;
                long double F = ljD;
                if (f2 > 0) { long double v = D + sqrtl(f2); if (v > F) F = v; }
                int p = lower_bound(sortedL.begin(), sortedL.end(), C - EPS) - sortedL.begin();
                if (p >= r) continue;
                long double best = (suf1[p].second != j) ? suf1[p].first : suf2[p].first;
                if (best >= F - EPS) return true;
            }
            return false;
        };
        auto solveMin = [&]() -> long double {
            long double lo = 0, hi = 100;
            for (int it = 0; it < 70; it++) { long double mid = (lo + hi) / 2; if (checkMin(mid)) hi = mid; else lo = mid; }
            return hi;
        };
        auto solveMax = [&]() -> long double {
            long double lo = 0, hi = 100;
            for (int it = 0; it < 70; it++) { long double mid = (lo + hi) / 2; if (checkMax(mid)) lo = mid; else hi = mid; }
            return lo;
        };
        long double dmin = solveMin(), dmax = solveMax();
        printf("%.2Lf %.2Lf\n", dmin + 1e-9L, dmax + 1e-9L);
    }
    return 0;
}
