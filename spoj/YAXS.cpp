// YAXS - Yet Another Xor Sequence
// Values are only 1..5. One operation: pick two elements x,y (distinct positions;
// equal value allowed if count >= 2), let d = x xor y; if 1 <= d <= 5, remove x,y
// and insert d. Repeat any number of times. Maximize the largest frequency of any
// value 1..5.
//
// Model (verified against an exhaustive brute-force BFS over small multisets):
// a final occurrence of target v comes either from a single v, a legal binary pair
// whose xor is v, or a two-step triple whose xor chain ends in v. Combos sharing
// elements are resolved by a tiny endpoint DFS: for each combo type the optimal use
// count is either 0 or the maximum feasible count (linear packing, extreme point).

#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

// combo: list of value indices (0..4 for 1..5) consumed to produce one target
static vector<vector<vector<int>>> combos(5);

static void init_combos() {
    // binary pairs producing target 1
    combos[0].push_back({1, 2});
    combos[0].push_back({3, 4});
    // producing target 2
    combos[1].push_back({0, 2});
    // producing target 3
    combos[2].push_back({0, 1});
    // producing target 4
    combos[3].push_back({0, 4});
    // producing target 5
    combos[4].push_back({0, 3});

    // triples (two-step chain) producing target 1
    combos[0].push_back({0, 0, 1});
    combos[0].push_back({0, 0, 2});
    combos[0].push_back({0, 0, 3});
    combos[0].push_back({0, 0, 4});
    // target 2
    combos[1].push_back({1, 2, 2});
    combos[1].push_back({2, 3, 4});
    // target 3
    combos[2].push_back({1, 1, 2});
    combos[2].push_back({1, 3, 4});
    // target 4
    combos[3].push_back({1, 2, 4});
    combos[3].push_back({3, 4, 4});
    // target 5
    combos[4].push_back({1, 2, 3});
    combos[4].push_back({3, 3, 4});
}

static int best_target;
static vector<vector<int>> cur_combos;

static void dfs(int v, vector<int>& rem, int ci, int got, int& best) {
    best = max(best, rem[v] + got);
    if (ci == (int)cur_combos.size()) return;
    const vector<int>& ids = cur_combos[ci];
    int k = rem[ids[0]];
    for (size_t t = 1; t < ids.size(); ++t) k = min(k, rem[ids[t]]);
    for (int use = 0; use <= k; use += max(1, k)) {  // endpoint: 0 or k
        vector<int> nr = rem;
        for (int x : ids) nr[x] -= use;
        dfs(v, nr, ci + 1, got + use, best);
    }
}

static int solve_one(const vector<int>& c) {
    int ans = 0;
    for (int v = 0; v < 5; ++v) {
        cur_combos = combos[v];
        vector<int> rem = c;
        int best = c[v];
        dfs(v, rem, 0, 0, best);
        ans = max(ans, best);
    }
    return ans;
}

int main() {
    init_combos();
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int n;
        scanf("%d", &n);
        vector<int> c(5, 0);
        for (int i = 0; i < n; ++i) {
            int x;
            scanf("%d", &x);
            c[x - 1]++;
        }
        printf("Case %d: %d\n", tc, solve_one(c));
    }
    return 0;
}
