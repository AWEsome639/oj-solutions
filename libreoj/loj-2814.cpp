#include <bits/stdc++.h>
using namespace std;

// LOJ 2814 / eJOI2018 Passports
// For one passport and a subset S of camps, f[S] = earliest day (noon) on
// which that passport is back in hand after all visas in S have been obtained.
// f[0] = 1 (earliest allowed application day).
// Two passports are independent; for P=2 enumerate the subset handled by
// passport 1 and give its complement to passport 2.

static const int INF = 0x3f3f3f3f;
int n, P;
vector<int> lft, rgt, tim;
vector<int> f, frm;
vector<array<int, 2> > answer;
vector<int> ordL, ordT;

// Reconstruct application passport/day for every camp in mask.
void restore(int mask, int passport) {
    if (mask == 0) return;
    int j = frm[mask];
    answer[j][0] = passport;
    answer[j][1] = f[mask] - tim[j];  // start day = completion day - t[j]
    restore(mask ^ (1 << j), passport);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n >> P)) return 0;
    lft.resize(n); rgt.resize(n); tim.resize(n);
    ordL.resize(n); ordT.resize(n);
    for (int i = 0; i < n; ++i) {
        int s, len, t;
        cin >> s >> len >> t;
        lft[i] = s;
        rgt[i] = s + len - 1;
        tim[i] = t;
        ordL[i] = ordT[i] = i;
    }

    sort(ordL.begin(), ordL.end(), [&](int a, int b) {
        if (lft[a] != lft[b]) return lft[a] < lft[b];
        return a < b;
    });
    sort(ordT.begin(), ordT.end(), [&](int a, int b) {
        if (tim[a] != tim[b]) return tim[a] < tim[b];
        return a < b;
    });

    int total = 1 << n;
    f.assign(total, INF);
    frm.assign(total, -1);
    answer.assign(n, {0, 0});
    f[0] = 1;

    for (int mask = 0; mask < total; ++mask) {
        if (f[mask] == INF) continue;
        long long now = f[mask];

        // p1: first trip (by increasing start) whose end is >= now.
        // p2: first already-in-mask trip (by increasing start) whose start >= now.
        int p1 = 0, p2 = 0;

        // Candidates are considered by nondecreasing t[j].  The earliest
        // legal application day only moves forward as t grows, so both
        // pointers are monotone during this scan.  (p1 and p2 are local to
        // this mask iteration: they start at 0 again for every new mask.)
        for (int idx = 0; idx < n; ++idx) {
            int j = ordT[idx];
            if (mask & (1 << j)) continue;

            while (true) {
                while (p1 < n && (long long)rgt[ordL[p1]] < now) ++p1;

                while (p2 < n) {
                    int k = ordL[p2];
                    if ((mask & (1 << k)) && lft[k] >= now) break;
                    ++p2;
                }

                // Cannot apply while travelling: now lies inside a trip.
                if (p1 < n && (long long)lft[ordL[p1]] <= now) {
                    now = (long long)rgt[ordL[p1]] + 1;
                    continue;
                }

                // A previously scheduled trip using this same passport
                // departs in the morning while the passport would still be
                // at the embassy: now <= l_k <= now + t[j].
                if (p2 < n && now + tim[j] >= (long long)lft[ordL[p2]]) {
                    now = (long long)rgt[ordL[p2]] + 1;
                    continue;
                }
                break;
            }

            long long finish = now + tim[j];
            int nmask = mask | (1 << j);
            // Passport must be back in hand strictly before departure morning.
            if (finish < lft[j] && finish < f[nmask]) {
                f[nmask] = (int)finish;
                frm[nmask] = j;
            }
        }
    }

    int full = total - 1;
    if (P == 1) {
        if (f[full] == INF) { cout << "NO\n"; return 0; }
        cout << "YES\n";
        restore(full, 1);
    } else {
        bool ok = false;
        for (int mask = 0; mask < total; ++mask) {
            if (f[mask] != INF && f[full ^ mask] != INF) {
                cout << "YES\n";
                restore(mask, 1);
                restore(full ^ mask, 2);
                ok = true;
                break;
            }
        }
        if (!ok) { cout << "NO\n"; return 0; }
    }

    for (int i = 0; i < n; ++i)
        cout << answer[i][0] << ' ' << answer[i][1] << '\n';
    return 0;
}
