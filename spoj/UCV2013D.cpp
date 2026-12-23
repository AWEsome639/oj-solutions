#include <bits/stdc++.h>
using namespace std;
int main() {
    int K, C;
    string out;
    while (scanf("%d %d", &K, &C) == 2) {
        if (K == 0 && C == 0) break;
        int N, M;
        scanf("%d %d", &N, &M);
        int B;
        scanf("%d", &B);
        vector<vector<int>> diffA(N, vector<int>(M + 2, 0));
        vector<vector<int>> diffS(M, vector<int>(N + 2, 0));
        for (int i = 0; i < B; ++i) {
            char T;
            int I, J1, J2;
            scanf(" %c %d %d %d", &T, &I, &J1, &J2);
            if (T == 'A') {
                if (I >= 0 && I < N) {
                    int a = max(0, min(J1, M));
                    int b = max(0, min(J2, M));
                    if (a < b) { diffA[I][a]++; diffA[I][b]--; }
                }
            } else {
                if (I >= 0 && I < M) {
                    int a = max(0, min(J1, N));
                    int b = max(0, min(J2, N));
                    if (a < b) { diffS[I][a]++; diffS[I][b]--; }
                }
            }
        }
        for (int a = 0; a < N; ++a)
            for (int s = 1; s <= M; ++s) diffA[a][s] += diffA[a][s - 1];
        for (int s = 0; s < M; ++s)
            for (int a = 1; a <= N; ++a) diffS[s][a] += diffS[s][a - 1];
        int D;
        scanf("%d", &D);
        int cells = N * M;
        vector<int> dist(cells, -1);
        vector<int> q(cells);
        int head = 0, tail = 0;
        for (int i = 0; i < D; ++i) {
            int a, s;
            scanf("%d %d", &a, &s);
            int id = a * M + s;
            if (dist[id] == -1) { dist[id] = 0; q[tail++] = id; }
        }
        while (head < tail) {
            int id = q[head++];
            int a = id / M, s = id % M;
            int nd = dist[id] + 1;
            auto tryPush = [&](int na, int ns) {
                int nid = na * M + ns;
                if (dist[nid] == -1) { dist[nid] = nd; q[tail++] = nid; }
            };
            if (s + 1 < M && diffA[a][s] == 0) tryPush(a, s + 1);
            if (s > 0 && diffA[a][s - 1] == 0) tryPush(a, s - 1);
            if (a + 1 < N && diffS[s][a] == 0) tryPush(a + 1, s);
            if (a > 0 && diffS[s][a - 1] == 0) tryPush(a - 1, s);
        }
        long long Q = LLONG_MAX;
        long long P = 0;
        for (int id = 0; id < cells; ++id) {
            long long val = 0;
            if (dist[id] != -1) {
                val = (long long)K - (long long)C * dist[id];
                if (val < 0) val = 0;
            }
            if (val < Q) { Q = val; P = 1; }
            else if (val == Q) ++P;
        }
        out += to_string(Q) + " " + to_string(P) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
