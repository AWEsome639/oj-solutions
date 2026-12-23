#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R;
    while (cin >> R) {
        if (R == -1) break;
        string L;
        cin >> L;
        int n = (int)L.size();
        string F = L;
        sort(F.begin(), F.end());
        int start[256] = {}, occ[256] = {};
        for (int i = 0; i < n; ++i) start[(unsigned char)F[i]]++;
        int sum = 0;
        for (int c = 0; c < 256; ++c) { int t = start[c]; start[c] = sum; sum += t; }
        vector<int> next(n);
        for (int i = 0; i < n; ++i) {
            unsigned char c = (unsigned char)L[i];
            next[i] = start[c] + occ[c]++;
        }
        string res;
        res.reserve(n);
        int idx = R - 1;
        for (int i = 0; i < n; ++i) {
            res.push_back(L[idx]);
            idx = next[idx];
        }
        reverse(res.begin(), res.end());
        cout << res << '\n';
    }
    return 0;
}
