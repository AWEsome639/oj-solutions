#include <bits/stdc++.h>
using namespace std;
int main() {
    int K, L, m;
    if (scanf("%d %d %d", &K, &L, &m) != 3) return 0;
    vector<int> N(m);
    int maxN = 0;
    for (int i = 0; i < m; ++i) { scanf("%d", &N[i]); if (N[i] > maxN) maxN = N[i]; }
    vector<unsigned char> win(maxN + 1, 0);
    int moves[3] = {1, K, L};
    for (int n = 1; n <= maxN; ++n) {
        bool w = false;
        for (int mv : moves) {
            if (n >= mv && !win[n - mv]) { w = true; break; }
        }
        win[n] = w ? 1 : 0;
    }
    string out;
    out.reserve(m);
    for (int i = 0; i < m; ++i) out.push_back(win[N[i]] ? 'A' : 'B');
    out.push_back('\n');
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
