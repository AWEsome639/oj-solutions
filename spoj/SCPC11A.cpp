#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, w;
    string out;
    char buf[64];
    while (scanf("%d %d", &n, &w) == 2) {
        if (n == 0 && w == 0) break;
        vector<int> vals(n);
        int maxv = 0;
        for (int i = 0; i < n; ++i) { scanf("%d", &vals[i]); if (vals[i] > maxv) maxv = vals[i]; }
        int B = maxv / w + 1;
        vector<int> freq(B, 0);
        for (int v : vals) freq[v / w]++;
        int maxf = 0;
        for (int f : freq) if (f > maxf) maxf = f;
        double ink = 0.01;
        for (int k = 0; k < B; ++k) {
            double heightRatio = (double)freq[k] / (double)maxf;
            double darkness = (double)(B - 1 - k) / (double)(B - 1);
            ink += heightRatio * darkness;
        }
        snprintf(buf, sizeof(buf), "%.6f\n", ink);
        out += buf;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
