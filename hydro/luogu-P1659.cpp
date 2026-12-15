#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 19930726LL;

long long mod_pow(long long base, long long exp) {
    long long result = 1 % MOD;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1LL) {
            result = result * base % MOD;
        }
        base = base * base % MOD;
        exp >>= 1LL;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long K;
    if (!(cin >> n >> K)) {
        return 0;
    }

    string s;
    cin >> s;

    vector<int> d1(n);
    int left = 0, right = -1;

    for (int i = 0; i < n; ++i) {
        int radius = (i > right) ? 1 : min(d1[left + right - i], right - i + 1);

        while (i - radius >= 0 && i + radius < n &&
               s[i - radius] == s[i + radius]) {
            ++radius;
        }

        d1[i] = radius;

        if (i + radius - 1 > right) {
            left = i - radius + 1;
            right = i + radius - 1;
        }
    }

    vector<int> freq(n + 2, 0);

    for (int i = 0; i < n; ++i) {
        int max_len = 2 * d1[i] - 1;
        ++freq[max_len];
    }

    long long answer = 1;
    long long active = 0;

    int start_len = n;
    if ((start_len & 1) == 0) {
        --start_len;
    }

    for (int len = start_len; len >= 1 && K > 0; len -= 2) {
        active += freq[len];

        if (active == 0) {
            continue;
        }

        long long take = min(K, active);
        answer = answer * mod_pow(len, take) % MOD;
        K -= take;
    }

    if (K > 0) {
        cout << -1 << '\n';
    } else {
        cout << answer << '\n';
    }

    return 0;
}
