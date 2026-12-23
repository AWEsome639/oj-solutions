#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        long long third, thirdLast, sum;
        cin >> third >> thirdLast >> sum;

        __int128 totalPair = (__int128)third + thirdLast;
        __int128 termsCount = ((__int128)2 * sum) / totalPair;
        long long n = (long long)termsCount;

        __int128 diffNumerator = (__int128)thirdLast - third;
        long long d = (long long)(diffNumerator / (n - 5));
        long long a = third - 2 * d;

        cout << n << "\n";

        for (long long i = 0; i < n; ++i) {
            if (i > 0) cout << " ";
            cout << a + i * d;
        }
        cout << "\n";
    }

    return 0;
}
