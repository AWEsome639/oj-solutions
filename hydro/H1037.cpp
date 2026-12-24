#include <bits/stdc++.h>
using namespace std;
int main() {
    const int MAXN = 1000000;
    vector<char> comp(MAXN + 1, 0);
    comp[0] = comp[1] = 1;
    for (int i = 2; (long long)i * i <= MAXN; ++i)
        if (!comp[i])
            for (long long j = (long long)i * i; j <= MAXN; j += i) comp[(int)j] = 1;
    int n;
    string out;
    while (scanf("%d", &n) == 1 && n != 0) {
        int a = -1;
        for (int p = 3; p * 2 <= n; p += 2) {
            if (!comp[p] && !comp[n - p]) { a = p; break; }
        }
        if (a == -1) {
            out += "Goldbach's conjecture is wrong.\n";
        } else {
            char buf[64];
            int len = snprintf(buf, sizeof(buf), "%d = %d + %d\n", n, a, n - a);
            out.append(buf, len);
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
