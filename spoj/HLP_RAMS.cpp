#include <bits/stdc++.h>
using namespace std;

// Function to count number of set bits (odd binomial coefficients)
int count_set_bits(uint64_t n) {
    int cnt = 0;
    while (n) {
        cnt += (n & 1);
        n >>= 1;
    }
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        uint64_t n;
        cin >> n;
        // Number of odd binomial coefficients is 2^{number of set bits in n}
        int set_bits = count_set_bits(n);
        uint64_t odd = 1ULL << set_bits;
        uint64_t total = n + 1;
        uint64_t even = total - odd;
        cout << even << " " << odd << "\n";
    }
    return 0;
}
