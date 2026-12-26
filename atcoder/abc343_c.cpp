#include <bits/stdc++.h>
using namespace std;

// Check if a number is palindrome in decimal
bool is_palindrome(uint64_t x) {
    string s = to_string(x);
    int l = 0, r = s.size() - 1;
    while (l < r) {
        if (s[l] != s[r]) return false;
        ++l; --r;
    }
    return true;
}

// Compute integer cube root of n (largest x such that x^3 <= n)
uint64_t icbrt(uint64_t n) {
    uint64_t l = 0, r = 1000000000ULL + 10; // 1e9^3 = 1e27 > 1e18
    while (l < r) {
        uint64_t m = l + (r - l + 1) / 2;
        __uint128_t m3 = (__uint128_t)m * m * m;
        if (m3 <= n) l = m;
        else r = m - 1;
    }
    return l;
}

int main() {
    uint64_t N;
    cin >> N;
    uint64_t ans = 0;
    uint64_t max_x = icbrt(N);
    for (uint64_t x = 1; x <= max_x; ++x) {
        uint64_t k = x * x * x;
        if (is_palindrome(k) && k <= N) {
            if (k > ans) ans = k;
        }
    }
    cout << ans << endl;
    return 0;
}
