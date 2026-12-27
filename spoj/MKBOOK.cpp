#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int A, B, kase = 1;
    while (cin >> A) {
        if (A == 0) break;
        cin >> B;
        if (A > B) swap(A, B);
        long long cnt[10] = {0};
        for (int p = A; p <= B; ++p) {
            int x = p;
            while (x > 0) {
                ++cnt[x % 10];
                x /= 10;
            }
        }
        cout << "Case " << kase++ << ":";
        for (int d = 0; d < 10; ++d) cout << ' ' << d << ':' << cnt[d];
        cout << '\n';
    }
    return 0;
}
