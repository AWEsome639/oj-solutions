#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long P;

    while (cin >> N >> P) {
        vector<vector<long long>> a(N, vector<long long>(N));

        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                cin >> a[i][j];
                a[i][j] %= P;
                if (a[i][j] < 0) a[i][j] += P;
            }
        }

        if (P == 1) {
            cout << 0 << "\n";
            continue;
        }

        long long ans = 1;

        for (int i = 0; i < N; ++i) {
            for (int j = i + 1; j < N; ++j) {
                while (a[j][i] != 0) {
                    long long t = a[i][i] / a[j][i];
                    for (int k = i; k < N; ++k) {
                        __int128 val = (__int128)a[i][k] - (__int128)t * a[j][k];
                        val %= P;
                        if (val < 0) val += P;
                        a[i][k] = (long long)val;
                    }
                    swap(a[i], a[j]);
                    ans = (P - ans) % P;
                }
            }

            if (a[i][i] == 0) {
                ans = 0;
                break;
            }

            ans = (ans * a[i][i]) % P;
        }

        cout << ans << "\n";
    }

    return 0;
}
