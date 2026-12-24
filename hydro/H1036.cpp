#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a, b, m;
    int n;
    if (!(cin >> a >> b >> m >> n)) return 0;

    vector<long long> A(31), B(31);
    A[0] = a % m;
    B[0] = b % m;

    for (int j = 1; j < 31; ++j) {
        A[j] = A[j - 1] * A[j - 1] % m;
        B[j] = (A[j - 1] * B[j - 1] % m + B[j - 1]) % m;
    }

    while (n--) {
        long long x, k;
        cin >> x >> k;

        for (int j = 0; k > 0; ++j, k >>= 1) {
            if (k & 1LL) {
                x = (A[j] * x + B[j]) % m;
            }
        }

        cout << x << '\n';
    }

    return 0;
}
