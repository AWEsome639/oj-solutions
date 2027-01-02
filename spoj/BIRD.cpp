#include <bits/stdc++.h>
using namespace std;

int main() {
    int C;
    scanf("%d", &C);
    for (int cs = 1; cs <= C; ++cs) {
        int N;
        scanf("%d", &N);
        vector<pair<long long,long long>> birds, nots;
        for (int i = 0; i < N; ++i) {
            long long h, w; char t[16], t2[16];
            scanf("%lld %lld %s", &h, &w, t);
            if (t[0] == 'N') { scanf("%s", t2); nots.push_back({h, w}); }
            else birds.push_back({h, w});
        }
        int M;
        scanf("%d", &M);
        vector<pair<long long,long long>> probes(M);
        for (int i = 0; i < M; ++i) {
            scanf("%lld %lld", &probes[i].first, &probes[i].second);
        }

        bool hasB = !birds.empty();
        long long bhL = 0, bhR = 0, bwL = 0, bwR = 0;
        if (hasB) {
            bhL = bhR = birds[0].first;
            bwL = bwR = birds[0].second;
            for (auto &b : birds) {
                bhL = min(bhL, b.first);  bhR = max(bhR, b.first);
                bwL = min(bwL, b.second); bwR = max(bwR, b.second);
            }
        }

        long long HLo = LLONG_MIN, HHi = LLONG_MAX;
        long long WLo = LLONG_MIN, WHi = LLONG_MAX;

        if (hasB) {
            // HLo = max feasible hL
            vector<long long> cL = {0LL, bhL};
            for (auto &n : nots) { cL.push_back(n.first); cL.push_back(n.first + 1); }
            sort(cL.begin(), cL.end()); cL.erase(unique(cL.begin(), cL.end()), cL.end());
            for (long long x : cL) {
                if (x > bhL) continue;
                long long mn = LLONG_MAX; bool any = false;
                for (auto &n : nots) {
                    if (n.first >= x && bwL <= n.second && n.second <= bwR) {
                        any = true; mn = min(mn, n.first);
                    }
                }
                if (!any || bhR < mn) HLo = max(HLo, x);
            }
            // HHi = min feasible hR
            vector<long long> cR = {bhR};
            for (auto &n : nots) { cR.push_back(n.first); cR.push_back(n.first - 1); }
            sort(cR.begin(), cR.end()); cR.erase(unique(cR.begin(), cR.end()), cR.end());
            for (long long y : cR) {
                if (y < bhR) continue;
                long long mx = LLONG_MIN; bool any = false;
                for (auto &n : nots) {
                    if (n.first <= y && bwL <= n.second && n.second <= bwR) {
                        any = true; mx = max(mx, n.first);
                    }
                }
                if (!any || mx < bhL) HHi = min(HHi, y);
            }
            // WLo = max feasible wL
            vector<long long> cWL = {0LL, bwL};
            for (auto &n : nots) { cWL.push_back(n.second); cWL.push_back(n.second + 1); }
            sort(cWL.begin(), cWL.end()); cWL.erase(unique(cWL.begin(), cWL.end()), cWL.end());
            for (long long x : cWL) {
                if (x > bwL) continue;
                long long mn = LLONG_MAX; bool any = false;
                for (auto &n : nots) {
                    if (n.second >= x && bhL <= n.first && n.first <= bhR) {
                        any = true; mn = min(mn, n.second);
                    }
                }
                if (!any || bwR < mn) WLo = max(WLo, x);
            }
            // WHi = min feasible wR
            vector<long long> cWR = {bwR};
            for (auto &n : nots) { cWR.push_back(n.second); cWR.push_back(n.second - 1); }
            sort(cWR.begin(), cWR.end()); cWR.erase(unique(cWR.begin(), cWR.end()), cWR.end());
            for (long long y : cWR) {
                if (y < bwR) continue;
                long long mx = LLONG_MIN; bool any = false;
                for (auto &n : nots) {
                    if (n.second <= y && bhL <= n.first && n.first <= bhR) {
                        any = true; mx = max(mx, n.second);
                    }
                }
                if (!any || mx < bwL) WHi = min(WHi, y);
            }
        }

        printf("Case #%d:\n", cs);
        for (auto &p : probes) {
            long long h = p.first, w = p.second;
            long long hLo, hHi, wLo, wHi;
            if (hasB) {
                hLo = min(bhL, h); hHi = max(bhR, h);
                wLo = min(bwL, w); wHi = max(bwR, w);
            } else {
                hLo = h; hHi = h; wLo = w; wHi = w;
            }
            bool notBird = false;
            for (auto &n : nots) {
                if (hLo <= n.first && n.first <= hHi &&
                    wLo <= n.second && n.second <= wHi) {
                    notBird = true; break;
                }
            }
            if (notBird) {
                printf("NOT BIRD\n");
            } else if (hasB && HLo <= h && h <= HHi && WLo <= w && w <= WHi) {
                printf("BIRD\n");
            } else {
                printf("UNKNOWN\n");
            }
        }
    }
    return 0;
}
