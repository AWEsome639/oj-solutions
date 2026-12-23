#include <bits/stdc++.h>
using namespace std;
static const int MAXA = 100000;
static vector<int> divs[MAXA + 1];
static int gval[MAXA + 1];
static int mark[16384];
int main() {
    for (int d = 2; d * 2 <= MAXA; ++d) {
        for (int m = d * 2; m <= MAXA; m += d) divs[m].push_back(d);
    }
    int stamp = 0;
    for (int n = 2; n <= MAXA; ++n) {
        ++stamp;
        const vector<int> &v = divs[n];
        int sz = (int)v.size();
        for (int i = 0; i < sz; ++i) {
            int x = v[i];
            for (int j = i; j < sz; ++j) {
                int val = gval[x] ^ gval[v[j]];
                if (val < 16384) mark[val] = stamp;
            }
        }
        int mex = 0;
        while (mex < 16384 && mark[mex] == stamp) ++mex;
        gval[n] = mex;
    }
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        int n;
        scanf("%d", &n);
        int xsum = 0;
        for (int i = 0; i < n; ++i) {
            int a;
            scanf("%d", &a);
            xsum ^= gval[a];
        }
        out += xsum ? "Alice\n" : "Bob\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
