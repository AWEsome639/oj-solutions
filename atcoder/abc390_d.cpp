#include <bits/stdc++.h>
using namespace std;

int N;
long long A[12];
vector<long long> vals;

void dfs(int idx, int groups, long long sums[]) {
    if (idx == N) {
        long long x = 0;
        for (int i = 0; i < groups; i++) x ^= sums[i];
        vals.push_back(x);
        return;
    }
    for (int i = 0; i < groups; i++) {
        sums[i] += A[idx];
        dfs(idx + 1, groups, sums);
        sums[i] -= A[idx];
    }
    sums[groups] = A[idx];
    dfs(idx + 1, groups + 1, sums);
    sums[groups] = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N;
    for (int i = 0; i < N; i++) cin >> A[i];
    vals.reserve(5000000);
    long long sums[12] = {};
    dfs(0, 0, sums);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    cout << vals.size() << '\n';
    return 0;
}
