#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n = 0, m = 0;
    if (!(cin >> n >> m)) return 0;

    const int B = 32;                 // enough bits: m, t <= 1e9 < 2^30
    bool zero[B], one[B];             // result bit when initial bit is 0 / 1
    for (int i = 0; i < B; ++i) {
        zero[i] = false;
        one[i] = true;
    }

    for (long long k = 0; k < n; ++k) {
        string op;
        long long t = 0;
        if (!(cin >> op >> t)) break;
        // normalize operation name to upper case
        for (size_t j = 0; j < op.size(); ++j) {
            op[j] = static_cast<char>(toupper(static_cast<unsigned char>(op[j])));
        }
        char type = op.empty() ? 'X' : op[0];   // 'A', 'O' or 'X'

        for (int i = 0; i < B; ++i) {
            bool b = ((t >> i) & 1LL) != 0;
            if (type == 'A') {                  // AND
                zero[i] = zero[i] && b;
                one[i]  = one[i]  && b;
            } else if (type == 'O') {           // OR
                zero[i] = zero[i] || b;
                one[i]  = one[i]  || b;
            } else {                            // XOR
                zero[i] = (zero[i] != b);
                one[i]  = (one[i]  != b);
            }
        }
    }

    // greedy from the highest bit: each bit of x only influences the same bit
    // of the final value, and a higher bit is always worth more than all lower
    // bits together, so try to set it whenever it is allowed (x <= m) and helps.
    long long x = 0, ans = 0;
    for (int i = B - 1; i >= 0; --i) {
        if (zero[i]) {
            // initial bit 0 already yields 1: keep x bit 0 to save budget
            ans |= (1LL << i);
        } else if (one[i] && (x | (1LL << i)) <= m) {
            x |= (1LL << i);
            ans |= (1LL << i);
        }
    }

    cout << ans << "\n";
    return 0;
}
