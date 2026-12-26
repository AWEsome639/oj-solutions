#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    unsigned long long N;
    if (!(cin >> N)) return 0;
    if (N <= 10) {
        cout << (N - 1) << '\n';
        return 0;
    }
    // Cumulative counts of palindromes:
    // through 1 digit: 10; through 2k digits: 2*10^k - 1;
    // through 2k-1 digits (k>=2): 11*10^(k-1) - 1.
    unsigned long long p = 10;  // 10^k, initially k=1
    for (unsigned long long k = 1;; ++k) {
        unsigned long long cumOdd = (k == 1 ? 10ULL : 11ULL * (p / 10) - 1);
        if (N <= cumOdd) {
            unsigned long long prev = (k == 1 ? 0ULL : 2ULL * (p / 10) - 1);
            unsigned long long rank = N - prev;
            unsigned long long half = (p / 10) + rank - 1;
            string s = to_string(half);
            string t = s;
            t.pop_back();
            reverse(t.begin(), t.end());
            cout << s << t << '\n';
            return 0;
        }
        unsigned long long cumEven = 2ULL * p - 1;
        if (N <= cumEven) {
            unsigned long long rank = N - cumOdd;
            unsigned long long half = (p / 10) + rank - 1;
            string s = to_string(half);
            string t = s;
            reverse(t.begin(), t.end());
            cout << s << t << '\n';
            return 0;
        }
        p *= 10;
    }
    return 0;
}
