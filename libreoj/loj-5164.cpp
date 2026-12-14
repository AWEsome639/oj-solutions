#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    vector<vector<pair<int, int>>> tk(k + 1);
    for (int i = 0; i < m; i++) {
        int s, t, a;
        scanf("%d %d %d", &s, &t, &a);
        tk[a].push_back({s, t});
    }

    vector<vector<pair<int, int>>> events(n + 3);
    for (int seat = 1; seat <= k; seat++) {
        sort(tk[seat].begin(), tk[seat].end());
        int cur = 1;
        for (auto& pr : tk[seat]) {
            int s = pr.first, t = pr.second;
            if (cur <= s - 1) {
                int el = cur, er = s - 1;
                int L = el, R = er + 1;
                events[L].push_back({R, 1});
                events[R + 1].push_back({R, -1});
            }
            cur = t;
        }
        if (cur <= n - 1) {
            int el = cur, er = n - 1;
            int L = el, R = er + 1;
            events[L].push_back({R, 1});
            events[R + 1].push_back({R, -1});
        }
    }

    vector<int> jump(n + 2);
    multiset<int> cur;
    for (int x = 1; x <= n; x++) {
        for (auto& e : events[x]) {
            if (e.second == 1) cur.insert(e.first);
            else cur.erase(cur.find(e.first));
        }
        if (cur.empty()) jump[x] = x;
        else jump[x] = *cur.rbegin();
    }

    int LOG = 1;
    while ((1 << LOG) <= n) LOG++;
    vector<vector<int>> up(LOG, vector<int>(n + 2));
    for (int x = 1; x <= n; x++) up[0][x] = jump[x];
    for (int j = 1; j < LOG; j++)
        for (int x = 1; x <= n; x++)
            up[j][x] = up[j - 1][up[j - 1][x]];

    int q;
    scanf("%d", &q);
    while (q--) {
        int f, d;
        scanf("%d %d", &f, &d);
        if (f >= d) { printf("0\n"); continue; }
        int pos = f, steps = 0;
        for (int j = LOG - 1; j >= 0; j--) {
            if (up[j][pos] < d && up[j][pos] > pos) {
                pos = up[j][pos];
                steps += (1 << j);
            }
        }
        if (up[0][pos] >= d) printf("%d\n", steps + 1);
        else printf("-1\n");
    }
    return 0;
}
// Time: O((n+m+k) log n), Memory: O(n log n + m)
