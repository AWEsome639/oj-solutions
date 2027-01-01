#include <bits/stdc++.h>
using namespace std;

// SWERC14D - Book Club
// Directed edge A -> B means A likes B's book.
// Need a permutation (cycle cover) covering every member: equivalent to a
// perfect matching between left set (givers) and right set (receivers).
// Hopcroft-Karp maximum matching; YES iff matching size == N.

static const int MAXN = 10005;
static const int MAXM = 20005;

int head[MAXN], to[MAXM], nxt[MAXM], ec;
int matchL[MAXN], matchR[MAXN], dist[MAXN];
int N, M;

void addEdge(int a, int b) {
    to[ec] = b;
    nxt[ec] = head[a];
    head[a] = ec++;
}

bool bfs() {
    queue<int> q;
    for (int u = 0; u < N; ++u) {
        if (matchL[u] == -1) {
            dist[u] = 0;
            q.push(u);
        } else {
            dist[u] = INT_MAX;
        }
    }
    int distNil = INT_MAX;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (dist[u] < distNil) {
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (matchR[v] == -1) {
                    distNil = dist[u] + 1;
                } else if (dist[matchR[v]] == INT_MAX) {
                    dist[matchR[v]] = dist[u] + 1;
                    q.push(matchR[v]);
                }
            }
        }
    }
    return distNil != INT_MAX;
}

bool dfs(int u) {
    for (int e = head[u]; e != -1; e = nxt[e]) {
        int v = to[e];
        if (matchR[v] == -1 ||
            (dist[matchR[v]] == dist[u] + 1 && dfs(matchR[v]))) {
            matchL[u] = v;
            matchR[v] = u;
            return true;
        }
    }
    dist[u] = INT_MAX;
    return false;
}

int main() {
    scanf("%d %d", &N, &M);
    ec = 0;
    for (int i = 0; i < N; ++i) head[i] = -1;
    for (int i = 0; i < M; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        addEdge(a, b);
    }
    for (int i = 0; i < N; ++i) {
        matchL[i] = -1;
        matchR[i] = -1;
    }

    int matching = 0;
    while (bfs()) {
        for (int u = 0; u < N; ++u) {
            if (matchL[u] == -1 && dfs(u)) ++matching;
        }
    }

    puts(matching == N ? "YES" : "NO");
    return 0;
}
