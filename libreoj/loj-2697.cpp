#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<long long> f;
    f.push_back(1);
    f.push_back(2);
    while (f.back() <= 4000000000000000000LL) {
        f.push_back(f[f.size() - 1] + f[f.size() - 2]);
    }
    int p;
    cin >> p;
    while (p--) {
        long long k;
        cin >> k;
        map<long long, int> memo;
        function<int(long long)> solve = [&](long long x) -> int {
            if (x == 0) return 0;
            if (x == 1) return 1;
            if (x == 2) return 1;
            auto it = memo.find(x);
            if (it != memo.end()) return it->second;
            int idx = upper_bound(f.begin(), f.end(), x) - f.begin() - 1;
            long long fib = f[idx];
            int res = 1 + solve(x - fib);
            if (idx + 1 < (int)f.size()) {
                res = min(res, 1 + solve(f[idx + 1] - x));
            }
            memo[x] = res;
            return res;
        };
        cout << solve(k) << "\n";
    }
    return 0;
}
// Time: O(log^2 k), Memory: O(log k)
