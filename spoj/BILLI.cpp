#include <bits/stdc++.h>
using namespace std;
static const int MAXNODE = 1000005;
static int head[MAXNODE], minLenArr[MAXNODE];
static int edgeTo[MAXNODE], edgeNext[MAXNODE];
static unsigned char edgeCh[MAXNODE];
static inline int findChild(int u, int c) {
    for (int e = head[u]; e != -1; e = edgeNext[e])
        if (edgeCh[e] == c) return edgeTo[e];
    return -1;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    static char buf[105];
    while (T--) {
        int A, B, K, N, M;
        scanf("%d %d %d %d %d", &A, &B, &K, &N, &M);
        int nodes = 1, edges = 0;
        head[0] = -1; minLenArr[0] = INT_MAX;
        for (int i = 0; i < N; ++i) {
            scanf("%s", buf);
            string w = buf;
            int u = 0;
            if ((int)w.size() < minLenArr[u]) minLenArr[u] = (int)w.size();
            for (char ch : w) {
                int c = ch - 'a';
                int v = findChild(u, c);
                if (v == -1) {
                    v = nodes++;
                    head[v] = -1; minLenArr[v] = INT_MAX;
                    edgeCh[edges] = (unsigned char)c;
                    edgeTo[edges] = v;
                    edgeNext[edges] = head[u];
                    head[u] = edges++;
                }
                u = v;
                if ((int)w.size() < minLenArr[u]) minLenArr[u] = (int)w.size();
            }
        }
        vector<long long> costs(M);
        for (int i = 0; i < M; ++i) {
            scanf("%s", buf);
            string s = buf;
            int ls = (int)s.size();
            long long best = (long long)A * ls + (long long)B * minLenArr[0];
            int u = 0;
            for (int d = 1; d <= ls; ++d) {
                int c = s[d - 1] - 'a';
                int v = findChild(u, c);
                if (v == -1) break;
                u = v;
                long long cost = (long long)A * (ls - d) + (long long)B * (minLenArr[u] - d);
                if (cost < best) best = cost;
            }
            costs[i] = best;
        }
        sort(costs.begin(), costs.end());
        long long ans = 0;
        for (int i = 0; i < K && i < M; ++i) ans += costs[i];
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
