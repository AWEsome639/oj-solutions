#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        vector<long long> profits;
        long long x;
        while (ss >> x) {
            profits.push_back(x);
        }
        if (profits.empty()) continue;
        if (profits.size() == 1 && profits[0] == 0) break;
        int n = (int)profits.size();
        int k = n / 2;
        vector<long long> ans;
        bool found = false;
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (__builtin_popcount(mask) != k) continue;
            __int128 prodA = 1, prodB = 1;
            long long sumA = 0, sumB = 0;
            for (int i = 0; i < n; ++i) {
                if (mask & (1 << i)) {
                    prodA *= profits[i];
                    sumA += profits[i];
                } else {
                    prodB *= profits[i];
                    sumB += profits[i];
                }
            }
            if (prodA == prodB) {
                if (sumA > sumB) {
                    ans.clear();
                    for (int i = 0; i < n; ++i) {
                        if (mask & (1 << i)) ans.push_back(profits[i]);
                    }
                } else {
                    ans.clear();
                    for (int i = 0; i < n; ++i) {
                        if (!(mask & (1 << i))) ans.push_back(profits[i]);
                    }
                }
                found = true;
                break;
            }
        }
        if (found) {
            sort(ans.begin(), ans.end());
            for (size_t i = 0; i < ans.size(); ++i) {
                if (i) cout << ' ';
                cout << ans[i];
            }
            cout << '\n';
        }
    }
    return 0;
}
