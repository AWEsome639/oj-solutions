#include <bits/stdc++.h>
using namespace std;

const int MOD = 100000000 - 3;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> a(n), b(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> b[i];

    vector<int> ida(n), idb(n);
    for (int i = 0; i < n; ++i) {
        ida[i] = i;
        idb[i] = i;
    }

    sort(ida.begin(), ida.end(), [&](int x, int y) {
        return a[x] < a[y];
    });
    sort(idb.begin(), idb.end(), [&](int x, int y) {
        return b[x] < b[y];
    });

    vector<int> rankA(n), posB(n);
    for (int k = 0; k < n; ++k) {
        rankA[ida[k]] = k;
        posB[k] = idb[k];
    }

    vector<int> perm(n);
    for (int i = 0; i < n; ++i) {
        perm[i] = posB[rankA[i]];
    }

    vector<int> bit(n + 1, 0);

    auto add = [&](int idx, int val) {
        for (int i = idx + 1; i <= n; i += i & -i) {
            bit[i] += val;
        }
    };

    auto prefixSum = [&](int idx) {
        int res = 0;
        for (int i = idx + 1; i > 0; i -= i & -i) {
            res += bit[i];
        }
        return res;
    };

    long long answer = 0;
    for (int i = n - 1; i >= 0; --i) {
        if (perm[i] > 0) {
            answer += prefixSum(perm[i] - 1);
        }
        add(perm[i], 1);
    }

    cout << answer % MOD << '\n';
    return 0;
}
