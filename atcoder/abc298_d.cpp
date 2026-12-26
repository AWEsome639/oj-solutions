#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> Q;

    // We maintain the current value of S modulo MOD.
    // Let len = length of S, val = value of S mod MOD.
    // When appending digit x: val = (val * 10 + x) % MOD, len++.
    // When deleting the first digit: we need to subtract (first_digit * 10^(len-1)) % MOD.
    // We need to track the digits and powers of 10.

    // Use a deque to store digits.
    deque<int> dq;
    dq.push_back(1); // initial S = "1"

    long long val = 1; // current value mod MOD
    int len = 1;

    // Precompute powers of 10 up to max possible length.
    // Max length: initial 1 + up to 6e5 appends = 600001.
    const int MAXLEN = 600005;
    vector<long long> pow10(MAXLEN);
    pow10[0] = 1;
    for (int i = 1; i < MAXLEN; i++) {
        pow10[i] = (pow10[i-1] * 10) % MOD;
    }

    while (Q--) {
        int t;
        cin >> t;
        if (t == 1) {
            int x;
            cin >> x;
            dq.push_back(x);
            val = (val * 10 + x) % MOD;
            len++;
        } else if (t == 2) {
            int front = dq.front();
            dq.pop_front();
            // Subtract front * 10^(len-1) from val.
            long long sub = (front * pow10[len-1]) % MOD;
            val = (val - sub + MOD) % MOD;
            len--;
        } else {
            cout << val << '\n';
        }
    }

    return 0;
}
