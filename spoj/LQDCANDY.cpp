#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        unsigned long long N;
        cin >> N;

        unsigned long long length = 1;
        int k = 0;

        // Find the smallest power of two not less than N.
        while (length < N) {
            length <<= 1;
            ++k;
        }

        // Minimum breaks = k - (number of trailing zero bits of N).
        int breaks = k;
        unsigned long long x = N;
        while ((x & 1ULL) == 0ULL) {
            x >>= 1;
            --breaks;
        }

        cout << length << ' ' << breaks << '\n';
    }

    return 0;
}
