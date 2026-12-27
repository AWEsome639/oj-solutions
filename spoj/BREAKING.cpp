#include <bits/stdc++.h>
using namespace std;

// Precompute smallest prime factor (spf) for each number up to 1e6
const int N = 1000000 + 5;
int spf[N];

void sieve() {
    for (int i = 0; i < N; ++i) spf[i] = i;
    for (int i = 2; i * i < N; ++i) {
        if (spf[i] == i) {
            for (int j = i * i; j < N; j += i) {
                if (spf[j] == j) spf[j] = i;
            }
        }
    }
}

vector<int> get_prime_factors(int n) {
    vector<int> res;
    while (n > 1) {
        int p = spf[n];
        res.push_back(p);
        while (n % p == 0) n /= p;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    sieve();

    int T;
    cin >> T;
    for (int case_num = 1; case_num <= T; ++case_num) {
        int n;
        cin >> n;
        vector<int> pf = get_prime_factors(n);
        cout << "Case " << case_num << ":";
        for (int p : pf) cout << " " << p;
        cout << "\n";
    }
    return 0;
}
