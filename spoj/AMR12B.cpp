#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N, M;
        scanf("%d %d", &N, &M);
        vector<int> deg(N + 1);
        for (int v = 1; v <= N; ++v) deg[v] = v - 1;
        for (int i = 0; i < M; ++i) {
            int x, y;
            scanf("%d %d", &x, &y);
            ++deg[x];
            --deg[y];
        }
        int winner = -1;
        for (int v = 1; v <= N; ++v) if (deg[v] == N - 1) { winner = v; break; }
        if (winner != -1) out += "2 " + to_string(winner) + "\n";
        else out += "1\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
