#include <bits/stdc++.h>
using namespace std;

static int par[80005];
static int findNext(int x) {
    int r = x;
    while (par[r] != r) r = par[r];
    while (par[x] != x) { int y = par[x]; par[x] = r; x = y; }
    return r;
}

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        int n;
        scanf("%d", &n);
        vector<int> L(n), R(n);
        vector<int> xs;
        xs.reserve(2 * n);
        for (int i = 0; i < n; i++) {
            scanf("%d %d", &L[i], &R[i]);
            xs.push_back(L[i]);
            xs.push_back(R[i] + 1);
        }
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        int m = (int)xs.size();
        for (int i = 0; i < m; i++) par[i] = i;
        int visible = 0;
        for (int i = n - 1; i >= 0; i--) {
            int li = (int)(lower_bound(xs.begin(), xs.end(), L[i]) - xs.begin());
            int ri = (int)(lower_bound(xs.begin(), xs.end(), R[i] + 1) - xs.begin());
            int j = findNext(li);
            if (j < ri) visible++;
            while (j < ri) {
                par[j] = findNext(j + 1);
                j = findNext(j);
            }
        }
        out += to_string(visible);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
