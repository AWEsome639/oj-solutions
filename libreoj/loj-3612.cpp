#include <bits/stdc++.h>
using namespace std;

int cap[3], v[3];

int main() {
    scanf("%d %d %d", &cap[0], &cap[1], &cap[2]);
    scanf("%d %d %d", &v[0], &v[1], &v[2]);
    int total = v[0] + v[1] + v[2];
    int C = cap[2];

    vector<int> ans(C + 1, -1);
    unordered_map<long long, int> dist;
    queue<array<int, 3>> q;

    auto encode = [](int x, int y) { return (long long)x * (cap[1] + 1) + y; };
    auto visit = [&](array<int, 3> s, int d) {
        long long key = encode(s[0], s[1]);
        if (dist.count(key)) return;
        dist[key] = d;
        q.push(s);
        for (int k = 0; k < 3; k++) {
            if (s[k] <= C && ans[s[k]] == -1) ans[s[k]] = d;
        }
    };

    visit({v[0], v[1], v[2]}, 0);
    while (!q.empty()) {
        array<int, 3> s = q.front(); q.pop();
        int d = dist[encode(s[0], s[1])];
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (i == j) continue;
                int amt = min(s[i], cap[j] - s[j]);
                if (amt == 0) continue;
                array<int, 3> ns = s;
                ns[i] -= amt;
                ns[j] += amt;
                visit(ns, d + 1);
            }
        }
    }
    for (int k = 0; k <= C; k++) printf("%d%c", ans[k], k == C ? '\n' : ' ');
    return 0;
}
// Time: O(reachable states * 6), Memory: O(reachable states)
