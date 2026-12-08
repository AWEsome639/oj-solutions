#include <cstdio>
#include <cstring>
#include <vector>
#include <queue>
using namespace std;

static int N, M;
static vector<char> g;
static vector<int> head, adj, matchL, matchR, dist;

static bool bfs(int nL, int nR) {
    queue<int> q;
    for (int u = 0; u < nL; u++) {
        if (matchL[u] == -1) { dist[u] = 0; q.push(u); }
        else dist[u] = -1;
    }
    bool found = false;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int e = head[u]; e < head[u + 1]; e++) {
            int w = matchR[adj[e]];
            if (w == -1) found = true;
            else if (dist[w] == -1) { dist[w] = dist[u] + 1; q.push(w); }
        }
    }
    (void)nR;
    return found;
}

static bool dfs(int u) {
    for (int e = head[u]; e < head[u + 1]; e++) {
        int v = adj[e];
        int w = matchR[v];
        if (w == -1 || (dist[w] == dist[u] + 1 && dfs(w))) {
            matchL[u] = v; matchR[v] = u;
            return true;
        }
    }
    dist[u] = -1;
    return false;
}

int main() {
    if (scanf("%d %d", &N, &M) != 2) return 0;
    g.assign((size_t)N * M, 0);
    {
        char buf[1 << 16];
        int r = 0, col = 0;
        while (r < N && fgets(buf, sizeof(buf), stdin)) {
            for (char* p = buf; *p && r < N; ++p) {
                if (*p == '1' || *p == '2' || *p == '3' || *p == '*') {
                    g[(size_t)r * M + col] = *p;
                    if (++col == M) { col = 0; ++r; }
                }
            }
        }
    }
    int total = N * M, cnt2 = 0;
    vector<int> lid(total, -1), rid(total, -1);
    int nL = 0, nR = 0;
    for (int i = 0; i < total; i++) {
        if (g[i] == '2') cnt2++;
        else if (g[i] == '1') lid[i] = nL++;
        else if (g[i] == '3') rid[i] = nR++;
    }
    static const int dr[4] = {-1, 1, 0, 0};
    static const int dc[4] = {0, 0, -1, 1};
    head.assign(nL + 1, 0);
    for (int r = 0; r < N; r++)
        for (int c = 0; c < M; c++) {
            int i = r * M + c;
            if (lid[i] < 0) continue;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= N || nc < 0 || nc >= M) continue;
                if (rid[nr * M + nc] >= 0) head[lid[i] + 1]++;
            }
        }
    for (int i = 0; i < nL; i++) head[i + 1] += head[i];
    adj.assign(head[nL], 0);
    {
        vector<int> cur(head.begin(), head.end() - 1);
        for (int r = 0; r < N; r++)
            for (int c = 0; c < M; c++) {
                int i = r * M + c;
                if (lid[i] < 0) continue;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr < 0 || nr >= N || nc < 0 || nc >= M) continue;
                    if (rid[nr * M + nc] >= 0) adj[cur[lid[i]]++] = rid[nr * M + nc];
                }
            }
    }
    matchL.assign(nL, -1);
    matchR.assign(nR, -1);
    dist.assign(nL, -1);
    int matching = 0;
    while (bfs(nL, nR))
        for (int u = 0; u < nL; u++)
            if (matchL[u] == -1 && dfs(u)) matching++;
    printf("%d\n", cnt2 + matching);
    return 0;
}
