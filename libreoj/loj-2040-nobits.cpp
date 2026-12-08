// LOJ-2040 「SHOI2015」零件组装机
// 递归还原构造：一个零件对应区间 [L,R)，最后一次组合把区间切成
// G1=[L,L+n) 与 G2=[L+n,R)（n<=R-L-n），且跨边恰为 {(a, L+(a-L) mod n)}。
// 于是枚举 n（L 的邻居，n<=len/2），校验 G2 中每个顶点 a 在 [L,L+n) 内
// 恰有一个邻居且等于 L+(a-L) mod n，再递归校验两段。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;

static int N, M;
static vector<vector<int>> adj;
static bool bad = false;

static bool valid(int L, int R) {
    int len = R - L;
    if (len <= 1) return true;
    // candidates
    vector<int> cand;
    for (int v : adj[L])
        if (v > L && v < R && (v - L) * 2 <= len) cand.push_back(v - L);
    sort(cand.begin(), cand.end());
    cand.erase(unique(cand.begin(), cand.end()), cand.end());
    for (int n : cand) {
        bool ok = true;
        for (int a = L + n; a < R && ok; a++) {
            int r = L + (a - L) % n;
            const vector<int> &V = adj[a];
            auto it1 = lower_bound(V.begin(), V.end(), L);
            auto it2 = lower_bound(V.begin(), V.end(), L + n);
            if (it2 - it1 != 1 || *it1 != r) ok = false;
        }
        if (!ok) continue;
        if (valid(L, L + n) && valid(L + n, R)) return true;
    }
    return false;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        scanf("%d %d", &N, &M);
        adj.assign(N, {});
        set<pair<int, int>> seen;
        bool simple = true;
        for (int i = 0; i < M; i++) {
            int u, v;
            scanf("%d %d", &u, &v);
            if (u == v || u < 0 || v < 0 || u >= N || v >= N) {
                simple = false;
                continue;
            }
            if (u > v) swap(u, v);
            if (!seen.insert({u, v}).second) {
                simple = false;
                continue;
            }
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        for (int i = 0; i < N; i++) sort(adj[i].begin(), adj[i].end());
        if (!simple) {
            printf("NO\n");
            continue;
        }
        printf("%s\n", valid(0, N) ? "YES" : "NO");
    }
    return 0;
}
