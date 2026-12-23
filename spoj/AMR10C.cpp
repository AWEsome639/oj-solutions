#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAXN = 1000000;

    // spf[x] = smallest prime factor of x
    static int spf[MAXN + 1];
    for (int i = 2; i <= MAXN; ++i) {
        if (spf[i] == 0) {
            for (int j = i; j <= MAXN; j += i) {
                if (spf[j] == 0) {
                    spf[j] = i;
                }
            }
        }
    }

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        // The answer is the largest exponent in the prime factorization.
        int answer = 0;

        while (n > 1) {
            int p = spf[n];
            int exponent = 0;

            while (n % p == 0) {
                n /= p;
                ++exponent;
            }

            answer = max(answer, exponent);
        }

        cout << answer << '\n';
    }

    return 0;
}
