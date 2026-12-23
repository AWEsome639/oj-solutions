#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> qs;
    int x;
    while (scanf("%d", &x) == 1) qs.push_back(x);
    int mx = 0;
    for (int v : qs) mx = max(mx, v);
    vector<int> G(mx + 1, 0);
    vector<int> seen(mx + 2, 0);
    int stamp = 0;
    for (int n = 2; n <= mx; ++n) {
        ++stamp;
        for (int i = 0; i <= n - 2; ++i) {
            int v = G[i] ^ G[n - 2 - i];
            if (v <= n + 1) seen[v] = stamp;
        }
        int g = 0;
        while (seen[g] == stamp) ++g;
        G[n] = g;
    }
    string out;
    for (int v : qs) {
        out += (G[v] != 0) ? "1\n" : "2\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
