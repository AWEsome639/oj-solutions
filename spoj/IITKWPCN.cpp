#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        long long W, B;
        cin >> W >> B;
        printf("%.6f\n", (B & 1LL) ? 1.0 : 0.0);
    }
    return 0;
}
