#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<string> S(N);
    char buf[512];
    for (int i = 0; i < N; i++) {
        scanf("%511s", buf);
        S[i] = string(buf);
    }
    vector<int> col(N, -1);
    bool bip = true;
    long long diam = 0;
    vector<int> dist(N);
    vector<int> q;
    for (int s = 0; s < N && bip; s++) {
        fill(dist.begin(), dist.end(), -1);
        dist[s] = 0;
        q.clear();
        q.push_back(s);
        for (size_t h = 0; h < q.size(); h++) {
            int v = q[h];
            for (int u = 0; u < N; u++) {
                if (S[v][u] == '1') {
                    if (dist[u] < 0) {
                        dist[u] = dist[v] + 1;
                        q.push_back(u);
                    } else if ((dist[u] & 1) == (dist[v] & 1)) {
                        bip = false;
                        break;
                    }
                }
            }
            if (!bip) break;
        }
        if (!bip) break;
        for (int v = 0; v < N; v++) {
            if (dist[v] < 0) { bip = false; break; }
            diam = max(diam, (long long)dist[v]);
        }
    }
    if (!bip) { printf("-1\n"); return 0; }
    printf("%lld\n", diam + 1);
    return 0;
}
