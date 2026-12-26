#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        ull X, Y, K;
        cin >> X >> Y >> K;

        ull pathX[66], pathY[66];
        int dx = 0, dy = 0;
        while (X > 0) {
            pathX[dx++] = X;
            X /= K;
        }
        while (Y > 0) {
            pathY[dy++] = Y;
            Y /= K;
        }

        int common = 0;
        int i = dx - 1, j = dy - 1;
        while (i >= 0 && j >= 0 && pathX[i] == pathY[j]) {
            common++;
            i--;
            j--;
        }

        cout << (dx + dy - 2 * common) << "\n";
    }
    return 0;
}
