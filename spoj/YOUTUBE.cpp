#include <bits/stdc++.h>
using namespace std;

int main(){
    int n, k; long long m;
    if (scanf("%d %d %lld", &n, &k, &m) != 3) return 0;
    vector<int> s(n);
    for (int i = 0; i < n; i++) scanf("%d", &s[i]);
    vector<int> f(k + 1);
    for (int i = 1; i <= k; i++) scanf("%d", &f[i]);

    long long steps = m - 1;
    int LOG = 0;
    while ((1LL << LOG) <= steps) LOG++;
    if (LOG < 1) LOG = 1;

    vector<vector<int> > up(LOG, vector<int>(k + 1, 0));
    for (int i = 1; i <= k; i++) up[0][i] = f[i];
    for (int j = 1; j < LOG; j++)
        for (int i = 1; i <= k; i++) up[j][i] = up[j - 1][up[j - 1][i]];

    string out;
    out.reserve((size_t)n * 8);
    for (int i = 0; i < n; i++) {
        int v = s[i];
        long long t = steps;
        int j = 0;
        while (t > 0) {
            if (t & 1LL) v = up[j][v];
            t >>= 1; j++;
        }
        char buf[16];
        int len = snprintf(buf, sizeof(buf), "%d", v);
        out.append(buf, len);
        out.push_back(i + 1 == n ? '\n' : ' ');
    }
    fputs(out.c_str(), stdout);
    return 0;
}
