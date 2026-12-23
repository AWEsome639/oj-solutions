#include <bits/stdc++.h>
using namespace std;

int n;
int a[7][7];
long long colSum[7];
long long bestAns;
long long suffixMin[8];

void dfs(int row) {
    if (row == n) {
        long long curMax = colSum[0];
        for (int j = 1; j < n; ++j) {
            if (colSum[j] > curMax) curMax = colSum[j];
        }
        if (curMax < bestAns) bestAns = curMax;
        return;
    }

    long long old[7];
    for (int j = 0; j < n; ++j) old[j] = colSum[j];

    for (int shift = 0; shift < n; ++shift) {
        long long newMax = LLONG_MIN;

        for (int j = 0; j < n; ++j) {
            colSum[j] = old[j] + a[row][(j - shift + n) % n];
            if (colSum[j] > newMax) newMax = colSum[j];
        }

        // Valid lower bound for every completion of this branch.
        long long lowerBound = newMax + suffixMin[row + 1];
        if (lowerBound < bestAns) {
            dfs(row + 1);
        }
    }

    for (int j = 0; j < n; ++j) colSum[j] = old[j];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (cin >> n && n != -1) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                cin >> a[i][j];
            }
        }

        suffixMin[n] = 0;
        for (int i = n - 1; i >= 0; --i) {
            int mn = a[i][0];
            for (int j = 1; j < n; ++j) {
                if (a[i][j] < mn) mn = a[i][j];
            }
            suffixMin[i] = suffixMin[i + 1] + mn;
        }

        fill(colSum, colSum + n, 0);
        bestAns = LLONG_MAX;
        dfs(0);
        cout << bestAns << '\n';
    }

    return 0;
}
