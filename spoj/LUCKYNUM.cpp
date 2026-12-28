#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int X; cin >> X;
        vector<int> p10(201), rep(201);
        p10[0] = 1 % X; rep[0] = 0;
        for (int i = 1; i <= 200; i++) {
            p10[i] = (int)((long long)p10[i-1] * 10 % X);
            rep[i] = (int)(((long long)rep[i-1] * 10 + 1) % X);
        }
        bool found = false;
        for (int L = 1; L <= 200 && !found; L++) {
            for (int a = 0; a <= L; a++) {
                int b = L - a;
                long long rem = (8LL * rep[a] % X) * p10[b] % X;
                rem = (rem + 6LL * rep[b]) % X;
                if (rem == 0) {
                    cout << string(a, '8') << string(b, '6') << '\n';
                    found = true;
                    break;
                }
            }
        }
        if (!found) cout << -1 << '\n';
    }
    return 0;
}
