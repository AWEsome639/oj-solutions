#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Precompute smallest prime factor up to 1e7
    const int MAXN = 10000000;
    vector<int> spf(MAXN + 1);
    for (int i = 0; i <= MAXN; ++i) spf[i] = i;
    for (int i = 2; i * i <= MAXN; ++i) {
        if (spf[i] == i) {
            for (int j = i * i; j <= MAXN; j += i) {
                if (spf[j] == j) spf[j] = i;
            }
        }
    }

    int n;
    while (cin >> n) {
        cout << "1";
        while (n > 1) {
            int p = spf[n];
            cout << " x " << p;
            n /= p;
        }
        cout << "\n";
    }

    return 0;
}
