#include <bits/stdc++.h>
using namespace std;

int main() {
    const int LIM = 1000;
    vector<bool> isComposite(LIM + 1, false);
    isComposite[0] = true;
    if (LIM >= 1) isComposite[1] = true;
    for (int i = 2; (long long)i * i <= LIM; ++i) {
        if (!isComposite[i]) {
            for (int j = i * i; j <= LIM; j += i) {
                isComposite[j] = true;
            }
        }
    }
    // prefix counts of primes
    vector<int> pref(LIM + 1, 0);
    for (int i = 1; i <= LIM; ++i) {
        pref[i] = pref[i - 1] + (isComposite[i] ? 0 : 1);
    }

    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        long long a, b;
        if (!(cin >> a >> b)) break;
        if (a > b) swap(a, b);
        if (a < 1) a = 1;
        if (b > LIM) b = LIM;
        int ans = 0;
        if (a <= b) ans = pref[(int)b] - pref[(int)a - 1];
        cout << "Case " << tc << ": " << ans << "\n";
    }
    return 0;
}
