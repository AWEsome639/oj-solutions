#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    string out;
    while (scanf("%d", &n) == 1 && n != 0) {
        vector<int> a(n);
        for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
        sort(a.begin(), a.end());
        bool ok = true;
        int prev = 0;
        for (int x : a) {
            if (x - prev > 200) ok = false;
            prev = x;
        }
        if (2 * (1422 - prev) > 200) ok = false;
        out += (ok ? "POSSIBLE\n" : "IMPOSSIBLE\n");
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
