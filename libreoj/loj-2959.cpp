#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int N, M;
int E[70][2];

ll encode(int p[]) {
    ll c = 0;
    for (int i = 1; i <= N; i++) c = c * 13 + p[i];
    return c;
}

void decode(ll c, int p[]) {
    for (int i = N; i >= 1; i--) { p[i] = (int)(c % 13); c /= 13; }
}

unordered_map<ll, int> df, db;
unordered_map<ll, pair<ll, int>> pf, pb;
queue<ll> qf, qb;

int main() {
    scanf("%d %d", &N, &M);
    int target[13], id[13];
    for (int i = 1; i <= N; i++) scanf("%d", &target[i]);
    for (int i = 1; i <= N; i++) id[i] = i;
    for (int e = 1; e <= M; e++) scanf("%d %d", &E[e][0], &E[e][1]);

    ll st = encode(id), en = encode(target);
    if (st == en) { printf("0\n"); return 0; }

    df[st] = 0; qf.push(st);
    db[en] = 0; qb.push(en);
    ll meet = -1;

    while (!qf.empty() && !qb.empty()) {
        int sz = (int)qf.size();
        while (sz--) {
            ll u = qf.front(); qf.pop();
            int p[13]; decode(u, p);
            for (int e = 1; e <= M; e++) {
                int x = E[e][0], y = E[e][1];
                swap(p[x], p[y]);
                ll v = encode(p);
                swap(p[x], p[y]);
                if (!df.count(v)) {
                    df[v] = df[u] + 1;
                    pf[v] = make_pair(u, e);
                    if (db.count(v)) { meet = v; goto done1; }
                    qf.push(v);
                }
            }
        }
        sz = (int)qb.size();
        while (sz--) {
            ll u = qb.front(); qb.pop();
            int p[13]; decode(u, p);
            for (int e = 1; e <= M; e++) {
                int x = E[e][0], y = E[e][1];
                swap(p[x], p[y]);
                ll v = encode(p);
                swap(p[x], p[y]);
                if (!db.count(v)) {
                    db[v] = db[u] + 1;
                    pb[v] = make_pair(u, e);
                    if (df.count(v)) { meet = v; goto done1; }
                    qb.push(v);
                }
            }
        }
    }
done1:
    vector<int> ans;
    for (ll x = meet; x != st; x = pf[x].first) ans.push_back(pf[x].second);
    reverse(ans.begin(), ans.end());
    for (ll x = meet; x != en; x = pb[x].first) ans.push_back(pb[x].second);
    printf("%d\n", (int)ans.size());
    for (int i = 0; i < (int)ans.size(); i++) printf("%d\n", ans[i]);
    return 0;
}
// Time: O(bidirectional BFS over permutation states), Memory: O(number of visited states)
