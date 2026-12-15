#include <bits/stdc++.h>
using namespace std;

static const int NEG = -1000000000;

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        int n;
        scanf("%d", &n);
        vector<int> a(n);
        vector<int> vals;
        vals.reserve(n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &a[i]);
            vals.push_back(a[i]);
        }
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        for (int i = 0; i < n; i++)
            a[i] = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
        int A = (int)vals.size();

        // For each active last value y:
        //   top1[y] = (v1[y], x1[y]), top2[y] = (v2[y], x2[y])
        // best lengths of subsequences ending in (x, y), for distinct x.
        // x = 0 is the sentinel meaning "no predecessor", length 1.
        vector<int> v1(A + 1, NEG), x1(A + 1, 0), v2(A + 1, NEG), x2(A + 1, 0);
        vector<char> active(A + 1, 0);

        // Group c = x1[y]: S1[c] holds (v1[y], y).
        // S2[c] holds (v2[y], y) for the same y with v2[y] > 0.
        vector<set<pair<int, int> > > S1(A + 1), S2(A + 1);
        // Global set of top-3 entries of every group c: tuple (v1[y], y, c).
        set<tuple<int, int, int> > G;

        typedef array<pair<int, int>, 3> TopArr;
        auto getTop3 = [&](int c) -> pair<TopArr, int> {
            pair<TopArr, int> res;
            res.second = 0;
            for (set<pair<int, int> >::reverse_iterator it = S1[c].rbegin();
                 it != S1[c].rend() && res.second < 3; ++it) {
                res.first[res.second++] = *it;
            }
            return res;
        };
        auto refresh = [&](int c, const pair<TopArr, int> &oldTop) {
            for (int i = 0; i < oldTop.second; i++)
                G.erase(make_tuple(oldTop.first[i].first, oldTop.first[i].second, c));
            int cnt = 0;
            for (set<pair<int, int> >::reverse_iterator it = S1[c].rbegin();
                 it != S1[c].rend() && cnt < 3; ++it, ++cnt)
                G.insert(make_tuple(it->first, it->second, c));
        };

        int ans = 0;
        for (int pos = 0; pos < n; pos++) {
            int z = a[pos];
            int oldv1 = v1[z], oldx1 = x1[z], oldv2 = v2[z], oldx2 = x2[z];

            // Temporarily remove z's contribution from the structures.
            if (active[z]) {
                int c = oldx1;
                pair<TopArr, int> oldTop = getTop3(c);
                S1[c].erase(make_pair(oldv1, z));
                if (oldv2 > 0) S2[c].erase(make_pair(oldv2, z));
                refresh(c, oldTop);
            }

            // New states ending in z, with predecessor y != z.
            // Candidates are collected as (new length, predecessor y).
            pair<int, int> cand[4];
            int ccnt = 0;

            // Case A: x1[y] != z, value = v1[y] + 1.
            int got = 0;
            for (set<tuple<int, int, int> >::reverse_iterator it = G.rbegin();
                 it != G.rend() && got < 2; ++it) {
                int val = get<0>(*it);
                int y = get<1>(*it);
                int c = get<2>(*it);
                if (c == z || y == z) continue;
                cand[ccnt++] = make_pair(val + 1, y);
                got++;
            }
            // Case B: x1[y] == z, value = v2[y] + 1.
            got = 0;
            for (set<pair<int, int> >::reverse_iterator it = S2[z].rbegin();
                 it != S2[z].rend() && got < 2; ++it) {
                cand[ccnt++] = make_pair(it->first + 1, it->second);
                got++;
            }

            // Merge base state, old states of z, and new candidates.
            pair<int, int> items[8];
            int icnt = 0;
            auto addItem = [&](int len, int prev) {
                for (int i = 0; i < icnt; i++)
                    if (items[i].second == prev) {
                        if (len > items[i].first) items[i].first = len;
                        return;
                    }
                items[icnt++] = make_pair(len, prev);
            };
            addItem(1, 0);
            if (active[z]) {
                addItem(oldv1, oldx1);
                if (oldv2 > 0) addItem(oldv2, oldx2);
            }
            for (int i = 0; i < ccnt; i++) addItem(cand[i].first, cand[i].second);
            sort(items, items + icnt, [](const pair<int, int> &p, const pair<int, int> &q) {
                return p.first > q.first;
            });
            int nv1 = items[0].first, nx1 = items[0].second;
            int nv2 = icnt > 1 ? items[1].first : NEG;
            int nx2 = icnt > 1 ? items[1].second : 0;

            active[z] = 1;
            v1[z] = nv1; x1[z] = nx1; v2[z] = nv2; x2[z] = nx2;

            int c = nx1;
            pair<TopArr, int> oldTop = getTop3(c);
            S1[c].insert(make_pair(nv1, z));
            if (nv2 > 0) S2[c].insert(make_pair(nv2, z));
            refresh(c, oldTop);

            if (nv1 > ans) ans = nv1;
        }
        char tmp[16];
        int len = snprintf(tmp, sizeof(tmp), "%d\n", ans);
        out.append(tmp, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
// Time: O(n log n), Memory: O(n)
