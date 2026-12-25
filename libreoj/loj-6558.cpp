#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, a, b;
    if (scanf("%d %d %d", &n, &a, &b) != 3) return 0;
    vector<int> x(n);
    for (int i = 0; i < n; i++) scanf("%d", &x[i]);
    if (a == b) {
        int r = 0;
        for (int v : x) r ^= v % (a + 1);
        puts(r ? "Petyr" : "Varys");
        return 0;
    }
    if (a > b) {
        int r = 0, f = 0;
        for (int v : x) {
            r ^= v % (b + 1);
            if (v > b) f = 1;
        }
        puts((r || f) ? "Petyr" : "Varys");
        return 0;
    }
    // a < b
    int r = 0, f = 0, cnt = 0;
    for (int v : x) {
        r ^= v % (a + 1);
        if (v > a) cnt++;
    }
    vector<int> y(n);
    for (int i = 0; i < n; i++) {
        int old = x[i] % (a + 1);
        int t = old ^ r;
        if (t > old) y[i] = x[i] - old + t - (a + 1);
        else y[i] = x[i] - old + t;
        if (y[i] > a) f = 1;
    }
    puts((r && !f && cnt < 2) ? "Petyr" : "Varys");
    return 0;
}
