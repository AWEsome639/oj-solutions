#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

// Returns the sum of digit sums of all integers in [1, n] modulo MOD.
long long digitSumPrefix(long long n) {
    if (n <= 0) return 0;

    long long result = 0;
    long long place = 1;

    while (place <= n) {
        long long q = n / place;
        long long high = q / 10;
        long long cur = q % 10;
        long long low = n % place;

        long long highPart = ((high % MOD) * 45 % MOD) * (place % MOD) % MOD;
        long long curPart = ((cur * (cur - 1) / 2) % MOD) * (place % MOD) % MOD;
        long long lowPart = (cur % MOD) * ((low + 1) % MOD) % MOD;

        result = (result + highPart + curPart + lowPart) % MOD;

        if (place > n / 10) break;
        place *= 10;
    }

    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        long long L, R;
        cin >> L >> R;

        long long answer = digitSumPrefix(R) - digitSumPrefix(L - 1);
        answer %= MOD;
        if (answer < 0) answer += MOD;

        cout << answer << '\n';
    }

    return 0;
}
