#include <bits/stdc++.h>
using namespace std;
const long long P = 1000000007;
const int N = 2015;

long long f[N][N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, s, t;
    cin >> n >> s >> t;
    f[1][1] = 1;
    for (int i = 2; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            if (i == s || i == t) {
                long long a = (j - 1 >= 1) ? f[i - 1][j - 1] : 0;
                long long b = (j <= i - 1) ? f[i - 1][j] : 0;
                f[i][j] = (a + b) % P;
            } else {
                long long c = (j + 1 <= i - 1) ? f[i - 1][j + 1] : 0;
                long long a = (j - 1 >= 1) ? f[i - 1][j - 1] : 0;
                long long coef = j - (i > s) - (i > t);
                f[i][j] = (j * c % P + coef * a % P) % P;
            }
        }
    }
    cout << f[n][1] << "\n";
    return 0;
}
// Time: O(n^2), Memory: O(n^2)
