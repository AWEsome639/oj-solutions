#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int C;
    cin >> C;
    while (C--) {
        int D;
        string T;
        cin >> D >> T;
        vector<int> pos[26];
        for (int i = 0; i < (int)T.size(); ++i) {
            pos[T[i] - 'A'].push_back(i);
        }
        for (int w = 0; w < D; ++w) {
            string rle;
            cin >> rle;
            int cur = -1;
            bool ok = true;
            int i = 0;
            int n = (int)rle.size();
            while (i < n) {
                int k = 0;
                while (i < n && isdigit(rle[i])) {
                    k = k * 10 + (rle[i] - '0');
                    ++i;
                }
                if (i >= n) break;
                char L = rle[i];
                ++i;
                int idx = L - 'A';
                auto &v = pos[idx];
                auto it = upper_bound(v.begin(), v.end(), cur);
                if (it == v.end()) {
                    ok = false;
                    break;
                }
                int startPos = (int)(it - v.begin());
                if (startPos + k - 1 >= (int)v.size()) {
                    ok = false;
                    break;
                }
                cur = v[startPos + k - 1];
            }
            cout << (ok ? "YES" : "NO") << "\n";
        }
        cout << "\n";
    }
    return 0;
}
