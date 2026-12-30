#include <bits/stdc++.h>
using namespace std;

const int MAXN = 5005;
const int MAXE = 30005;

int head[MAXN], to[MAXE], nxt[MAXE], wt[MAXE], ec;
long long dist[MAXN];
int cnt[MAXN];
bool inq[MAXN];

inline void addEdge(int u, int v, int w) {
    to[ec] = v; wt[ec] = w; nxt[ec] = head[u]; head[u] = ec++;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    if (!(cin >> N >> M)) return 0;
    int n = N + 1;
    for (int i = 0; i < n; i++) { head[i] = -1; dist[i] = 0; cnt[i] = 0; inq[i] = false; }

    for (int i = 1; i <= N; i++) {
        addEdge(i - 1, i, 1);
        addEdge(i, i - 1, 0);
    }
    for (int t = 0; t < M; t++) {
        int l, r, k, value;
        cin >> l >> r >> k >> value;
        int L = l, R = r + 1;
        if (value == 0) addEdge(R, L, -k);
        else addEdge(L, R, k - 1);
    }

    deque<int> q;
    for (int i = 0; i < n; i++) { q.push_back(i); inq[i] = true; }

    bool neg = false;
    while (!q.empty() && !neg) {
        int u = q.front(); q.pop_front();
        inq[u] = false;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e], w = wt[e];
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                cnt[v] = cnt[u] + 1;
                if (cnt[v] >= n) { neg = true; break; }
                if (!inq[v]) {
                    if (!q.empty() && dist[v] < dist[q.front()]) q.push_front(v);
                    else q.push_back(v);
                    inq[v] = true;
                }
            }
        }
    }

    if (neg) { cout << -1 << '\n'; return 0; }

    for (int i = 1; i <= N; i++) {
        int zero = (dist[i] - dist[i-1] >= 1);
        cout << (zero ? 0 : 1) << (i == N ? '\n' : ' ');
    }
    return 0;
}
