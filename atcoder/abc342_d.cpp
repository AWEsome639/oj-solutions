#include <bits/stdc++.h>
using namespace std;

// Function to compute the square-free part of x
int square_free(int x, const vector<int>& spf) {
    int res = 1;
    while (x > 1) {
        int p = spf[x];
        int cnt = 0;
        while (x % p == 0) {
            x /= p;
            cnt ^= 1; // only keep odd exponents
        }
        if (cnt) res *= p;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<int> A(N);
    for (int& x : A) cin >> x;

    // Precompute smallest prime factor (spf) up to 2e5
    const int MAXA = 200000;
    vector<int> spf(MAXA + 1);
    for (int i = 0; i <= MAXA; ++i) spf[i] = i;
    for (int i = 2; i * i <= MAXA; ++i) {
        if (spf[i] == i) {
            for (int j = i * i; j <= MAXA; j += i) {
                if (spf[j] == j) spf[j] = i;
            }
        }
    }

    // Count occurrences of each square-free part
    unordered_map<int, long long> cnt;
    long long zeros = 0;
    for (int x : A) {
        if (x == 0) {
            ++zeros;
        } else {
            int sf = square_free(x, spf);
            cnt[sf]++;
        }
    }

    // Pairs with at least one zero
    long long ans = zeros * (N - zeros) + zeros * (zeros - 1) / 2;

    // For nonzero numbers, pairs with same square-free part
    for (auto& p : cnt) {
        long long c = p.second;
        ans += c * (c - 1) / 2;
    }

    cout << ans << '\n';
    return 0;
}
