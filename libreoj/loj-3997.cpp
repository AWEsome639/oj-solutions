#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

int n;
vector<ll> A, B, C;
vector<vector<int>> ch;

lll floor_div(lll a, lll b) {
    lll q = a / b, r = a % b;
    if ((r != 0) && ((a < 0) != (b < 0))) q--;
    return q;
}

lll grow(int u, int d, int T) {
    ll b = B[u], c = C[u];
    lll s = 0;
    if (c >= 0) {
        lll cnt = T - d + 1;
        s = cnt * b + c * ((lll)T * (T + 1) / 2 - (lll)(d - 1) * d / 2);
    } else {
        lll xs = floor_div(1 - b, c);
        lll hi = min((lll)T, xs);
        if (d <= hi) {
            lll cnt = hi - d + 1;
            s += cnt * b + c * ((lll)hi * (hi + 1) / 2 - (lll)(d - 1) * d / 2);
        }
        lll lo = max((lll)d, hi + 1);
        if (lo <= T) s += T - lo + 1;
    }
    return s;
}

bool check(int T) {
    vector<int> dl(n + 1);
    for (int u = 1; u <= n; u++) {
        if (grow(u, 1, T) < A[u]) return false;
        int lo = 1, hi = T, best = T;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (grow(u, mid, T) >= A[u]) { best = mid; lo = mid + 1; }
            else hi = mid - 1;
        }
        dl[u] = best;
    }
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    pq.push({dl[1], 1});
    int day = 0;
    vector<char> used(n + 1, 0);
    used[1] = 1;
    while (!pq.empty()) {
        int u = pq.top().second; pq.pop();
        day++;
        if (day > dl[u]) return false;
        for (int v : ch[u]) {
            if (!used[v]) { used[v] = 1; pq.push({dl[v], v}); }
        }
    }
    return day == n;
}

int main() {
    scanf("%d", &n);
    A.resize(n + 1); B.resize(n + 1); C.resize(n + 1);
    ch.assign(n + 1, {});
    for (int i = 1; i <= n; i++) {
        scanf("%lld %lld %lld", &A[i], &B[i], &C[i]);
    }
    for (int i = 1; i < n; i++) {
        int u, v; scanf("%d %d", &u, &v);
        ch[u].push_back(v);
        ch[v].push_back(u);
    }
    // root the tree at 1: rebuild children via BFS
    vector<vector<int>> child(n + 1);
    vector<int> par(n + 1, 0);
    queue<int> q; q.push(1); par[1] = -1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : ch[u]) if (par[v] == 0) {
            par[v] = u; child[u].push_back(v); q.push(v);
        }
    }
    ch.swap(child);

    int lo = 1, hi = 1000000000;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (check(mid)) hi = mid; else lo = mid + 1;
    }
    printf("%d\n", lo);
    return 0;
}
// Time: O(n log n log 1e9), Memory: O(n)
