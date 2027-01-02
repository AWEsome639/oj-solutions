#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<string> g(N);
    char buf[512];
    for (int i = 0; i < N; i++) {
        scanf("%511s", buf);
        g[i] = string(buf);
    }
    // outv[v][c] : list of u with edge v->u label c
    // in[v][c]  : list of u with edge u->v label c
    static vector<int> outv[105][26];
    static vector<int> inv[105][26];
    for (int i = 0; i < N; i++)
        for (int c = 0; c < 26; c++) { outv[i][c].clear(); inv[i][c].clear(); }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            char ch = g[i][j];
            if (ch >= 'a' && ch <= 'z') {
                int c = ch - 'a';
                outv[i][c].push_back(j);
                inv[j][c].push_back(i);
            }
        }
    }
    const int INF = 1000000000;
    static int dist[105][105];
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) dist[i][j] = INF;
    typedef tuple<int, int, int> St;
    priority_queue<St, vector<St>, greater<St>> pq;
    for (int i = 0; i < N; i++) { dist[i][i] = 0; pq.push(St(0, i, i)); }
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            char ch = g[i][j];
            if (ch >= 'a' && ch <= 'z' && dist[i][j] > 1) {
                dist[i][j] = 1;
                pq.push(St(1, i, j));
            }
        }
    while (!pq.empty()) {
        St top = pq.top();
        pq.pop();
        int d = get<0>(top), u = get<1>(top), v = get<2>(top);
        if (d > dist[u][v]) continue;
        for (int c = 0; c < 26; c++) {
            if (inv[u][c].empty() || outv[v][c].empty()) continue;
            for (size_t a = 0; a < inv[u][c].size(); a++) {
                int u2 = inv[u][c][a];
                for (size_t b = 0; b < outv[v][c].size(); b++) {
                    int v2 = outv[v][c][b];
                    int nd = d + 2;
                    if (nd < dist[u2][v2]) {
                        dist[u2][v2] = nd;
                        pq.push(St(nd, u2, v2));
                    }
                }
            }
        }
    }
    for (int i = 0; i < N; i++) {
        string line;
        for (int j = 0; j < N; j++) {
            if (j) line += ' ';
            int val = dist[i][j];
            line += (val >= INF ? string("-1") : to_string(val));
        }
        printf("%s\n", line.c_str());
    }
    return 0;
}
