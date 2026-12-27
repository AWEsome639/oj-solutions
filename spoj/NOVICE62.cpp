#include <bits/stdc++.h>
using namespace std;

// MOD value as per problem statement
const int MOD = 1000000007;

// Maximum N possible
const int MAXN = 1000000;

// Precompute derangement numbers up to MAXN
vector<int> precompute_derangements() {
    vector<int> D(MAXN + 1, 0);
    D[0] = 1; // D[0] = 1 by convention
    if (MAXN >= 1) D[1] = 0;
    if (MAXN >= 2) D[2] = 1;
    for (int n = 3; n <= MAXN; ++n) {
        D[n] = int(1LL * (n - 1) * (D[n - 1] + D[n - 2]) % MOD);
    }
    return D;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> D = precompute_derangements();

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        cout << D[N] << '\n';
    }
    return 0;
}
