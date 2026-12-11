#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int MOD = 5000011;
    int N, K;
    cin >> N >> K;
    vector<int> f(N + 1, 0);
    f[0] = 1;
    for (int i = 1; i <= N; ++i) {
        int idx = i - K - 1;  // 以牡牛结尾时，前面 K 个位置必须是牝牛
        int add = (idx >= 0) ? f[idx] : 1;
        f[i] = f[i - 1] + add;
        if (f[i] >= MOD) f[i] -= MOD;
    }
    cout << f[N] % MOD << "\n";
    return 0;
}
