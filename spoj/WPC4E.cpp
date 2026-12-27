#include <bits/stdc++.h>
using namespace std;

// Memoization table: maps a value n to F(n).
static unordered_map<long long, long long> memo;

// F(0) = 1
// F(n) = F(n/2) + F(n/5) + F(n/7)   (integer division)
static long long F(long long n) {
    if (n == 0) return 1;
    unordered_map<long long, long long>::iterator it = memo.find(n);
    if (it != memo.end()) return it->second;
    long long res = F(n / 2) + F(n / 5) + F(n / 7);
    memo[n] = res;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    memo.reserve(1 << 14);
    memo[0] = 1;

    long long T;
    if (!(cin >> T)) return 0;
    for (long long i = 0; i < T; ++i) {
        long long n;
        cin >> n;
        cout << F(n) << "\n";
    }
    return 0;
}
