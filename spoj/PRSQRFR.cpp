#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100000;
const int MAXK = 18;

int omega[MAXN + 1];
int pref[MAXK + 1][MAXN + 1];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Sieve for smallest prime factor and omega
    vector<int> spf(MAXN + 1, 0);
    for (int i = 2; i <= MAXN; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;
            if ((long long)i * i <= MAXN) {
                for (int j = i * i; j <= MAXN; j += i) {
                    if (spf[j] == 0) spf[j] = i;
                }
            }
        }
    }

    omega[1] = 0;
    for (int i = 2; i <= MAXN; ++i) {
        int p = spf[i];
        int x = i / p;
        omega[i] = omega[x] + 1;
    }

    // Build prefix counts
    for (int k = 0; k <= MAXK; ++k) {
        pref[k][0] = 0;
        for (int x = 1; x <= MAXN; ++x) {
            pref[k][x] = pref[k][x - 1];
            if (omega[x] >= 2 && omega[x] == k && x % k == 0) {
                pref[k][x]++;
            }
        }
    }

    int T;
    cin >> T;
    while (T--) {
        int A, B, K;
        cin >> A >> B >> K;
        if (K > MAXK) {
            cout << 0 << "\n";
        } else {
            cout << pref[K][B] - pref[K][A - 1] << "\n";
        }
    }

    return 0;
}
